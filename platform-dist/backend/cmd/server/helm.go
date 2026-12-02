package main

import (
	"bytes"
	"context"
	"crypto/sha256"
	"fmt"
	"io"
	"sort"
	"strings"

	"helm.sh/helm/v3/pkg/chart/loader"
	"helm.sh/helm/v3/pkg/chartutil"
	"helm.sh/helm/v3/pkg/engine"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/util/validation"
	"k8s.io/apimachinery/pkg/util/yaml"
)

// PreparedHelm is a validated snapshot, not an installed Helm release.
type PreparedHelm struct {
	ChartSHA256 string
	Objects     []*unstructured.Unstructured
}

// PrepareHelmArchive accepts a trusted, locally acquired archive. Remote fetching
// is deliberately separate; do not pass arbitrary URLs to Helm downloaders.
func PrepareHelmArchive(ctx context.Context, archive, values []byte, release, namespace string) (*PreparedHelm, error) {
	if err := ctx.Err(); err != nil {
		return nil, err
	}
	if len(archive) == 0 || len(archive) > 10<<20 || len(values) > 5<<20 {
		return nil, fmt.Errorf("invalid chart or values size")
	}
	if len(validation.IsDNS1123Label(release)) != 0 || len(release) > 53 || len(validation.IsDNS1123Label(namespace)) != 0 {
		return nil, fmt.Errorf("invalid release or namespace")
	}
	// Bound decompressed archive before passing it to Helm.
	if err := checkChartArchive(archive); err != nil {
		return nil, err
	}
	ch, err := loader.LoadArchive(bytes.NewReader(archive))
	if err != nil {
		return nil, fmt.Errorf("load chart: %w", err)
	}
	if len(ch.Dependencies()) != 0 || len(ch.Metadata.Dependencies) != 0 {
		return nil, fmt.Errorf("chart dependencies not supported in initial version")
	}
	if len(ch.CRDObjects()) != 0 || ch.Metadata.Type == "library" {
		return nil, fmt.Errorf("CRDs and library charts forbidden")
	}
	vals, err := chartutil.ReadValues(values)
	if err != nil {
		return nil, fmt.Errorf("invalid values YAML")
	}
	rv, err := chartutil.ToRenderValues(ch, vals, chartutil.ReleaseOptions{Name: release, Namespace: namespace, Revision: 1, IsInstall: true}, chartutil.DefaultCapabilities)
	if err != nil {
		return nil, fmt.Errorf("invalid chart values")
	}
	rendered, err := (engine.Engine{}).Render(ch, rv)
	if err != nil {
		return nil, fmt.Errorf("chart rendering failed")
	}
	keys := make([]string, 0, len(rendered))
	for k := range rendered {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	out := &PreparedHelm{ChartSHA256: fmt.Sprintf("%x", sha256.Sum256(archive))}
	total := 0
	for _, k := range keys {
		if err := ctx.Err(); err != nil {
			return nil, err
		}
		if strings.HasSuffix(k, "/NOTES.txt") {
			continue
		}
		total += len(rendered[k])
		if total > 10<<20 {
			return nil, fmt.Errorf("rendered manifests too large")
		}
		dec := yaml.NewYAMLOrJSONDecoder(strings.NewReader(rendered[k]), 4096)
		for {
			var obj unstructured.Unstructured
			err := dec.Decode(&obj)
			if err == io.EOF {
				break
			}
			if err != nil {
				return nil, fmt.Errorf("invalid rendered manifest")
			}
			if len(obj.Object) == 0 {
				continue
			}
			if obj.GetNamespace() == "" {
				obj.SetNamespace(namespace)
			}
			if _, ok := obj.GetAnnotations()["helm.sh/hook"]; ok {
				return nil, fmt.Errorf("Helm hooks forbidden")
			}
			out.Objects = append(out.Objects, &obj)
			if len(out.Objects) > 500 {
				return nil, fmt.Errorf("too many manifests")
			}
		}
	}
	if err := ValidateHelmObjects(out.Objects, namespace); err != nil {
		return nil, err
	}
	return out, nil
}
