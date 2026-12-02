package main

import (
	"fmt"
	"os"
	"regexp"
	"strings"
	"time"
)

func platformReservedDomain(domain string) bool {
	host := strings.ToLower(strings.TrimSpace(os.Getenv("PLATFORM_ADMIN_HOST")))
	if host == "" {
		host = "api.twoja-domena.local"
	}
	domain = strings.ToLower(domain)
	return domain == host || strings.HasSuffix(domain, "."+host)
}

// Validate syntax subset: five-field numeric cron. Velero validates the actual schedule.
// This also prevents template injection through installation settings.
var platformCronField = regexp.MustCompile(`^[0-9*/,-]+$`)

func validateBackupSettings(cron, ttl string) error {
	fields := strings.Fields(cron)
	if len(fields) != 5 || strings.Join(fields, " ") != cron {
		return fmt.Errorf("backup cron must have five space-separated numeric fields")
	}
	for _, f := range fields {
		if !platformCronField.MatchString(f) {
			return fmt.Errorf("invalid backup cron field")
		}
	}
	d, e := time.ParseDuration(ttl)
	if e != nil || d < time.Hour || !regexp.MustCompile(`^[0-9]+h$`).MatchString(ttl) {
		return fmt.Errorf("backup TTL must be positive whole hours")
	}
	return nil
}
