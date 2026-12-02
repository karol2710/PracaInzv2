package main

import (
	"encoding/json"
	"reflect"
	"strings"
	"testing"
)

func extendedInput(kind, fields string) manualResourceInput {
	in := manualResourceInput{Kind: kind, Name: "test-example"}
	if !manualKinds[kind].Global {
		in.Namespace = "client-test-01"
		in.NamespaceUID = "client-uid"
	}
	if err := json.Unmarshal([]byte(fields), &in.Fields); err != nil {
		panic(err)
	}
	if manualKinds[kind].Template {
		in.Pod = manualPodInput{Labels: map[string]string{"app": "example"}, Annotations: map[string]string{"note": "kept"}, Spec: json.RawMessage(`{"restartPolicy":"Never","automountServiceAccountToken":false,"containers":[{"name":"worker","image":"busybox:1.37","command":["sleep","30"],"securityContext":{"privileged":false}}]}`)}
		if kind == "ReplicaSet" || kind == "StatefulSet" {
			in.Pod.Spec = json.RawMessage(strings.ReplaceAll(string(in.Pod.Spec), `"Never"`, `"Always"`))
		}
	}
	return in
}

func TestManualExtendedAllKinds(t *testing.T) {
	tests := []struct {
		kind, version, fields string
		global                bool
	}{
		{"Job", "batch/v1", `{"spec":{"parallelism":0,"suspend":false,"backoffLimit":2}}`, false},
		{"CronJob", "batch/v1", `{"spec":{"schedule":"*/5 * * * *","suspend":false,"jobTemplate":{"metadata":{"labels":{"job":"example"}},"spec":{"completions":2,"backoffLimit":0}}}}`, false},
		{"ReplicaSet", "apps/v1", `{"spec":{"replicas":2,"selector":{"matchLabels":{"app":"example"}}}}`, false},
		{"StatefulSet", "apps/v1", `{"spec":{"serviceName":"headless","replicas":2,"selector":{"matchLabels":{"app":"example"}},"volumeClaimTemplates":[{"metadata":{"name":"data"},"spec":{"storageClassName":"","accessModes":["ReadWriteOnce"],"resources":{"requests":{"storage":"1Gi"}}}}]}}`, false},
		{"ConfigMap", "v1", `{"data":{"config.txt":"hello\nworld\n","empty":""},"binaryData":{"bytes":"YQ=="},"immutable":false}`, false},
		{"Secret", "v1", `{"type":"Opaque","stringData":{"empty":"","password":"placeholder"},"data":{"binary":"YQ=="},"immutable":false}`, false},
		{"HTTPRoute", "gateway.networking.k8s.io/v1", `{"spec":{"parentRefs":[{"name":"gateway","namespace":"envoy-gateway-system"}],"hostnames":["example.test"],"rules":[{"backendRefs":[{"name":"web","port":80,"weight":0}]}]}}`, false},
		{"GRPCRoute", "gateway.networking.k8s.io/v1", `{"spec":{"parentRefs":[{"name":"gateway"}],"rules":[{"matches":[{"method":{"service":"example.Greeter","method":"SayHello"}}],"backendRefs":[{"name":"grpc","port":50051}]}]}}`, false},
		{"LimitRange", "v1", `{"spec":{"limits":[{"type":"Container","default":{"cpu":"100m","memory":"64Mi"}}]}}`, false},
		{"PersistentVolume", "v1", `{"spec":{"capacity":{"storage":"1Gi"},"accessModes":["ReadWriteOnce"],"storageClassName":"","persistentVolumeReclaimPolicy":"Retain","csi":{"driver":"example.csi","volumeHandle":"volume-id","readOnly":false}}}`, true},
		{"PersistentVolumeClaim", "v1", `{"spec":{"accessModes":["ReadWriteOnce"],"storageClassName":"platform-storageclass","resources":{"requests":{"storage":"1Gi"}}}}`, false},
		{"RuntimeClass", "node.k8s.io/v1", `{"handler":"example-runtime","scheduling":{"nodeSelector":{"runtime":"example"},"tolerations":[{"key":"example","operator":"Exists"}]},"overhead":{"podFixed":{"cpu":"10m","memory":"16Mi"}}}`, true},
		{"Service", "v1", `{"spec":{"type":"NodePort","selector":{"app":"example"},"ports":[{"port":80,"targetPort":"http","nodePort":30080}],"publishNotReadyAddresses":false}}`, false},
		{"VolumeAttributesClass", "storage.k8s.io/v1", `{"driverName":"example.csi","parameters":{"iops":"1000"}}`, true},
		{"VerticalPodAutoscaler", "autoscaling.k8s.io/v1", `{"spec":{"targetRef":{"apiVersion":"apps/v1","kind":"Deployment","name":"example"},"updatePolicy":{"updateMode":"Off"}}}`, false},
		{"HorizontalPodAutoscaler", "autoscaling/v2", `{"spec":{"scaleTargetRef":{"apiVersion":"apps/v1","kind":"Deployment","name":"example"},"minReplicas":1,"maxReplicas":3,"metrics":[{"type":"Resource","resource":{"name":"cpu","target":{"type":"Utilization","averageUtilization":70}}}]}}`, false},
	}
	if len(manualKinds) != len(tests)+2 {
		t.Fatal("wrong count")
	}
	for _, tt := range tests {
		t.Run(tt.kind, func(t *testing.T) {
			in := extendedInput(tt.kind, tt.fields)
			in.Labels = map[string]string{"test": "value"}
			in.Annotations = map[string]string{"note": "kept"}
			in.Finalizers = []string{"example.test/finalizer"}
			raw, e := buildManualManifest(in)
			if e != nil {
				t.Fatal(e)
			}
			obj := parseManualTest(t, raw)
			if obj["kind"] != tt.kind || obj["apiVersion"] != tt.version {
				t.Fatalf("wrong GVK: %s", raw)
			}
			meta := obj["metadata"].(map[string]any)
			_, ns := meta["namespace"]
			if ns == tt.global || (!tt.global && meta["namespace"] != in.Namespace) || manualKinds[tt.kind].Global != tt.global {
				t.Fatalf("wrong scope: %s", raw)
			}
			if meta["name"] != in.Name || meta["labels"].(map[string]any)["test"] != "value" || meta["annotations"].(map[string]any)["note"] != "kept" || !reflect.DeepEqual(meta["finalizers"], []any{"example.test/finalizer"}) {
				t.Fatalf("metadata lost: %s", raw)
			}
			delete(obj, "apiVersion")
			delete(obj, "kind")
			delete(obj, "metadata")
			if manualKinds[tt.kind].Template {
				spec := obj["spec"].(map[string]any)
				parent := spec
				if tt.kind == "CronJob" {
					parent = spec["jobTemplate"].(map[string]any)["spec"].(map[string]any)
				}
				tpl := parent["template"].(map[string]any)
				if !reflect.DeepEqual(tpl["spec"], parseManualTest(t, in.Pod.Spec)) || tpl["metadata"].(map[string]any)["labels"].(map[string]any)["app"] != "example" {
					t.Fatalf("template mutated: %s", raw)
				}
				delete(parent, "template")
			}
			if !reflect.DeepEqual(obj, parseManualTest(t, []byte(tt.fields))) {
				t.Fatalf("configuration altered: %s", raw)
			}
		})
	}
}

func TestManualExtendedRejectsStructuralAmbiguity(t *testing.T) {
	cases := []manualResourceInput{
		extendedInput("Job", `{"spec":{"template":{}}}`),
		extendedInput("CronJob", `{"spec":{"jobTemplate":{"spec":{"template":{}}}}}`),
		extendedInput("CronJob", `{"spec":{"jobTemplate":[]}}`),
		extendedInput("Service", `{"spec":null}`),
		extendedInput("Service", `{"spec":{},"apiVersion":"v1"}`),
		extendedInput("Secret", `{"metadata":{"namespace":"kube-system"}}`),
		extendedInput("RuntimeClass", `{"handler":"example","spec":{}}`),
		extendedInput("Unknown", `{"spec":{}}`),
	}
	noPod := extendedInput("Job", `{"spec":{}}`)
	noPod.Pod = manualPodInput{}
	cases = append(cases, noPod)
	unexpectedPod := extendedInput("Service", `{"spec":{}}`)
	unexpectedPod.Pod = testManualPod().Pod
	cases = append(cases, unexpectedPod)
	globalWithNS := extendedInput("PersistentVolume", `{"spec":{}}`)
	globalWithNS.Namespace = "client-test-01"
	globalWithNS.NamespaceUID = "uid"
	cases = append(cases, globalWithNS)
	noUID := extendedInput("ConfigMap", `{"data":{"key":"value"}}`)
	noUID.NamespaceUID = ""
	cases = append(cases, noUID)
	for i, in := range cases {
		if _, e := buildManualManifest(in); e == nil {
			t.Fatalf("case %d accepted: %s", i, in.Kind)
		}
	}
}

func TestManualExtendedCronJobDefaultJobSpec(t *testing.T) {
	in := extendedInput("CronJob", `{"spec":{"schedule":"0 0 * * *"}}`)
	raw, e := buildManualManifest(in)
	if e != nil {
		t.Fatal(e)
	}
	job := parseManualTest(t, raw)["spec"].(map[string]any)["jobTemplate"].(map[string]any)["spec"].(map[string]any)
	if len(job) != 1 || job["template"] == nil {
		t.Fatalf("unexpected generated Job fields: %s", raw)
	}
}

func TestManualExtendedGlobalNoNamespaceUID(t *testing.T) {
	for _, kind := range []string{"PersistentVolume", "RuntimeClass", "VolumeAttributesClass"} {
		in := extendedInput(kind, `{}`)
		if kind == "PersistentVolume" {
			in.Fields = map[string]json.RawMessage{"spec": json.RawMessage(`{}`)}
		}
		in.NamespaceUID = "forged-uid"
		if _, e := buildManualManifest(in); e == nil {
			t.Fatalf("global %s accepted namespace UID", kind)
		}
	}
}
