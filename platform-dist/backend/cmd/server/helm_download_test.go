package main

import (
	"context"
	"net/netip"
	"testing"
)

func TestChartIPPolicy(t *testing.T) {
	for _, s := range []string{"127.0.0.1", "192.168.0.22", "192.168.0.201", "10.42.0.57", "10.43.131.154", "169.254.169.254", "100.64.0.1", "172.16.0.1", "0.0.0.0", "::1", "::ffff:192.168.0.22", "198.18.0.1", "192.0.2.1", "224.0.0.1"} {
		t.Run(s, func(t *testing.T) {
			if publicChartIP(netip.MustParseAddr(s)) {
				t.Fatal("non-public IP accepted")
			}
		})
	}
	if !publicChartIP(netip.MustParseAddr("8.8.8.8")) {
		t.Fatal("public IPv4 rejected")
	}
}
func TestChartURLRejection(t *testing.T) {
	for _, s := range []string{"http://charts.example.com/chart.tgz", "https://user:pass@charts.example.com/chart.tgz", "https://charts.example.com:8443/chart.tgz", "https://charts.example.com/chart.tgz#fragment", "https://charts.example.com.evil.invalid/chart.tgz", "file:///etc/passwd", "https://192.168.0.22/chart.tgz"} {
		t.Run(s, func(t *testing.T) {
			if _, err := DownloadHelmArchive(context.Background(), s, []string{"charts.example.com"}); err == nil {
				t.Fatal("invalid URL accepted")
			}
		})
	}
}

type fakeChartResolver struct {
	t   *testing.T
	ips []netip.Addr
}

func (r fakeChartResolver) LookupNetIP(_ context.Context, network, host string) ([]netip.Addr, error) {
	r.t.Helper()
	if network != "ip4" || host != "raw.githubusercontent.com" {
		r.t.Fatalf("unexpected lookup %s %s", network, host)
	}
	return r.ips, nil
}
func TestChartIPv4Resolution(t *testing.T) {
	for _, tc := range []struct {
		name string
		ips  []string
		ok   bool
	}{
		{"public A records", []string{"185.199.108.133", "185.199.109.133"}, true},
		{"mixed public and private A", []string{"185.199.108.133", "10.43.0.10"}, false},
		{"unexpected IPv6", []string{"2606:50c0:8001::154"}, false},
		{"no A records", nil, false},
	} {
		t.Run(tc.name, func(t *testing.T) {
			var ips []netip.Addr
			for _, s := range tc.ips {
				ips = append(ips, netip.MustParseAddr(s))
			}
			_, err := resolveChartIPv4(context.Background(), fakeChartResolver{t, ips}, "raw.githubusercontent.com")
			if (err == nil) != tc.ok {
				t.Fatalf("unexpected result: %v", err)
			}
		})
	}
}
