package main

import (
	"crypto/sha256"
	"fmt"
	"sort"
	"strings"

	corev1 "k8s.io/api/core/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/labels"
	"k8s.io/apimachinery/pkg/runtime"
	"k8s.io/apimachinery/pkg/util/intstr"
	"k8s.io/apimachinery/pkg/util/validation"
)

// HelmBackendCandidate describes a port, not a proof that it speaks HTTP.
// Only administrator-selected, selectable entries may be published.
type HelmBackendCandidate struct {
	ID          string   `json:"id"`
	Source      string   `json:"source"` // service or container
	Name        string   `json:"name"`
	Port        int32    `json:"port"`
	PortName    string   `json:"portName,omitempty"`
	TargetPort  string   `json:"targetPort"`
	Protocol    string   `json:"protocol"`
	Workloads   []string `json:"workloads"`
	ServiceName string   `json:"serviceName"`
	ServicePort int32    `json:"servicePort"`
	Domain      string   `json:"domain,omitempty"`
	Selectable  bool     `json:"selectable"`
	Reason      string   `json:"reason,omitempty"`
	selector    map[string]string
}

type scannedWorkload struct {
	kind, name string
	template   corev1.PodTemplateSpec
}

func (w scannedWorkload) key() string      { return w.kind + "/" + w.name }
func (w scannedWorkload) persistent() bool { return w.kind == "Deployment" || w.kind == "StatefulSet" }

func scanWorkloads(objects []*unstructured.Unstructured) ([]scannedWorkload, error) {
	out := []scannedWorkload{}
	for _, o := range objects {
		var path []string
		switch o.GetAPIVersion() + "/" + o.GetKind() {
		case "apps/v1/Deployment", "apps/v1/StatefulSet", "batch/v1/Job":
			path = []string{"spec", "template"}
		case "batch/v1/CronJob":
			path = []string{"spec", "jobTemplate", "spec", "template"}
		default:
			continue
		}
		m, ok, err := unstructured.NestedMap(o.Object, path...)
		if err != nil || !ok {
			return nil, fmt.Errorf("invalid workload template")
		}
		var tpl corev1.PodTemplateSpec
		if err = runtime.DefaultUnstructuredConverter.FromUnstructured(m, &tpl); err != nil {
			return nil, fmt.Errorf("invalid workload template")
		}
		out = append(out, scannedWorkload{o.GetKind(), o.GetName(), tpl})
	}
	return out, nil
}

func matchingWorkloads(workloads []scannedWorkload, selector map[string]string) []scannedWorkload {
	out := []scannedWorkload{}
	if len(selector) == 0 {
		return out
	}
	s := labels.SelectorFromSet(labels.Set(selector))
	for _, w := range workloads {
		if s.Matches(labels.Set(w.template.Labels)) {
			out = append(out, w)
		}
	}
	return out
}

func backendID(ns, source, name string, port int32, protocol, portName string) string {
	return fmt.Sprintf("%x", sha256.Sum256([]byte(fmt.Sprintf("%s\x00%s\x00%s\x00%d\x00%s\x00%s", ns, source, name, port, protocol, portName))))[:24]
}

func backendDomain(base, name, id string, port int32) string {
	slug := strings.ToLower(strings.ReplaceAll(strings.ReplaceAll(name, "/", "-"), ".", "-"))
	if len(slug) > 35 {
		slug = slug[:35]
	}
	slug = strings.Trim(slug, "-")
	if slug == "" {
		slug = "app"
	}
	return fmt.Sprintf("%s-%d-%s.%s", slug, port, id[:8], base)
}

func normalizeTCP(p corev1.Protocol) bool { return p == "" || p == corev1.ProtocolTCP }

// targetForWorkload resolves a named TCP target or a numeric Service target.
// A numeric target need not be declared as containerPort in Kubernetes.
func targetForWorkload(w scannedWorkload, sp corev1.ServicePort) (int32, bool) {
	if sp.TargetPort.Type == intstr.Int {
		p := sp.TargetPort.IntVal
		if p == 0 {
			p = sp.Port
		}
		return p, p >= 1 && p <= 65535
	}
	if sp.TargetPort.Type != intstr.String || sp.TargetPort.StrVal == "" {
		return 0, false
	}
	var result int32
	for _, c := range w.template.Spec.Containers {
		for _, p := range c.Ports {
			if p.Name == sp.TargetPort.StrVal && normalizeTCP(p.Protocol) {
				if result != 0 && result != p.ContainerPort {
					return 0, false
				}
				result = p.ContainerPort
			}
		}
	}
	return result, result >= 1 && result <= 65535
}

// DiscoverHelmBackends analyzes only the validated, rendered snapshot. No cluster
// queries or writes are performed. Existing Service selectors are resolved against
// chart pod templates; headless, non-TCP and unresolved ports remain nonselectable.
func DiscoverHelmBackends(prepared *PreparedHelm, namespace, baseDomain string) ([]HelmBackendCandidate, error) {
	if prepared == nil {
		return nil, fmt.Errorf("missing prepared chart")
	}
	if err := ValidateHelmObjects(prepared.Objects, namespace); err != nil {
		return nil, err
	}
	if len(validation.IsDNS1123Subdomain(baseDomain)) != 0 || len(baseDomain) > 180 {
		return nil, fmt.Errorf("invalid base domain")
	}
	workloads, err := scanWorkloads(prepared.Objects)
	if err != nil {
		return nil, err
	}
	out := []HelmBackendCandidate{}
	covered := map[string]bool{}
	for _, o := range prepared.Objects {
		if o.GetAPIVersion() != "v1" || o.GetKind() != "Service" {
			continue
		}
		var svc corev1.Service
		if err := runtime.DefaultUnstructuredConverter.FromUnstructured(o.Object, &svc); err != nil {
			return nil, fmt.Errorf("invalid Service %q", o.GetName())
		}
		matched := matchingWorkloads(workloads, svc.Spec.Selector)
		seenServicePorts := map[string]bool{}
		for _, sp := range svc.Spec.Ports {
			protocol := string(sp.Protocol)
			if protocol == "" {
				protocol = "TCP"
			}
			portKey := fmt.Sprintf("%d/%s", sp.Port, protocol)
			if seenServicePorts[portKey] {
				return nil, fmt.Errorf("duplicate Service port/protocol in %s", svc.Name)
			}
			seenServicePorts[portKey] = true
			id := backendID(namespace, "service", svc.Name, sp.Port, protocol, sp.Name)
			c := HelmBackendCandidate{ID: id, Source: "service", Name: svc.Name, Port: sp.Port, PortName: sp.Name, TargetPort: sp.TargetPort.String(), Protocol: protocol, ServiceName: svc.Name, ServicePort: sp.Port, Selectable: true, Workloads: []string{}}
			if sp.TargetPort.Type == intstr.Int && sp.TargetPort.IntVal == 0 {
				c.TargetPort = fmt.Sprint(sp.Port)
			}
			if svc.Spec.ClusterIP == "None" || (svc.Spec.Type != "" && svc.Spec.Type != corev1.ServiceTypeClusterIP) {
				c.Selectable = false
				c.Reason = "Headless or non-ClusterIP Service"
			}
			if !normalizeTCP(sp.Protocol) || sp.Port < 1 || sp.Port > 65535 {
				c.Selectable = false
				c.Reason = "Only TCP Service ports can be HTTP backends"
			}
			if len(matched) == 0 {
				c.Selectable = false
				c.Reason = "Service selector matches no rendered workload"
			}
			var targets []string
			for _, w := range matched {
				c.Workloads = append(c.Workloads, w.key())
				p, ok := targetForWorkload(w, sp)
				if !w.persistent() || !ok {
					c.Selectable = false
					c.Reason = "Service target cannot be resolved to a Deployment/StatefulSet"
				}
				targets = append(targets, fmt.Sprintf("%s/%d", w.key(), p))
			}
			sort.Strings(c.Workloads)
			if c.Selectable {
				for _, key := range targets {
					covered[key] = true
				}
				c.Domain = backendDomain(baseDomain, c.Name, id, c.Port)
			}
			out = append(out, c)
		}
	}
	// Use the full existing pod-template label set for an auto-created Service,
	// only when it uniquely selects this workload. Never modify rendered charts.
	for _, w := range workloads {
		if !w.persistent() {
			continue
		}
		seenPorts := map[string]bool{}
		for _, container := range w.template.Spec.Containers {
			for _, cp := range container.Ports {
				protocol := string(cp.Protocol)
				if protocol == "" {
					protocol = "TCP"
				}
				key := fmt.Sprintf("%d/%s", cp.ContainerPort, protocol)
				if seenPorts[key] {
					continue
				}
				seenPorts[key] = true
				if protocol == "TCP" && covered[fmt.Sprintf("%s/%d", w.key(), cp.ContainerPort)] {
					continue
				}
				id := backendID(namespace, "container", w.key(), cp.ContainerPort, protocol, "")
				c := HelmBackendCandidate{ID: id, Source: "container", Name: w.key(), Port: cp.ContainerPort, PortName: cp.Name, TargetPort: fmt.Sprint(cp.ContainerPort), Protocol: protocol, Workloads: []string{w.key()}, ServiceName: "platform-svc-" + id, ServicePort: 80, Selectable: true, selector: map[string]string{}}
				for k, v := range w.template.Labels {
					c.selector[k] = v
				}
				if protocol != "TCP" || cp.ContainerPort < 1 || cp.ContainerPort > 65535 {
					c.Selectable = false
					c.Reason = "Only declared TCP container ports are selectable"
				}
				if len(matchingWorkloads(workloads, c.selector)) != 1 {
					c.Selectable = false
					c.Reason = "Pod labels do not uniquely identify this workload"
				}
				if c.Selectable {
					c.Domain = backendDomain(baseDomain, w.name, id, c.Port)
				}
				out = append(out, c)
			}
		}
	}
	if len(out) > 1000 {
		return nil, fmt.Errorf("too many backend candidates")
	}
	seen := map[string]bool{}
	for _, c := range out {
		if seen[c.ID] {
			return nil, fmt.Errorf("duplicate backend candidate")
		}
		seen[c.ID] = true
		if c.Selectable && len(validation.IsDNS1123Subdomain(c.Domain)) != 0 {
			return nil, fmt.Errorf("invalid generated domain")
		}
	}
	sort.Slice(out, func(i, j int) bool {
		a, b := out[i], out[j]
		if a.Source != b.Source {
			return a.Source == "service"
		}
		if a.Name != b.Name {
			return a.Name < b.Name
		}
		if a.Port != b.Port {
			return a.Port < b.Port
		}
		return a.ID < b.ID
	})
	return out, nil
}

const maxSelectedBackends = 16

func selectHelmBackends(candidates []HelmBackendCandidate, ids []string) ([]HelmBackendCandidate, error) {
	if len(ids) > maxSelectedBackends {
		return nil, fmt.Errorf("at most %d exposed backends", maxSelectedBackends)
	}
	byID := map[string]HelmBackendCandidate{}
	for _, c := range candidates {
		byID[c.ID] = c
	}
	seen := map[string]bool{}
	selected := make([]HelmBackendCandidate, 0, len(ids))
	for _, id := range ids {
		c, ok := byID[id]
		if !ok || !c.Selectable || seen[id] {
			return nil, fmt.Errorf("unknown, duplicate or disabled backend selection")
		}
		seen[id] = true
		selected = append(selected, c)
	}
	sort.Slice(selected, func(i, j int) bool { return selected[i].ID < selected[j].ID })
	return selected, nil
}

// Generated Services are trusted platform objects, not Helm manifests. Their
// selectors come only from the verified snapshot, never from request data.
func generatedBackendService(namespace string, c HelmBackendCandidate) (*unstructured.Unstructured, error) {
	if c.Source != "container" || !c.Selectable || len(c.selector) == 0 || c.Port < 1 || c.Port > 65535 || c.ServiceName != "platform-svc-"+c.ID {
		return nil, fmt.Errorf("invalid generated Service candidate")
	}
	selector := map[string]interface{}{}
	for k, v := range c.selector {
		selector[k] = v
	}
	return &unstructured.Unstructured{Object: map[string]interface{}{
		"apiVersion": "v1", "kind": "Service", "metadata": map[string]interface{}{"name": c.ServiceName, "namespace": namespace},
		"spec": map[string]interface{}{"type": "ClusterIP", "selector": selector, "ports": []interface{}{map[string]interface{}{"name": "http", "port": int64(80), "targetPort": int64(c.Port), "protocol": "TCP"}}},
	}}, nil
}
