package main

import (
	"net"
	"regexp"
	"strings"
)

var publishDNSLabel = regexp.MustCompile(`^[a-z0-9]([a-z0-9-]*[a-z0-9])?$`)

func publishDomainValid(s, issuer string) bool {
	if len(s) > 253 || !strings.Contains(s, ".") || net.ParseIP(s) != nil || platformReservedDomain(s) {
		return false
	}
	for _, l := range strings.Split(s, ".") {
		if len(l) > 63 || !publishDNSLabel.MatchString(l) {
			return false
		}
	}
	if issuer == "local" {
		return strings.HasSuffix(s, ".test") || strings.HasSuffix(s, ".local")
	}
	return (issuer == "staging" || issuer == "production") && !strings.HasSuffix(s, ".test") && !strings.HasSuffix(s, ".local") && !strings.HasSuffix(s, ".localhost") && !strings.HasSuffix(s, ".invalid")
}
