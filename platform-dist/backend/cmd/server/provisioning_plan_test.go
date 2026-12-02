package main

import (
	"fmt"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"testing"
)

func TestEmptyClientPlanHasLocalCertificate(t *testing.T) {
	in := baseCreationInput()
	plan, e := buildClientPlan(&in)
	if e != nil {
		t.Fatal(e)
	}
	if plan.Params.Domain != previewTestDomain || len(plan.Backends) != 0 || plan.Helm != nil {
		t.Fatalf("wrong empty plan: %+v", plan)
	}
	if e = validateProvisionPlan(plan); e != nil {
		t.Fatal(e)
	}
	cert, e := RenderClientTemplate("client-certificate-local.yaml", plan.Params)
	if e != nil {
		t.Fatal(e)
	}
	issuer, _, _ := unstructured.NestedString(cert[0].Object, "spec", "issuerRef", "name")
	domains, _, _ := unstructured.NestedStringSlice(cert[0].Object, "spec", "dnsNames")
	if issuer != "local-ca-issuer" || len(domains) != 1 || domains[0] != previewTestDomain {
		t.Fatalf("wrong certificate: %s %+v", issuer, domains)
	}
	if _, e = RenderClientTemplate("client-httproute.yaml", plan.Params); e == nil {
		t.Fatal("empty client got route")
	}
	in.Domains = []DomainInput{{DomainName: "api.twoja-domena.local"}}
	if _, e = buildClientPlan(&in); e == nil {
		t.Fatal("reserved admin domain accepted")
	}
}
func multipleBackendPlan(t *testing.T) ProvisionPlan {
	t.Helper()
	in := baseCreationInput()
	plan, e := buildClientPlan(&in)
	if e != nil {
		t.Fatal(e)
	}
	plan.Helm = samplePreparedChart(t)
	rows, e := DiscoverHelmBackends(plan.Helm, previewTestNS, previewTestDomain)
	if e != nil {
		t.Fatal(e)
	}
	var ids []string
	for _, r := range rows {
		if r.Selectable && ((r.Source == "service" && r.Name == "frontend" && r.Port == 80) || r.Source == "container") {
			ids = append(ids, r.ID)
		}
	}
	plan.Backends, e = selectHelmBackends(rows, ids)
	if e != nil || len(plan.Backends) != 2 {
		t.Fatalf("bad backend selection %v", e)
	}
	for _, r := range plan.Backends {
		plan.Params.CertificateDomains = append(plan.Params.CertificateDomains, r.Domain)
	}
	return plan
}
func TestMultipleBackendPlanRoutesAndRates(t *testing.T) {
	plan := multipleBackendPlan(t)
	if e := validateProvisionPlan(plan); e != nil {
		t.Fatal(e)
	}
	cert, e := RenderClientTemplate("client-certificate-local.yaml", plan.Params)
	if e != nil {
		t.Fatal(e)
	}
	domains, _, _ := unstructured.NestedStringSlice(cert[0].Object, "spec", "dnsNames")
	if len(domains) != 3 {
		t.Fatalf("expected base + 2 SANs, got %+v", domains)
	}
	names := map[string]bool{}
	for _, b := range plan.Backends {
		p := backendRouteParams(plan.Params, b)
		if names[p.RouteName] {
			t.Fatal("route collision")
		}
		names[p.RouteName] = true
		r, e := RenderClientTemplate("client-httproute.yaml", p)
		if e != nil {
			t.Fatal(e)
		}
		rules, _, _ := unstructured.NestedSlice(r[0].Object, "spec", "rules")
		ref := rules[0].(map[string]interface{})["backendRefs"].([]interface{})[0].(map[string]interface{})
		if ref["name"] != b.ServiceName || ref["port"] != int64(b.ServicePort) {
			t.Fatalf("wrong route backend: %+v", ref)
		}
		policy, e := RenderClientTemplate("client-ratelimit.yaml", p)
		if e != nil {
			t.Fatal(e)
		}
		targets, _, _ := unstructured.NestedSlice(policy[0].Object, "spec", "targetRefs")
		if targets[0].(map[string]interface{})["name"] != p.RouteName {
			t.Fatal("wrong rate limit target")
		}
		local, _, _ := unstructured.NestedSlice(policy[0].Object, "spec", "rateLimit", "local", "rules")
		limit := local[0].(map[string]interface{})["limit"].(map[string]interface{})
		if limit["requests"] != int64(100) || limit["unit"] != "Second" {
			t.Fatalf("wrong rate limit: %+v", limit)
		}
	}
}
func TestGatewayListenerPlanPreservesExistingAndCapacity(t *testing.T) {
	plan := multipleBackendPlan(t)
	g := previewObject(t, `{"apiVersion":"gateway.networking.k8s.io/v1","kind":"Gateway","metadata":{"name":"platform-gateway","namespace":"envoy-gateway-system"},"spec":{"gatewayClassName":"platform-envoy","listeners":[{"name":"http","port":80,"protocol":"HTTP"},{"name":"https","port":443,"protocol":"HTTPS","tls":{"certificateRefs":[{"name":"admin-api-tls"}]}}]}}`)
	result, e := plannedGatewayListeners(g, plan)
	if e != nil || len(result) != 4 {
		t.Fatalf("listener plan: %v", e)
	}
	before, _, _ := unstructured.NestedSlice(g.Object, "spec", "listeners")
	if len(before) != 2 || result[1].(map[string]interface{})["name"] != "https" {
		t.Fatal("existing listeners modified")
	}
	for len(before) < 63 {
		before = append(before, map[string]interface{}{"name": fmt.Sprint("existing-", len(before)), "port": int64(443), "protocol": "HTTPS"})
	}
	if e = unstructured.SetNestedSlice(g.Object, before, "spec", "listeners"); e != nil {
		t.Fatal(e)
	}
	if _, e = plannedGatewayListeners(g, plan); e == nil {
		t.Fatal("Gateway listener capacity not enforced")
	}
}
