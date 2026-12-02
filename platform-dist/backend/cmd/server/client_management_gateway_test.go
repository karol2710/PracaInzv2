package main

import (
	"reflect"
	"testing"
)

const testListener = "client-0123456789abcdef01234567"

func testOwnedListener() map[string]any {
	return map[string]any{"name": testListener, "protocol": "HTTPS", "hostname": "app.client.test", "tls": map[string]any{"mode": "Terminate", "certificateRefs": []any{map[string]any{"namespace": "client-a", "name": "platform-client-tls", "kind": "Secret", "group": ""}}}, "allowedRoutes": map[string]any{"namespaces": map[string]any{"from": "Selector", "selector": map[string]any{"matchLabels": map[string]any{"kubernetes.io/metadata.name": "client-a"}}}}}
}
func testOwners() map[string]cmListenerOwner {
	return map[string]cmListenerOwner{testListener: {Namespace: "client-a", Domains: map[string]bool{"app.client.test": true}}}
}
func TestCMGatewayPreservesOtherListeners(t *testing.T) {
	admin := map[string]any{"name": "https", "protocol": "HTTPS"}
	other := map[string]any{"name": "client-other", "hostname": "other.test"}
	owned := testOwnedListener()
	keep, removed, e := cmFilterListeners([]any{admin, owned, other}, map[string]bool{"client-a": true}, testOwners())
	if e != nil || !reflect.DeepEqual(keep, []any{admin, other}) || !reflect.DeepEqual(removed, []string{testListener}) {
		t.Fatalf("unexpected result %v %v %v", keep, removed, e)
	}
}
func TestCMGatewayRetry(t *testing.T) {
	_, removed, e := cmFilterListeners([]any{map[string]any{"name": "https"}}, map[string]bool{"client-a": true}, testOwners())
	if e != nil || len(removed) != 0 {
		t.Fatal(e)
	}
}
func TestCMGatewayRefusesAmbiguous(t *testing.T) {
	cases := []func(map[string]any){func(m map[string]any) { m["hostname"] = "foreign.test" }, func(m map[string]any) { m["name"] = "unknown" }, func(m map[string]any) {
		cmMap(m["tls"])["certificateRefs"] = []any{map[string]any{"namespace": "client-b", "name": "platform-client-tls"}}
	}, func(m map[string]any) { cmMap(cmMap(m["allowedRoutes"])["namespaces"])["from"] = "All" }}
	for i, change := range cases {
		m := testOwnedListener()
		change(m)
		if _, _, e := cmFilterListeners([]any{map[string]any{"name": "https"}, m}, map[string]bool{"client-a": true}, testOwners()); e == nil {
			t.Fatalf("case %d accepted", i)
		}
	}
}
func TestCMGatewayRefusesAll(t *testing.T) {
	if _, _, e := cmFilterListeners([]any{testOwnedListener()}, map[string]bool{"client-a": true}, testOwners()); e == nil {
		t.Fatal("all listeners removed")
	}
}
func TestCMListenerName(t *testing.T) {
	for _, x := range []string{"platform-route-", "platform-route-zzzzzzzzzzzzzzzzzzzzzzzz", "other-0123456789abcdef01234567"} {
		if _, ok := cmListenerName(x); ok {
			t.Fatal(x)
		}
	}
	if n, ok := cmListenerName("platform-route-0123456789abcdef01234567"); !ok || n != testListener {
		t.Fatal(n)
	}
}

func TestCMIndependentPublicationCertificate(t *testing.T) {
	m := testOwnedListener()
	cmMap(cmMap(m["tls"])["certificateRefs"].([]any)[0])["name"] = "platform-tls-0123456789abcdef01234567"
	if _, removed, e := cmFilterListeners([]any{map[string]any{"name": "http"}, m}, map[string]bool{"client-a": true}, testOwners()); e != nil || len(removed) != 1 {
		t.Fatalf("%v %v", removed, e)
	}
}
