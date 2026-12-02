package main

import (
	"context"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"time"
)

func baseCreationInput() ClientInput {
	pv := 2
	return ClientInput{ClientName: "Test Client", RateLimitRPS: 100, Namespaces: []NamespaceInput{{Name: previewTestNS, CPULimit: "1", MemoryLimit: "512Mi", StorageLimit: "5Gi", PVLimit: &pv}}}
}
func TestPreviewFingerprintAndOwner(t *testing.T) {
	in := baseCreationInput()
	values := []byte("key: value")
	f := helmPreviewFingerprint(in, values)
	in.PreviewID = "ignored"
	in.Expose = []string{"ignored"}
	if helmPreviewFingerprint(in, values) != f {
		t.Fatal("preview selection changed fingerprint")
	}
	if helmPreviewFingerprint(in, []byte("key: other")) == f {
		t.Fatal("values not bound to preview")
	}
	in.RateLimitRPS++
	if helmPreviewFingerprint(in, values) == f {
		t.Fatal("client fields not bound to preview")
	}
	id, _, err := saveHelmPreview(100001, f, &PreparedHelm{})
	if err != nil {
		t.Fatal(err)
	}
	defer removeHelmPreview(id)
	if _, err = findHelmPreview(id, 100001, f); err != nil {
		t.Fatal(err)
	}
	if _, err = findHelmPreview(id, 100002, f); err == nil {
		t.Fatal("other admin used preview")
	}
	if _, err = findHelmPreview(id, 100001, [32]byte{}); err == nil {
		t.Fatal("changed request accepted")
	}
	helmPreviews.Lock()
	helmPreviews.items[id].expires = time.Now().Add(-time.Second)
	helmPreviews.Unlock()
	if _, err = findHelmPreview(id, 100001, f); err == nil {
		t.Fatal("expired preview accepted")
	}
}
func TestPreviewRequiresAdminAndEnableFlag(t *testing.T) {
	t.Setenv("HELM_PREVIEW_ENABLED", "false")
	t.Setenv("HELM_DEPLOYMENT_ENABLED", "false")
	for _, tc := range []struct {
		name   string
		user   *AuthUser
		status int
	}{{"no session", nil, 401}, {"client", &AuthUser{ID: 1, Role: "client"}, 403}, {"disabled", &AuthUser{ID: 1, Role: "admin"}, 503}} {
		t.Run(tc.name, func(t *testing.T) {
			r := httptest.NewRequest(http.MethodPost, "/api/v1/helm/preview", strings.NewReader("{}"))
			if tc.user != nil {
				r = r.WithContext(context.WithValue(r.Context(), authContextKey{}, *tc.user))
			}
			w := httptest.NewRecorder()
			helmPreviewHandler(w, r)
			if w.Code != tc.status {
				t.Fatalf("status=%d want %d", w.Code, tc.status)
			}
		})
	}
}
