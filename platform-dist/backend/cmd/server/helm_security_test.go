package main

import (
	"encoding/json"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"testing"
)

func testHelmObject(t *testing.T, raw string) *unstructured.Unstructured {
	t.Helper()
	o := &unstructured.Unstructured{}
	if err := o.UnmarshalJSON([]byte(raw)); err != nil {
		t.Fatal(err)
	}
	return o
}

func TestHelmWorkloadSecurity(t *testing.T) {
	const ns = "client-test"
	const deployment = `{"apiVersion":"apps/v1","kind":"Deployment","metadata":{"name":"app","namespace":"client-test"},"spec":{"selector":{"matchLabels":{"app":"test"}},"template":{"metadata":{"labels":{"app":"test"}},"spec":{"automountServiceAccountToken":false,"serviceAccountName":"platform-workload","containers":[{"name":"app","image":"example.invalid/app:1","securityContext":{"runAsNonRoot":true,"runAsUser":10001,"allowPrivilegeEscalation":false,"capabilities":{"drop":["ALL"]},"seccompProfile":{"type":"RuntimeDefault"}}}]}}}}`
	cases := []struct {
		name   string
		mutate func(map[string]interface{}, map[string]interface{})
		reject bool
	}{
		{"restricted deployment", func(p, c map[string]interface{}) {}, false},
		{"privileged", func(p, c map[string]interface{}) { c["securityContext"].(map[string]interface{})["privileged"] = true }, true},
		{"privilege escalation", func(p, c map[string]interface{}) {
			c["securityContext"].(map[string]interface{})["allowPrivilegeEscalation"] = true
		}, true},
		{"host network", func(p, c map[string]interface{}) { p["hostNetwork"] = true }, true},
		{"host PID", func(p, c map[string]interface{}) { p["hostPID"] = true }, true},
		{"host IPC", func(p, c map[string]interface{}) { p["hostIPC"] = true }, true},
		{"host path", func(p, c map[string]interface{}) {
			p["volumes"] = []interface{}{map[string]interface{}{"name": "bad", "hostPath": map[string]interface{}{"path": "/"}}}
		}, true},
		{"host port", func(p, c map[string]interface{}) {
			c["ports"] = []interface{}{map[string]interface{}{"containerPort": int64(80), "hostPort": int64(80)}}
		}, true},
		{"token automount", func(p, c map[string]interface{}) { p["automountServiceAccountToken"] = true }, true},
		{"deployer account", func(p, c map[string]interface{}) { p["serviceAccountName"] = "platform-helm-deployer" }, true},
		{"root UID", func(p, c map[string]interface{}) {
			c["securityContext"].(map[string]interface{})["runAsUser"] = int64(0)
		}, true},
		{"additional capability", func(p, c map[string]interface{}) {
			c["securityContext"].(map[string]interface{})["capabilities"] = map[string]interface{}{"drop": []interface{}{"ALL"}, "add": []interface{}{"NET_ADMIN"}}
		}, true},
		{"node assignment", func(p, c map[string]interface{}) { p["nodeName"] = "mainnode" }, true},
		{"projected token", func(p, c map[string]interface{}) {
			p["volumes"] = []interface{}{map[string]interface{}{"name": "token", "projected": map[string]interface{}{"sources": []interface{}{map[string]interface{}{"serviceAccountToken": map[string]interface{}{"path": "token"}}}}}}
		}, true},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			o := testHelmObject(t, deployment)
			p, _, err := unstructured.NestedMap(o.Object, "spec", "template", "spec")
			if err != nil {
				t.Fatal(err)
			}
			c := p["containers"].([]interface{})[0].(map[string]interface{})
			tc.mutate(p, c)
			if err := unstructured.SetNestedMap(o.Object, p, "spec", "template", "spec"); err != nil {
				t.Fatal(err)
			}
			err = ValidateHelmObjects([]*unstructured.Unstructured{o}, ns)
			if (err != nil) != tc.reject {
				t.Fatalf("reject=%v, got %v", tc.reject, err)
			}
		})
	}
}
func TestHelmResourceSecurity(t *testing.T) {
	cases := []struct {
		name, raw string
		reject    bool
	}{
		{"configmap", `{"apiVersion":"v1","kind":"ConfigMap","metadata":{"name":"app","namespace":"client-test"}}`, false},
		{"wrong namespace", `{"apiVersion":"v1","kind":"ConfigMap","metadata":{"name":"app","namespace":"kube-system"}}`, true},
		{"reserved name", `{"apiVersion":"v1","kind":"ConfigMap","metadata":{"name":"platform-test","namespace":"client-test"}}`, true},
		{"cluster role binding", `{"apiVersion":"rbac.authorization.k8s.io/v1","kind":"ClusterRoleBinding","metadata":{"name":"bad","namespace":"client-test"}}`, true},
		{"network policy", `{"apiVersion":"networking.k8s.io/v1","kind":"NetworkPolicy","metadata":{"name":"bad","namespace":"client-test"}}`, true},
		{"token secret", `{"apiVersion":"v1","kind":"Secret","metadata":{"name":"bad","namespace":"client-test"},"type":"kubernetes.io/service-account-token"}`, true},
		{"PVC", `{"apiVersion":"v1","kind":"PersistentVolumeClaim","metadata":{"name":"data","namespace":"client-test"},"spec":{"storageClassName":"platform-storageclass","accessModes":["ReadWriteOnce"],"resources":{"requests":{"storage":"1Gi"}}}}`, false},
		{"PVC prebinding", `{"apiVersion":"v1","kind":"PersistentVolumeClaim","metadata":{"name":"data","namespace":"client-test"},"spec":{"storageClassName":"platform-storageclass","volumeName":"other-volume"}}`, true},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			err := ValidateHelmObjects([]*unstructured.Unstructured{testHelmObject(t, tc.raw)}, "client-test")
			if (err != nil) != tc.reject {
				t.Fatalf("reject=%v, got %v", tc.reject, err)
			}
		})
	}
	for _, typ := range []string{"ClusterIP", "NodePort", "LoadBalancer", "ExternalName"} {
		t.Run(typ, func(t *testing.T) {
			raw, err := json.Marshal(map[string]interface{}{"apiVersion": "v1", "kind": "Service", "metadata": map[string]interface{}{"name": "app", "namespace": "client-test"}, "spec": map[string]interface{}{"type": typ, "selector": map[string]string{"app": "test"}, "ports": []map[string]int{{"port": 80}}}})
			if err != nil {
				t.Fatal(err)
			}
			err = ValidateHelmObjects([]*unstructured.Unstructured{testHelmObject(t, string(raw))}, "client-test")
			if (err != nil) != (typ != "ClusterIP") {
				t.Fatalf("unexpected result: %v", err)
			}
		})
	}
}
