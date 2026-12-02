package main

import (
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"reflect"
	"testing"
)

func TestClientRBACManifest(t *testing.T) {
	in := baseCreationInput()
	plan, err := buildClientPlan(&in)
	if err != nil {
		t.Fatal(err)
	}
	objs, err := RenderClientTemplate("client-rbac.yaml", plan.Params)
	if err != nil {
		t.Fatal(err)
	}
	if len(objs) != 3 {
		t.Fatalf("expected 3 objects, got %d", len(objs))
	}
	for i, k := range []string{"ServiceAccount", "Role", "RoleBinding"} {
		if objs[i].GetKind() != k || objs[i].GetNamespace() != plan.Params.Namespace || objs[i].GetName() != "platform-workload" {
			t.Fatalf("unexpected object %v", objs[i])
		}
	}
	token, found, err := unstructured.NestedBool(objs[0].Object, "automountServiceAccountToken")
	if err != nil || !found || token {
		t.Fatal("automatic token mounting must be disabled")
	}
	rules, _, _ := unstructured.NestedSlice(objs[1].Object, "rules")
	want := []interface{}{map[string]interface{}{"apiGroups": []interface{}{""}, "resources": []interface{}{"pods", "services"}, "verbs": []interface{}{"get", "list"}}}
	if !reflect.DeepEqual(rules, want) {
		t.Fatalf("unexpected rules: %v", rules)
	}
	subjects, _, _ := unstructured.NestedSlice(objs[2].Object, "subjects")
	if !reflect.DeepEqual(subjects, []interface{}{map[string]interface{}{"kind": "ServiceAccount", "name": "platform-workload", "namespace": plan.Params.Namespace}}) {
		t.Fatal("unexpected subjects")
	}
	ref, _, _ := unstructured.NestedMap(objs[2].Object, "roleRef")
	if !reflect.DeepEqual(ref, map[string]interface{}{"apiGroup": "rbac.authorization.k8s.io", "kind": "Role", "name": "platform-workload"}) {
		t.Fatal("unexpected roleRef")
	}
}
