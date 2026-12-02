package main

import (
	corev1 "k8s.io/api/core/v1"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/types"
	"testing"
)

func TestManualNamespaceIdentity(t *testing.T) {
	n := &corev1.Namespace{ObjectMeta: metav1.ObjectMeta{Name: "client-a", UID: types.UID("abc"), Labels: map[string]string{"platform-client": "true"}}, Status: corev1.NamespaceStatus{Phase: corev1.NamespaceActive}}
	if !manualNamespaceOK(n, "abc") || manualNamespaceOK(n, "different") || manualNamespaceOK(n, "") {
		t.Fatal("UID check failed")
	}
	n.Labels["pod-security.kubernetes.io/enforce"] = "privileged"
	if !manualNamespaceOK(n, "abc") {
		t.Fatal("namespace policy should be enforced by Kubernetes, not this lookup")
	}
	delete(n.Labels, "platform-client")
	if manualNamespaceOK(n, "abc") {
		t.Fatal("non-client namespace accepted")
	}
}
func TestManualBuildKubernetesObject(t *testing.T) {
	in := testManualPod()
	o, g, e := buildManualResource(in)
	if e != nil {
		t.Fatal(e)
	}
	if o.GetKind() != "Pod" || o.GetNamespace() != in.Namespace || g.Resource != "pods" {
		t.Fatal("bad object/GVR")
	}
}

func TestManualResourceGVRAndScope(t *testing.T) {
	for kind, def := range manualKinds {
		t.Run(kind, func(t *testing.T) {
			var in manualResourceInput
			switch kind {
			case "Pod":
				in = testManualPod()
			case "Deployment":
				in = testManualPod()
				in.Kind = kind
				in.Deployment = &manualDeploymentInput{Selector: manualTestRaw(`{"matchLabels":{"app":"example"}}`)}
			default:
				fields := `{}`
				for _, f := range def.Fields {
					if f == "spec" {
						fields = `{"spec":{}}`
					}
				}
				in = extendedInput(kind, fields)
			}
			o, g, e := buildManualResource(in)
			if e != nil {
				t.Fatal(e)
			}
			if g.Group != def.Group || g.Version != def.Version || g.Resource != def.Resource || o.GetKind() != kind || o.GetAPIVersion() != def.apiVersion() {
				t.Fatal("bad GVR/GVK")
			}
			if def.Global != (o.GetNamespace() == "") {
				t.Fatal("bad scope")
			}
		})
	}
}
