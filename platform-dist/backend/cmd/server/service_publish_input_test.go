package main

import "testing"

func TestPublicationDomains(t *testing.T) {
	for _, c := range []struct {
		host, issuer string
		ok           bool
	}{{"app.example.test", "local", true}, {"app.example.com", "production", true}, {"app.example.com", "staging", true}, {"app.example.test", "production", false}, {"api.twoja-domena.local", "local", false}, {"*.example.com", "production", false}, {"192.168.0.1", "production", false}, {"app..test", "local", false}, {"app.example.com", "local", false}, {"app.example.com", "unknown", false}} {
		if publishDomainValid(c.host, c.issuer) != c.ok {
			t.Errorf("%+v", c)
		}
	}
}
