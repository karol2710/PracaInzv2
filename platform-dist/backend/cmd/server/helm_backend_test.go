package main

import (
	"archive/tar"
	"bytes"
	"compress/gzip"
	"context"
	"encoding/json"
	"fmt"
	"strings"
	"testing"

	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
)

const previewTestNS = "client-test"
const previewTestDomain = "client-test.test"

func previewObject(t *testing.T, raw string) *unstructured.Unstructured {
	t.Helper()
	o := &unstructured.Unstructured{}
	if e := o.UnmarshalJSON([]byte(raw)); e != nil {
		t.Fatal(e)
	}
	return o
}
func previewDeployment(t *testing.T, name, label, ports string) *unstructured.Unstructured {
	t.Helper()
	return previewObject(t, fmt.Sprintf(`{"apiVersion":"apps/v1","kind":"Deployment","metadata":{"name":%q,"namespace":"client-test"},"spec":{"selector":{"matchLabels":{"app":%q}},"template":{"metadata":{"labels":{"app":%q}},"spec":{"automountServiceAccountToken":false,"serviceAccountName":"platform-workload","containers":[{"name":"app","image":"example.invalid/app:1","ports":%s,"resources":{"requests":{"cpu":"50m","memory":"32Mi"},"limits":{"cpu":"100m","memory":"64Mi"}},"securityContext":{"runAsNonRoot":true,"runAsUser":10001,"allowPrivilegeEscalation":false,"capabilities":{"drop":["ALL"]},"seccompProfile":{"type":"RuntimeDefault"}}}]}}}}`, name, label, label, ports))
}
func previewService(t *testing.T, name, label, ports, clusterIP string) *unstructured.Unstructured {
	t.Helper()
	return previewObject(t, fmt.Sprintf(`{"apiVersion":"v1","kind":"Service","metadata":{"name":%q,"namespace":"client-test"},"spec":{"type":"ClusterIP","clusterIP":%q,"selector":{"app":%q},"ports":%s}}`, name, clusterIP, label, ports))
}
func samplePreparedChart(t *testing.T) *PreparedHelm {
	t.Helper()
	return &PreparedHelm{ChartSHA256: strings.Repeat("a", 64), Objects: []*unstructured.Unstructured{
		previewDeployment(t, "frontend", "web", `[{"name":"http","containerPort":8080},{"name":"metrics","containerPort":9090}]`),
		previewDeployment(t, "database", "db", `[{"name":"db","containerPort":5432}]`),
		previewService(t, "frontend", "web", `[{"name":"http","port":80,"targetPort":"http"},{"name":"alt","port":8081,"targetPort":8080},{"name":"udp","port":53,"protocol":"UDP","targetPort":53}]`, ""),
		previewService(t, "database", "db", `[{"port":5432,"targetPort":5432}]`, ""),
	}}
}
func TestDiscoverHelmBackendsMultipleServices(t *testing.T) {
	chart := samplePreparedChart(t)
	before, _ := json.Marshal(chart.Objects)
	c, err := DiscoverHelmBackends(chart, previewTestNS, previewTestDomain)
	if err != nil {
		t.Fatal(err)
	}
	if len(c) != 5 {
		t.Fatalf("want 5 rows, got %d: %+v", len(c), c)
	}
	counts := map[string]int{}
	var generated HelmBackendCandidate
	for _, b := range c {
		counts[b.Source]++
		if b.Protocol == "UDP" && b.Selectable {
			t.Fatal("UDP selectable")
		}
		if b.Source == "service" && b.Port == 80 && (!b.Selectable || b.TargetPort != "http" || len(b.Workloads) != 1) {
			t.Fatalf("named target resolution failed: %+v", b)
		}
		if b.Source == "container" {
			generated = b
			if b.Port != 9090 || !b.Selectable {
				t.Fatalf("unexpected uncovered port: %+v", b)
			}
		}
	}
	if counts["service"] != 4 || counts["container"] != 1 {
		t.Fatalf("unexpected row counts: %+v", counts)
	}
	svc, err := generatedBackendService(previewTestNS, generated)
	if err != nil {
		t.Fatal(err)
	}
	selector, _, err := unstructured.NestedStringMap(svc.Object, "spec", "selector")
	if err != nil || selector["app"] != "web" {
		t.Fatalf("invalid selector: %+v %v", selector, err)
	}
	ports, _, _ := unstructured.NestedSlice(svc.Object, "spec", "ports")
	if len(ports) != 1 {
		t.Fatal("missing generated service port")
	}
	p := ports[0].(map[string]interface{})
	if p["port"] != int64(80) || p["targetPort"] != int64(9090) {
		t.Fatalf("bad ports: %+v", p)
	}
	after, _ := json.Marshal(chart.Objects)
	if !bytes.Equal(before, after) {
		t.Fatal("scanner modified snapshot")
	}
}
func TestDiscoverHelmBackendsUnsafeOrAmbiguous(t *testing.T) {
	chart := &PreparedHelm{Objects: []*unstructured.Unstructured{
		previewDeployment(t, "a", "shared", `[{"containerPort":8080}]`), previewDeployment(t, "b", "shared", `[{"containerPort":8080}]`),
		previewService(t, "headless", "shared", `[{"port":80,"targetPort":8080}]`, "None"),
		previewService(t, "missing", "missing", `[{"port":80,"targetPort":8080}]`, ""),
		previewService(t, "named", "shared", `[{"port":80,"targetPort":"missing"}]`, ""),
	}}
	c, err := DiscoverHelmBackends(chart, previewTestNS, previewTestDomain)
	if err != nil {
		t.Fatal(err)
	}
	if len(c) != 5 {
		t.Fatalf("want 5 disabled candidates, got %d", len(c))
	}
	for _, b := range c {
		if b.Selectable || b.Reason == "" {
			t.Fatalf("unexpected candidate: %+v", b)
		}
	}
	if _, err = selectHelmBackends(c, []string{c[0].ID}); err == nil {
		t.Fatal("disabled row accepted")
	}
}
func TestHelmBackendSelection(t *testing.T) {
	c, err := DiscoverHelmBackends(samplePreparedChart(t), previewTestNS, previewTestDomain)
	if err != nil {
		t.Fatal(err)
	}
	var ids []string
	for _, b := range c {
		if b.Selectable {
			ids = append(ids, b.ID)
		}
	}
	if len(ids) < 2 {
		t.Fatal("not enough selectable candidates")
	}
	if v, e := selectHelmBackends(c, ids[:2]); e != nil || len(v) != 2 {
		t.Fatalf("valid selection rejected: %v", e)
	}
	for _, bad := range [][]string{{"unknown"}, {ids[0], ids[0]}} {
		if _, e := selectHelmBackends(c, bad); e == nil {
			t.Fatal("invalid selection accepted")
		}
	}
	if v, e := selectHelmBackends(c, nil); e != nil || len(v) != 0 {
		t.Fatal("internal-only selection rejected")
	}
}
func TestHelmBackendRejectsPlatformObjects(t *testing.T) {
	for _, pair := range [][2]string{{"gateway.networking.k8s.io/v1", "HTTPRoute"}, {"gateway.envoyproxy.io/v1alpha1", "BackendTrafficPolicy"}, {"cert-manager.io/v1", "Certificate"}, {"networking.k8s.io/v1", "NetworkPolicy"}, {"v1", "ResourceQuota"}, {"v1", "ServiceAccount"}, {"rbac.authorization.k8s.io/v1", "RoleBinding"}, {"velero.io/v1", "Schedule"}} {
		t.Run(pair[1], func(t *testing.T) {
			o := previewObject(t, fmt.Sprintf(`{"apiVersion":%q,"kind":%q,"metadata":{"name":"bad","namespace":"client-test"}}`, pair[0], pair[1]))
			chart := &PreparedHelm{Objects: []*unstructured.Unstructured{o}}
			if _, e := DiscoverHelmBackends(chart, previewTestNS, previewTestDomain); e == nil {
				t.Fatal("platform object accepted")
			}
		})
	}
}
func TestHelmRejectsPlatformTLSReferences(t *testing.T) {
	for _, mode := range []string{"volume", "env", "envFrom", "imagePullSecrets"} {
		t.Run(mode, func(t *testing.T) {
			o := previewDeployment(t, "app", "app", `[{"containerPort":8080}]`)
			p, _, e := unstructured.NestedMap(o.Object, "spec", "template", "spec")
			if e != nil {
				t.Fatal(e)
			}
			c := p["containers"].([]interface{})[0].(map[string]interface{})
			switch mode {
			case "volume":
				p["volumes"] = []interface{}{map[string]interface{}{"name": "tls", "secret": map[string]interface{}{"secretName": "platform-client-tls"}}}
			case "env":
				c["env"] = []interface{}{map[string]interface{}{"name": "KEY", "valueFrom": map[string]interface{}{"secretKeyRef": map[string]interface{}{"name": "platform-client-tls", "key": "tls.key"}}}}
			case "envFrom":
				c["envFrom"] = []interface{}{map[string]interface{}{"secretRef": map[string]interface{}{"name": "platform-client-tls"}}}
			case "imagePullSecrets":
				p["imagePullSecrets"] = []interface{}{map[string]interface{}{"name": "platform-client-tls"}}
			}
			if e = unstructured.SetNestedMap(o.Object, p, "spec", "template", "spec"); e != nil {
				t.Fatal(e)
			}
			if e = ValidateHelmObjects([]*unstructured.Unstructured{o}, previewTestNS); e == nil {
				t.Fatal("platform secret reference accepted")
			}
		})
	}
}

// Exercise actual Helm rendering from an in-memory archive, without networking.
func TestRenderAndDiscoverHelmBackends(t *testing.T) {
	chart := samplePreparedChart(t)
	var manifests []string
	for _, o := range chart.Objects {
		b, e := json.Marshal(o.Object)
		if e != nil {
			t.Fatal(e)
		}
		manifests = append(manifests, string(b))
	}
	var buf bytes.Buffer
	gz := gzip.NewWriter(&buf)
	tw := tar.NewWriter(gz)
	for _, entry := range [][2]string{{"test-chart/Chart.yaml", "apiVersion: v2\nname: test-chart\nversion: 0.1.0\n"}, {"test-chart/templates/resources.yaml", strings.Join(manifests, "\n---\n") + "\n"}} {
		if e := tw.WriteHeader(&tar.Header{Name: entry[0], Mode: 0644, Size: int64(len(entry[1])), Typeflag: tar.TypeReg}); e != nil {
			t.Fatal(e)
		}
		if _, e := tw.Write([]byte(entry[1])); e != nil {
			t.Fatal(e)
		}
	}
	if e := tw.Close(); e != nil {
		t.Fatal(e)
	}
	if e := gz.Close(); e != nil {
		t.Fatal(e)
	}
	prepared, e := PrepareHelmArchive(context.Background(), buf.Bytes(), []byte("{}"), "test", previewTestNS)
	if e != nil {
		t.Fatal(e)
	}
	rows, e := DiscoverHelmBackends(prepared, previewTestNS, previewTestDomain)
	if e != nil || len(rows) != 5 {
		t.Fatalf("rendered rows=%d, error=%v", len(rows), e)
	}
}
