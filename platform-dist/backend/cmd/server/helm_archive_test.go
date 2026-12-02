package main

import (
	"archive/tar"
	"bytes"
	"compress/gzip"
	"testing"
)

func testArchive(t *testing.T, headers ...tar.Header) []byte {
	t.Helper()
	var b bytes.Buffer
	g := gzip.NewWriter(&b)
	w := tar.NewWriter(g)
	for _, h := range headers {
		if err := w.WriteHeader(&h); err != nil {
			t.Fatal(err)
		}
		if h.Size > 0 {
			if _, err := w.Write(make([]byte, h.Size)); err != nil {
				t.Fatal(err)
			}
		}
	}
	if err := w.Close(); err != nil {
		t.Fatal(err)
	}
	if err := g.Close(); err != nil {
		t.Fatal(err)
	}
	return b.Bytes()
}
func TestChartArchiveSafety(t *testing.T) {
	cases := []struct {
		name    string
		headers []tar.Header
		reject  bool
	}{
		{"regular", []tar.Header{{Name: "app/Chart.yaml", Typeflag: tar.TypeReg, Mode: 0600, Size: 1}}, false},
		{"parent traversal", []tar.Header{{Name: "../outside", Typeflag: tar.TypeReg, Mode: 0600}}, true},
		{"absolute", []tar.Header{{Name: "/outside", Typeflag: tar.TypeReg, Mode: 0600}}, true},
		{"symlink", []tar.Header{{Name: "app/link", Typeflag: tar.TypeSymlink, Linkname: "/etc", Mode: 0600}}, true},
		{"bundled dependency", []tar.Header{{Name: "app/charts/dependency.tgz", Typeflag: tar.TypeReg, Mode: 0600}}, true},
		{"duplicate", []tar.Header{{Name: "app/Chart.yaml", Typeflag: tar.TypeReg, Mode: 0600}, {Name: "app/Chart.yaml", Typeflag: tar.TypeReg, Mode: 0600}}, true},
		{"expanded size", []tar.Header{{Name: "app/large", Typeflag: tar.TypeReg, Mode: 0600, Size: (32 << 20) + 1}}, true},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			err := checkChartArchive(testArchive(t, tc.headers...))
			if (err != nil) != tc.reject {
				t.Fatalf("reject=%v, got %v", tc.reject, err)
			}
		})
	}
	if err := checkChartArchive([]byte("not gzip")); err == nil {
		t.Fatal("invalid gzip accepted")
	}
}
