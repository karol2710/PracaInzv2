package main

import (
	"reflect"
	"testing"
)

func TestPublishObjectOwnership(t *testing.T) {
	cases := []struct {
		name                      string
		reserved                  bool
		key, marker, receipt, uid string
		want                      bool
	}{
		{"new foreign object", false, "", "", "u", "u", false},
		{"recorded legacy", true, "", "", "u", "u", true},
		{"legacy without receipt", true, "", "", "", "u", false},
		{"recorded new", true, "k", "k", "u", "u", true},
		{"recorded replaced despite matching marker", true, "k", "k", "u", "other", false},
		{"recover crash before receipt", true, "k", "k", "", "u", true},
		{"foreign marker", true, "k", "other", "u", "u", false},
		{"unmarked unreceipted object", true, "k", "", "", "u", false},
		{"legacy marker cannot establish ownership", true, "", "other", "u", "u", false},
		{"no UID", true, "k", "k", "", "", false},
		{"legacy receipt after adoption", true, "k", "", "u", "u", true},
	}
	for _, c := range cases {
		t.Run(c.name, func(t *testing.T) {
			if got := publishOwnsObject(c.reserved, c.key, c.marker, c.receipt, c.uid); got != c.want {
				t.Fatalf("got %t want %t", got, c.want)
			}
		})
	}
}
func pubTestListener(name, host, protocol string) map[string]any {
	return map[string]any{"name": name, "hostname": host, "protocol": protocol, "port": int64(443)}
}
func TestPublishListenerRetry(t *testing.T) {
	http := pubTestListener("http", "", "HTTP")
	want := pubTestListener("client-a", "site.example.test", "HTTPS")
	original := []any{http}
	list, changed, e := publishListenerPlan(original, want, false)
	if e != nil || !changed || len(list) != 2 || len(original) != 1 {
		t.Fatalf("append failed: %v", e)
	}
	again, changed, e := publishListenerPlan(list, want, true)
	if e != nil || changed || !reflect.DeepEqual(list, again) {
		t.Fatalf("idempotent listener failed: %v", e)
	}
	if _, _, e = publishListenerPlan(list, want, false); e == nil {
		t.Fatal("unowned existing listener accepted")
	}
	altered := pubTestListener("client-a", "site.example.test", "HTTPS")
	altered["port"] = int64(444)
	if _, _, e = publishListenerPlan([]any{http, altered}, want, true); e == nil {
		t.Fatal("modified listener accepted")
	}
	if _, _, e = publishListenerPlan([]any{http, pubTestListener("other", "site.example.test", "HTTPS")}, want, true); e == nil {
		t.Fatal("duplicate hostname accepted")
	}
	if _, _, e = publishListenerPlan([]any{http, pubTestListener("wild", "*.example.test", "HTTPS")}, want, true); e == nil {
		t.Fatal("wildcard conflict accepted")
	}
	if _, _, e = publishListenerPlan([]any{http, pubTestListener("https", "", "HTTPS")}, want, true); e == nil {
		t.Fatal("catchall HTTPS conflict accepted")
	}
	if _, _, e = publishListenerPlan([]any{http, http}, want, true); e == nil {
		t.Fatal("duplicate listener name accepted")
	}
}
func TestPublishAtListenerLimit(t *testing.T) {
	want := pubTestListener("client-a", "site.example.test", "HTTPS")
	list := []any{want}
	for i := 0; i < 63; i++ {
		list = append(list, pubTestListener(string(rune('A'+i)), string(rune('A'+i))+".other.test", "HTTPS"))
	}
	if _, changed, e := publishListenerPlan(list, want, true); e != nil || changed {
		t.Fatalf("owned existing listener at limit rejected: %v", e)
	}
	if _, _, e := publishListenerPlan(list, pubTestListener("new", "new.other.test", "HTTPS"), false); e == nil {
		t.Fatal("capacity exceeded")
	}
}
