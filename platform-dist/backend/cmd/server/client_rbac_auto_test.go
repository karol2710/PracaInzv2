package main

import (
	"reflect"
	"testing"

	rbacv1 "k8s.io/api/rbac/v1"
	"k8s.io/apimachinery/pkg/runtime/schema"
)

func TestAutoRBACDiscoveredRules(t *testing.T) {
	kinds := []cmKind{
		{schema.GroupVersionResource{Version: "v1", Resource: "pods"}, "Pod", []string{"get", "list", "update", "delete", "create", "patch", "watch"}},
		{schema.GroupVersionResource{Group: "example.test", Version: "v1", Resource: "things"}, "Thing", []string{"list", "get"}},
		{schema.GroupVersionResource{Version: "v1", Resource: "pods/exec"}, "Exec", []string{"get", "list", "create"}},
		{schema.GroupVersionResource{Group: "*", Version: "v1", Resource: "*"}, "Wildcard", []string{"list"}},
		{schema.GroupVersionResource{Version: "v1", Resource: "notlistable"}, "NoList", []string{"get", "update"}},
	}
	want := []rbacv1.PolicyRule{{APIGroups: []string{""}, Resources: []string{"pods"}, Verbs: []string{"get", "list", "update", "delete"}}, {APIGroups: []string{"example.test"}, Resources: []string{"things"}, Verbs: []string{"get", "list"}}}
	if got := cmDiscoveredRules(kinds); !reflect.DeepEqual(got, want) {
		t.Fatalf("unexpected rules: %#v", got)
	}
}
func TestAutoRBACExactRules(t *testing.T) {
	if len(cmExactRules("", "namespaces", nil)) != 0 {
		t.Fatal("empty list must not become wildcard")
	}
	names := []string{"client-z", "client-a"}
	r := cmExactRules("", "namespaces", names)
	if len(r) != 1 || !reflect.DeepEqual(r[0].ResourceNames, []string{"client-a", "client-z"}) || !reflect.DeepEqual(names, []string{"client-z", "client-a"}) {
		t.Fatalf("unexpected exact rules: %#v", r)
	}
	if !reflect.DeepEqual(r[0].Verbs, []string{"get", "update", "delete"}) {
		t.Fatal("unexpected verbs")
	}
}
func TestAutoRBACNamespaceGuard(t *testing.T) {
	for _, n := range []string{"default", "admin-api", "kube-system", "rke2-system", "velero", "longhorn-system", "envoy-gateway-system", "UPPER", "bad.name", ""} {
		if cmAllowedNamespace(n) {
			t.Fatalf("accepted forbidden namespace %s", n)
		}
	}
	for _, n := range []string{"client-wordpress-01", "a", "test-client"} {
		if !cmAllowedNamespace(n) {
			t.Fatalf("rejected valid namespace %s", n)
		}
	}
}
