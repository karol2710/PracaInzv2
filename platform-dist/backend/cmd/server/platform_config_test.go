package main

import "testing"

func TestPlatformReservedDomain(t *testing.T) {
	t.Setenv("PLATFORM_ADMIN_HOST", "api.lan.test")
	for _, v := range []string{"api.lan.test", "sub.api.lan.test"} {
		if !platformReservedDomain(v) {
			t.Fatal(v)
		}
	}
	if platformReservedDomain("app.lan.test") {
		t.Fatal("normal client domain blocked")
	}
}
func TestPlatformBackupSettings(t *testing.T) {
	if e := validateBackupSettings("0 0 * * *", "720h"); e != nil {
		t.Fatal(e)
	}
	for _, v := range []string{"0 0 * * *\"", "@daily", "0  0 * * *"} {
		if validateBackupSettings(v, "720h") == nil {
			t.Fatal(v)
		}
	}
	if validateBackupSettings("0 0 * * *", "0h") == nil {
		t.Fatal("zero ttl")
	}
}
