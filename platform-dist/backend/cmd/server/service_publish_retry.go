package main

import (
	"fmt"
	"reflect"
	"strings"
)

const publicationAnnotation = "platform.local/publication-id"

// A durable receipt wins over annotations, so a deleted/recreated resource is
// never silently adopted. Only an unreceipted object carrying the unique,
// previously committed intent marker can be recovered after an interrupted POST.
func publishOwnsObject(reserved bool, key, marker, receipt, actualUID string) bool {
	if !reserved || actualUID == "" {
		return false
	}
	if marker != "" && (key == "" || marker != key) {
		return false
	}
	if receipt != "" {
		return receipt == actualUID
	}
	return key != "" && marker == key
}

// Listener has no object UID or metadata. Ownership requires a recorded route,
// durable intent, and an exact listener specification. No foreign listener is
// overwritten, and a repeated submission works even at the 64-listener limit.
func publishListenerPlan(list []any, want map[string]any, allowExisting bool) ([]any, bool, error) {
	name, host := cmText(want, "name"), cmText(want, "hostname")
	found := false
	names := map[string]bool{}
	for _, raw := range list {
		m, ok := raw.(map[string]any)
		if !ok {
			return nil, false, fmt.Errorf("invalid Gateway listener")
		}
		n, h := cmText(m, "name"), cmText(m, "hostname")
		if n == "" || names[n] {
			return nil, false, fmt.Errorf("duplicate or invalid Gateway listener")
		}
		names[n] = true
		if n == name {
			if !allowExisting || !reflect.DeepEqual(m, want) {
				return nil, false, fmt.Errorf("Gateway listener ownership/specification conflict")
			}
			found = true
			continue
		}
		// The shared HTTP redirect listener is intentionally hostname-less.
		if h == host || (strings.HasPrefix(h, "*.") && strings.HasSuffix(host, h[1:])) || (h == "" && cmText(m, "protocol") == "HTTPS") {
			return nil, false, fmt.Errorf("Gateway hostname conflict")
		}
	}
	if found {
		return list, false, nil
	}
	if len(list) >= 64 {
		return nil, false, fmt.Errorf("Gateway listener capacity unavailable")
	}
	next := append(append([]any(nil), list...), want)
	return next, true, nil
}
