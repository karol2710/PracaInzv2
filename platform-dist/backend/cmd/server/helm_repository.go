package main

import (
	"context"
	"crypto/sha256"
	"fmt"
	"net/url"
	"sigs.k8s.io/yaml"
	"strings"
)

// Only exact chart name and version; no redirects, OCI, credentials or automatic dependencies.
func FetchRepositoryChart(ctx context.Context, repository, name, version string, allowedHosts []string) ([]byte, error) {
	base, err := url.Parse(repository)
	if err != nil || base.Scheme != "https" || base.Hostname() == "" || base.User != nil || base.RawQuery != "" || base.Fragment != "" {
		return nil, fmt.Errorf("invalid repository URL")
	}
	base.Path = strings.TrimRight(base.Path, "/") + "/"
	base.RawPath = ""
	indexURL := base.ResolveReference(&url.URL{Path: "index.yaml"})
	for i := range allowedHosts {
		allowedHosts[i] = strings.TrimSpace(allowedHosts[i])
	}
	raw, err := DownloadHelmArchive(ctx, indexURL.String(), allowedHosts)
	if err != nil {
		return nil, err
	}
	var index struct {
		Entries map[string][]struct {
			Version string   `json:"version"`
			URLs    []string `json:"urls"`
			Digest  string   `json:"digest"`
		} `json:"entries"`
	}
	if err = yaml.Unmarshal(raw, &index); err != nil {
		return nil, fmt.Errorf("invalid repository index")
	}
	found := false
	var target, digest string
	for _, entry := range index.Entries[name] {
		if entry.Version != version {
			continue
		}
		if found || len(entry.URLs) == 0 {
			return nil, fmt.Errorf("ambiguous or missing chart URL")
		}
		found = true
		target = entry.URLs[0]
		digest = strings.ToLower(entry.Digest)
	}
	if !found || len(digest) != 64 {
		return nil, fmt.Errorf("chart version or SHA256 missing")
	}
	ref, err := url.Parse(target)
	if err != nil {
		return nil, err
	}
	archive, err := DownloadHelmArchive(ctx, base.ResolveReference(ref).String(), allowedHosts)
	if err != nil {
		return nil, err
	}
	if fmt.Sprintf("%x", sha256.Sum256(archive)) != digest {
		return nil, fmt.Errorf("chart digest mismatch")
	}
	return archive, nil
}
