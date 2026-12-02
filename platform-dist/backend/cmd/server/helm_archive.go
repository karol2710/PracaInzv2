package main

import (
	"archive/tar"
	"bytes"
	"compress/gzip"
	"fmt"
	"io"
	"path"
	"strings"
)

func checkChartArchive(data []byte) error {
	gz, err := gzip.NewReader(bytes.NewReader(data))
	if err != nil {
		return err
	}
	defer gz.Close()
	tr := tar.NewReader(io.LimitReader(gz, 64<<20))
	var total int64
	count := 0
	seen := map[string]bool{}
	for {
		h, err := tr.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return err
		}
		count++
		total += h.Size
		if count > 2000 || total > 32<<20 || h.Size < 0 {
			return fmt.Errorf("chart archive exceeds limits")
		}
		n := path.Clean(h.Name)
		if n == "." || strings.HasPrefix(n, "../") || n == ".." || path.IsAbs(n) || strings.Contains(h.Name, "\\") || seen[n] {
			return fmt.Errorf("unsafe chart path")
		}
		seen[n] = true
		if h.Typeflag != tar.TypeReg && h.Typeflag != tar.TypeDir {
			return fmt.Errorf("unsupported archive entry")
		}
		if strings.Contains("/"+n+"/", "/charts/") {
			return fmt.Errorf("bundled dependencies not supported")
		}
		if _, err := io.Copy(io.Discard, tr); err != nil {
			return err
		}
	}
	return nil
}
