package main

import (
	"context"
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"log"
	"net/http"
	"os"
	"strings"
	"sync"
	"time"
)

const helmPreviewTTL = 10 * time.Minute
const maxHelmPreviews = 3

type helmPreviewSnapshot struct {
	owner       int64
	fingerprint [32]byte
	prepared    *PreparedHelm
	expires     time.Time
}

var helmPreviews = struct {
	sync.Mutex
	items map[string]*helmPreviewSnapshot
}{items: map[string]*helmPreviewSnapshot{}}

func helmPreviewFingerprint(in ClientInput, values []byte) [32]byte {
	in.PreviewID = ""
	in.Expose = nil
	b, _ := json.Marshal(in) // ClientInput contains only JSON-serializable fields.
	h := sha256.New()
	h.Write(b)
	h.Write([]byte{0})
	h.Write(values)
	var out [32]byte
	copy(out[:], h.Sum(nil))
	return out
}

func pruneHelmPreviews(now time.Time) { // caller holds mutex
	for k, v := range helmPreviews.items {
		if !now.Before(v.expires) {
			delete(helmPreviews.items, k)
		}
	}
}

func saveHelmPreview(owner int64, fingerprint [32]byte, prepared *PreparedHelm) (string, time.Time, error) {
	var token [32]byte
	if _, err := rand.Read(token[:]); err != nil {
		return "", time.Time{}, err
	}
	id := hex.EncodeToString(token[:])
	now := time.Now()
	expires := now.Add(helmPreviewTTL)
	helmPreviews.Lock()
	defer helmPreviews.Unlock()
	pruneHelmPreviews(now)
	for k, v := range helmPreviews.items {
		if v.owner == owner {
			delete(helmPreviews.items, k)
		}
	}
	if len(helmPreviews.items) >= maxHelmPreviews {
		return "", time.Time{}, fmt.Errorf("preview cache full")
	}
	helmPreviews.items[id] = &helmPreviewSnapshot{owner: owner, fingerprint: fingerprint, prepared: prepared, expires: expires}
	return id, expires, nil
}

func findHelmPreview(id string, owner int64, fingerprint [32]byte) (*helmPreviewSnapshot, error) {
	if len(id) != 64 {
		return nil, fmt.Errorf("invalid preview ID")
	}
	helmPreviews.Lock()
	defer helmPreviews.Unlock()
	pruneHelmPreviews(time.Now())
	snap, ok := helmPreviews.items[id]
	if !ok || snap.owner != owner || snap.fingerprint != fingerprint {
		return nil, fmt.Errorf("preview unavailable")
	}
	return snap, nil // snapshots are immutable; deployer deep-copies before submission.
}
func removeHelmPreview(id string) {
	helmPreviews.Lock()
	defer helmPreviews.Unlock()
	delete(helmPreviews.items, id)
}

// Preview is admin-only and performs no client database or Kubernetes writes.
// It may be enabled independently from actual Helm deployment for testing.
func helmPreviewHandler(w http.ResponseWriter, r *http.Request) {
	u, ok := requireClientAdmin(w, r)
	if !ok {
		return
	}
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}
	if os.Getenv("HELM_PREVIEW_ENABLED") != "true" && os.Getenv("HELM_DEPLOYMENT_ENABLED") != "true" {
		http.Error(w, "Helm preview disabled", 503)
		return
	}
	hosts := strings.Split(os.Getenv("HELM_ALLOWED_HOSTS"), ",")
	if strings.TrimSpace(os.Getenv("HELM_ALLOWED_HOSTS")) == "" {
		http.Error(w, "Helm allowlist not configured", 503)
		return
	}
	select {
	case clientCreateSlot <- struct{}{}:
		defer func() { <-clientCreateSlot }()
	default:
		http.Error(w, "Another provisioning or preview operation is running", 429)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 2*time.Minute)
	defer cancel()
	r = r.WithContext(ctx)
	in, values, err := readClientCreation(w, r)
	if err != nil {
		http.Error(w, "Invalid preview request", 400)
		return
	}
	if in.PreviewID != "" || len(in.Expose) > 0 {
		http.Error(w, "Preview must not contain a previous selection", 400)
		return
	}
	plan, err := buildClientPlan(&in)
	if err != nil || len(in.HelmReleases) != 1 {
		http.Error(w, "Invalid Helm preview configuration", 422)
		return
	}
	h := in.HelmReleases[0]
	archive, err := FetchRepositoryChart(ctx, in.HelmRepositories[0].RepositoryURL, h.ChartName, h.ChartVersion, hosts)
	if err != nil {
		log.Printf("helm preview: chart download rejected: %v", err)
		http.Error(w, "Chart download rejected", 422)
		return
	}
	prepared, err := PrepareHelmArchive(ctx, archive, values, h.ReleaseName, plan.Params.Namespace)
	if err != nil {
		http.Error(w, "Chart rendering or security validation rejected", 422)
		return
	}
	if err = ctx.Err(); err != nil {
		http.Error(w, "Preview expired", 408)
		return
	}
	candidates, err := DiscoverHelmBackends(prepared, plan.Params.Namespace, plan.Params.Domain)
	if err != nil {
		http.Error(w, "Chart backend discovery rejected", 422)
		return
	}
	id, expires, err := saveHelmPreview(u.ID, helmPreviewFingerprint(in, values), prepared)
	if err != nil {
		http.Error(w, "Preview cache unavailable; retry later", 503)
		return
	}
	writeJSON(w, 200, map[string]interface{}{"previewId": id, "expiresAt": expires, "chartSha256": prepared.ChartSHA256, "domain": plan.Params.Domain, "backends": candidates, "maxSelectedBackends": maxSelectedBackends})
}
