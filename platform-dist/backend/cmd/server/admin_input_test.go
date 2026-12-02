package main

import (
	"strings"
	"testing"
)

func TestValidAdminInput(t *testing.T) {
	for _, tc := range []struct {
		name, login, password string
		create, want          bool
	}{
		{"create", "new-admin", "a-long-password", true, true},
		{"empty login", "", "a-long-password", true, false},
		{"long login", strings.Repeat("a", 101), "a-long-password", true, false},
		{"control login", "bad\nlogin", "a-long-password", true, false},
		{"create without password", "admin", "", true, false},
		{"short password", "admin", "12345678901", true, false},
		{"rename only", "admin2", "", false, true},
		{"update short password", "admin", "123", false, false},
		{"unicode password", "admin", strings.Repeat("ą", 12), true, true},
		{"oversize password", "admin", strings.Repeat("a", 1025), true, false},
	} {
		t.Run(tc.name, func(t *testing.T) {
			if got := validAdminInput(adminInput{Login: tc.login, Password: tc.password}, tc.create); got != tc.want {
				t.Fatalf("got %v want %v", got, tc.want)
			}
		})
	}
}
