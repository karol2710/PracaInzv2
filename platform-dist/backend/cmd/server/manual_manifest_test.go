package main

import (
	"encoding/json"
	"reflect"
	"testing"
)

func manualTestRaw(s string) json.RawMessage { return json.RawMessage(s) }
func testManualPod() manualResourceInput {
	return manualResourceInput{Kind: "Pod", Name: "example", Namespace: "client-test-01", NamespaceUID: "uid-123", Pod: manualPodInput{Spec: manualTestRaw(`{"containers":[{"name":"web","image":"busybox:1.37"}]}`)}}
}
func parseManualTest(t *testing.T, data []byte) map[string]any {
	t.Helper()
	var obj map[string]any
	if e := json.Unmarshal(data, &obj); e != nil {
		t.Fatal(e)
	}
	return obj
}
func TestManualPreserveConfig(t *testing.T) {
	in := testManualPod()
	in.Pod.Spec = manualTestRaw(`{"hostNetwork":true,"hostPID":true,"hostIPC":false,"hostUsers":false,"nodeName":"worka","automountServiceAccountToken":true,"serviceAccountName":"custom","securityContext":{"runAsUser":0,"runAsNonRoot":false,"appArmorProfile":{"type":"Localhost","localhostProfile":"platform-containerd-fixed"}},"affinity":{"nodeAffinity":{}},"tolerations":[{"operator":"Exists"}],"volumes":[{"name":"host","hostPath":{"path":"/tmp"}}],"containers":[{"name":"web","image":"busybox:1.37","securityContext":{"privileged":true,"allowPrivilegeEscalation":true,"capabilities":{"add":["NET_ADMIN"]}}}]}`)
	in.Annotations = map[string]string{"example.test/key": "value"}
	out, e := buildManualManifest(in)
	if e != nil {
		t.Fatal(e)
	}
	o := parseManualTest(t, out)
	want := parseManualTest(t, in.Pod.Spec)
	if !reflect.DeepEqual(o["spec"], want) {
		t.Fatalf("spec modified: %s", out)
	}
	if o["apiVersion"] != "v1" || o["kind"] != "Pod" {
		t.Fatal("wrong type")
	}
	if o["metadata"].(map[string]any)["annotations"].(map[string]any)["example.test/key"] != "value" {
		t.Fatal("annotation lost")
	}
}
func TestManualNoDefaults(t *testing.T) {
	in := testManualPod()
	out, e := buildManualManifest(in)
	if e != nil {
		t.Fatal(e)
	}
	o := parseManualTest(t, out)
	if !reflect.DeepEqual(o["spec"], parseManualTest(t, in.Pod.Spec)) {
		t.Fatalf("defaults injected: %s", out)
	}
}
func TestManualDeploymentNoSelectorMutation(t *testing.T) {
	in := testManualPod()
	in.Kind = "Deployment"
	n := int32(0)
	in.Deployment = &manualDeploymentInput{Replicas: &n, Selector: manualTestRaw(`{"matchLabels":{"app":"chosen"}}`), Strategy: "RollingUpdate", MaxSurge: manualTestRaw(`"150%"`), MaxUnavailable: manualTestRaw(`0`)}
	in.Pod.Labels = map[string]string{"app": "different"}
	in.Pod.Annotations = map[string]string{"x": "y"}
	out, e := buildManualManifest(in)
	if e != nil {
		t.Fatal(e)
	}
	o := parseManualTest(t, out)
	s := o["spec"].(map[string]any)
	tpl := s["template"].(map[string]any)
	m := tpl["metadata"].(map[string]any)
	if s["replicas"] != float64(0) || m["labels"].(map[string]any)["app"] != "different" || m["annotations"].(map[string]any)["x"] != "y" {
		t.Fatalf("template mutated: %s", out)
	}
	if !reflect.DeepEqual(s["selector"], parseManualTest(t, in.Deployment.Selector)) || !reflect.DeepEqual(tpl["spec"], parseManualTest(t, in.Pod.Spec)) {
		t.Fatalf("configuration altered: %s", out)
	}
	ru := s["strategy"].(map[string]any)["rollingUpdate"].(map[string]any)
	if ru["maxSurge"] != "150%" || ru["maxUnavailable"] != float64(0) {
		t.Fatal("rolling update modified")
	}
	if o["apiVersion"] != "apps/v1" {
		t.Fatal("incorrect API version")
	}
}
func TestManualOwnerReferenceFalse(t *testing.T) {
	in := testManualPod()
	b := false
	in.OwnerReferences = []manualOwnerReference{{APIVersion: "apps/v1", Kind: "ReplicaSet", Name: "rs", UID: "ref-uid", Controller: &b}}
	out, e := buildManualManifest(in)
	if e != nil {
		t.Fatal(e)
	}
	ref := parseManualTest(t, out)["metadata"].(map[string]any)["ownerReferences"].([]any)[0].(map[string]any)
	if ref["controller"] != false {
		t.Fatal("false omitted")
	}
	if _, ok := ref["blockOwnerDeletion"]; ok {
		t.Fatal("default injected")
	}
}
func TestManualEnvelopeRejectsInvalid(t *testing.T) {
	for _, mutate := range []func(*manualResourceInput){func(x *manualResourceInput) { x.Kind = "Secret" }, func(x *manualResourceInput) { x.NamespaceUID = "" }, func(x *manualResourceInput) { x.Pod.Spec = manualTestRaw(`null`) }, func(x *manualResourceInput) { x.Kind = "Deployment" }, func(x *manualResourceInput) { x.Pod.Labels = map[string]string{"a": "b"} }} {
		in := testManualPod()
		mutate(&in)
		if _, e := buildManualManifest(in); e == nil {
			t.Fatal("invalid envelope accepted")
		}
	}
}
