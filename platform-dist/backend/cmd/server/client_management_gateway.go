package main

import (
	"encoding/hex"
	"fmt"
	"strings"
)

// A platform listener is associated with both a recorded route and a domain
// belonging to that client's namespace. A name/hostname alone is not proof.
type cmListenerOwner struct {
	Namespace string
	Domains   map[string]bool
}

func cmMap(v any) map[string]any               { m, _ := v.(map[string]any); return m }
func cmText(m map[string]any, k string) string { v, _ := m[k].(string); return v }
func cmListenerName(route string) (string, bool) {
	const prefix = "platform-route-"
	if !strings.HasPrefix(route, prefix) {
		return "", false
	}
	id := strings.TrimPrefix(route, prefix)
	if len(id) != 24 {
		return "", false
	}
	if _, e := hex.DecodeString(id); e != nil {
		return "", false
	}
	return "client-" + id, true
}
func cmFilterListeners(list []any, namespaces map[string]bool, owners map[string]cmListenerOwner) ([]any, []string, error) {
	keep := []any{}
	removed := []string{}
	seen := map[string]bool{}
	for _, raw := range list {
		m, ok := raw.(map[string]any)
		if !ok {
			return nil, nil, fmt.Errorf("invalid gateway listener")
		}
		name := cmText(m, "name")
		if name == "" || seen[name] {
			return nil, nil, fmt.Errorf("invalid or duplicate gateway listener name")
		}
		seen[name] = true
		sel := cmMap(cmMap(cmMap(m["allowedRoutes"])["namespaces"])["selector"])
		labels := cmMap(sel["matchLabels"])
		ns := cmText(labels, "kubernetes.io/metadata.name")
		scope := cmMap(cmMap(m["allowedRoutes"])["namespaces"])
		tls := cmMap(m["tls"])
		refs, _ := tls["certificateRefs"].([]any)
		owner, expected := owners[name]
		associated := expected || namespaces[ns]
		for _, ref := range refs {
			if namespaces[cmText(cmMap(ref), "namespace")] {
				associated = true
			}
		}
		if !associated {
			keep = append(keep, raw)
			continue
		}
		// Refuse to touch listeners whose current specification no longer matches
		// the platform-generated ownership shape. Never silently remove shared ones.
		exact := false
		if expected && namespaces[owner.Namespace] && ns == owner.Namespace && len(labels) == 1 && len(sel) == 1 && cmText(scope, "from") == "Selector" && cmText(m, "protocol") == "HTTPS" && cmText(tls, "mode") == "Terminate" && owner.Domains[cmText(m, "hostname")] && len(refs) == 1 {
			ref := cmMap(refs[0])
			kind := cmText(ref, "kind")
			exact = cmText(ref, "namespace") == owner.Namespace && (cmText(ref, "name") == "platform-client-tls" || cmText(ref, "name") == "platform-tls-"+strings.TrimPrefix(name, "client-")) && cmText(ref, "group") == "" && (kind == "" || kind == "Secret")
		}
		if !exact {
			return nil, nil, fmt.Errorf("gateway listener %s has ambiguous ownership; reconcile it manually", name)
		}
		removed = append(removed, name)
	}
	if len(keep) == 0 {
		return nil, nil, fmt.Errorf("refusing to remove all gateway listeners")
	}
	return keep, removed, nil
}
