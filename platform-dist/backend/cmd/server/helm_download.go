package main

import (
	"context"
	"fmt"
	"io"
	"net"
	"net/http"
	"net/netip"
	"net/url"
	"strings"
	"time"
)

// Only operator-configured exact hosts are trusted. Never populate allowedHosts from client input.
func DownloadHelmArchive(ctx context.Context, rawURL string, allowedHosts []string) ([]byte, error) {
	u, err := url.Parse(rawURL)
	if err != nil || u.Scheme != "https" || u.User != nil || u.Hostname() == "" || u.Fragment != "" || (u.Port() != "" && u.Port() != "443") {
		return nil, fmt.Errorf("invalid chart HTTPS URL")
	}
	host := strings.ToLower(u.Hostname())
	allowed := false
	for _, h := range allowedHosts {
		if host == strings.ToLower(h) {
			allowed = true
		}
	}
	if !allowed {
		return nil, fmt.Errorf("chart host not approved")
	}
	ctx, cancel := context.WithTimeout(ctx, 45*time.Second)
	defer cancel()
	transport := &http.Transport{TLSHandshakeTimeout: 10 * time.Second, ResponseHeaderTimeout: 15 * time.Second, DisableCompression: true, MaxResponseHeaderBytes: 1 << 20,
		DialContext: func(ctx context.Context, network, address string) (net.Conn, error) {
			h, p, e := net.SplitHostPort(address)
			if e != nil || !strings.EqualFold(h, host) || p != "443" {
				return nil, fmt.Errorf("unexpected chart destination")
			}
			ips, e := resolveChartIPv4(ctx, net.DefaultResolver, h)
			if e != nil {
				return nil, e
			}
			d := net.Dialer{Timeout: 10 * time.Second}
			return d.DialContext(ctx, "tcp4", net.JoinHostPort(ips[0].Unmap().String(), p))
		}}
	defer transport.CloseIdleConnections()
	client := &http.Client{Transport: transport, Timeout: 45 * time.Second, CheckRedirect: func(*http.Request, []*http.Request) error { return http.ErrUseLastResponse }}
	req, err := http.NewRequestWithContext(ctx, http.MethodGet, u.String(), nil)
	if err != nil {
		return nil, fmt.Errorf("invalid chart request")
	}
	resp, err := client.Do(req)
	if err != nil {
		// Strip the outer URL error so repository URLs and query strings are not logged.
		if ue, ok := err.(*url.Error); ok {
			return nil, fmt.Errorf("chart download failed: %w", ue.Err)
		}
		return nil, fmt.Errorf("chart download failed")
	}
	defer resp.Body.Close()
	if resp.StatusCode != http.StatusOK || resp.ContentLength > 10<<20 {
		return nil, fmt.Errorf("chart response rejected: HTTP %d", resp.StatusCode)
	}
	b, err := io.ReadAll(io.LimitReader(resp.Body, (10<<20)+1))
	if err != nil || len(b) == 0 || len(b) > 10<<20 {
		return nil, fmt.Errorf("invalid chart download size")
	}
	return b, nil
}

func publicChartIP(ip netip.Addr) bool {
	ip = ip.Unmap()
	// IPv4 only initially; reject special-purpose ranges as well as private networks.
	if !ip.Is4() || !ip.IsGlobalUnicast() || ip.IsPrivate() || ip.IsLoopback() || ip.IsLinkLocalUnicast() {
		return false
	}
	for _, s := range []string{"0.0.0.0/8", "100.64.0.0/10", "192.0.0.0/24", "192.0.2.0/24", "192.88.99.0/24", "198.18.0.0/15", "198.51.100.0/24", "203.0.113.0/24", "240.0.0.0/4"} {
		if netip.MustParsePrefix(s).Contains(ip) {
			return false
		}
	}
	return true
}

// Query A records only: IPv6 is intentionally unsupported by this downloader.
// Reject the entire IPv4 answer if any address is not public; dial only a checked IP.
type chartIPResolver interface {
	LookupNetIP(context.Context, string, string) ([]netip.Addr, error)
}

func resolveChartIPv4(ctx context.Context, resolver chartIPResolver, host string) ([]netip.Addr, error) {
	ips, err := resolver.LookupNetIP(ctx, "ip4", host)
	if err != nil || len(ips) == 0 {
		return nil, fmt.Errorf("chart IPv4 DNS resolution failed")
	}
	for _, ip := range ips {
		if !publicChartIP(ip) {
			return nil, fmt.Errorf("non-public chart destination")
		}
	}
	return ips, nil
}
