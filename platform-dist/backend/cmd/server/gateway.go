package main

import (
	"context"
	"fmt"
	"strings"
	"time"

	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/util/retry"
)

var platformGatewayGVR = schema.GroupVersionResource{Group: "gateway.networking.k8s.io", Version: "v1", Resource: "gateways"}
var platformRouteGVR = schema.GroupVersionResource{Group: "gateway.networking.k8s.io", Version: "v1", Resource: "httproutes"}
var platformRateGVR = schema.GroupVersionResource{Group: "gateway.envoyproxy.io", Version: "v1alpha1", Resource: "backendtrafficpolicies"}

// PublishGateway always issues a local certificate, even for an empty client.
// Only administrator-selected backends receive public-facing (LAN) routes.
func (p *ClientProvisioner) PublishGateway(ctx context.Context, plan ProvisionPlan, uid types.UID) error {
	if err := validateProvisionPlan(plan); err != nil {
		return err
	}
	params := plan.Params
	ctx, cancel := context.WithTimeout(ctx, 10*time.Minute)
	defer cancel()
	create := func(name string, v ClientTemplateParams) error {
		if err := p.verifyNamespace(ctx, params.Namespace, uid); err != nil {
			return err
		}
		objs, err := RenderClientTemplate(name, v)
		if err != nil {
			return err
		}
		for _, o := range objs {
			if _, err = p.Kube.CreatePlatformObject(ctx, o, params.Namespace, true); err != nil {
				return err
			}
			created, e := p.Kube.CreatePlatformObject(ctx, o, params.Namespace, false)
			if e != nil {
				return e
			}
			if e = p.receipt(ctx, plan.JobID, created); e != nil {
				return e
			}
		}
		return nil
	}
	if err := create("client-certificate-local.yaml", params); err != nil {
		return err
	}
	certs := p.Kube.dynamic.Resource(schema.GroupVersionResource{Group: "cert-manager.io", Version: "v1", Resource: "certificates"}).Namespace(params.Namespace)
	if err := waitGatewayCondition(ctx, func() (bool, error) {
		o, e := certs.Get(ctx, "platform-client-certificate", metav1.GetOptions{})
		if e != nil {
			return false, e
		}
		return conditionTrue(o.Object, "Ready"), nil
	}); err != nil {
		return fmt.Errorf("local certificate readiness: %w", err)
	}
	if len(plan.Backends) == 0 {
		return nil
	}
	if err := create("client-referencegrant.yaml", params); err != nil {
		return err
	}
	// Register route and its rate policy before adding listeners to the shared Gateway.
	// A route referring to a not-yet-existing listener cannot attach to it.
	for _, c := range plan.Backends {
		v := backendRouteParams(params, c)
		if err := create("client-ratelimit.yaml", v); err != nil {
			return err
		}
		if err := create("client-httproute.yaml", v); err != nil {
			return err
		}
	}
	if err := p.verifyNamespace(ctx, params.Namespace, uid); err != nil {
		return err
	}
	if err := p.updateClientGatewayListeners(ctx, plan); err != nil {
		return err
	}
	routes := p.Kube.dynamic.Resource(platformRouteGVR).Namespace(params.Namespace)
	policies := p.Kube.dynamic.Resource(platformRateGVR).Namespace(params.Namespace)
	gateways := p.Kube.dynamic.Resource(platformGatewayGVR).Namespace("envoy-gateway-system")
	return waitGatewayCondition(ctx, func() (bool, error) {
		if err := p.verifyNamespace(ctx, params.Namespace, uid); err != nil {
			return false, err
		}
		g, e := gateways.Get(ctx, "platform-gateway", metav1.GetOptions{})
		if e != nil {
			return false, e
		}
		for _, c := range plan.Backends {
			v := backendRouteParams(params, c)
			if !gatewayListenerReady(g, v.ListenerName) {
				return false, nil
			}
			r, e := routes.Get(ctx, v.RouteName, metav1.GetOptions{})
			if e != nil {
				return false, e
			}
			if !routeReady(r, v.ListenerName) {
				return false, nil
			}
			policy, e := policies.Get(ctx, v.RouteName+"-ratelimit", metav1.GetOptions{})
			if e != nil {
				return false, e
			}
			if !ratePolicyReady(policy, v.ListenerName) {
				return false, nil
			}
		}
		return true, nil
	})
}

// Produce the new listener list without changing the existing object or listeners.
// Preserve all existing listeners, including the admin HTTP/HTTPS listeners.
func plannedGatewayListeners(g *unstructured.Unstructured, plan ProvisionPlan) ([]interface{}, error) {
	class, _, _ := unstructured.NestedString(g.Object, "spec", "gatewayClassName")
	if class != "platform-envoy" || g.GetDeletionTimestamp() != nil {
		return nil, fmt.Errorf("unexpected gateway identity")
	}
	listeners, ok, e := unstructured.NestedSlice(g.Object, "spec", "listeners")
	if e != nil || !ok {
		return nil, fmt.Errorf("missing gateway listeners")
	}
	if len(listeners)+len(plan.Backends) > 64 {
		return nil, fmt.Errorf("gateway listener limit reached")
	}
	for _, c := range plan.Backends {
		v := backendRouteParams(plan.Params, c)
		if err := v.validatePublication(); err != nil {
			return nil, err
		}
		for _, raw := range listeners {
			m, ok := raw.(map[string]interface{})
			if !ok {
				return nil, fmt.Errorf("invalid listener")
			}
			name, _, _ := unstructured.NestedString(m, "name")
			host, _, _ := unstructured.NestedString(m, "hostname")
			if name == v.ListenerName || (host != "" && (host == v.Domain || (strings.HasPrefix(host, "*.") && strings.HasSuffix(v.Domain, host[1:])))) {
				return nil, fmt.Errorf("listener name or hostname conflict")
			}
		}
		listeners = append(listeners, map[string]interface{}{"name": v.ListenerName, "hostname": v.Domain, "protocol": "HTTPS", "port": int64(443), "tls": map[string]interface{}{"mode": "Terminate", "certificateRefs": []interface{}{map[string]interface{}{"group": "", "kind": "Secret", "name": v.TLSSecret, "namespace": v.Namespace}}}, "allowedRoutes": map[string]interface{}{"namespaces": map[string]interface{}{"from": "Selector", "selector": map[string]interface{}{"matchLabels": map[string]interface{}{"kubernetes.io/metadata.name": v.Namespace}}}}})
	}
	return listeners, nil
}

// Read-only preflight before any client DB/Kubernetes writes. Repeat during update
// to handle concurrent modifications of the shared Gateway.
func (p *ClientProvisioner) preflightGateway(ctx context.Context, plan ProvisionPlan) error {
	g, e := p.Kube.dynamic.Resource(platformGatewayGVR).Namespace("envoy-gateway-system").Get(ctx, "platform-gateway", metav1.GetOptions{})
	if e != nil {
		return e
	}
	_, e = plannedGatewayListeners(g, plan)
	return e
}
func (p *ClientProvisioner) updateClientGatewayListeners(ctx context.Context, plan ProvisionPlan) error {
	r := p.Kube.dynamic.Resource(platformGatewayGVR).Namespace("envoy-gateway-system")
	return retry.RetryOnConflict(retry.DefaultRetry, func() error {
		g, e := r.Get(ctx, "platform-gateway", metav1.GetOptions{})
		if e != nil {
			return e
		}
		listeners, e := plannedGatewayListeners(g, plan)
		if e != nil {
			return e
		}
		if e = unstructured.SetNestedSlice(g.Object, listeners, "spec", "listeners"); e != nil {
			return e
		}
		opts := metav1.UpdateOptions{FieldManager: "admin-api-gateway", FieldValidation: "Strict", DryRun: []string{metav1.DryRunAll}}
		if _, e = r.Update(ctx, g, opts); e != nil {
			return e
		}
		opts.DryRun = nil
		_, e = r.Update(ctx, g, opts)
		return e
	})
}
func gatewayListenerReady(g *unstructured.Unstructured, listener string) bool {
	list, _, _ := unstructured.NestedSlice(g.Object, "status", "listeners")
	for _, raw := range list {
		m, ok := raw.(map[string]interface{})
		if !ok {
			continue
		}
		name, _, _ := unstructured.NestedString(m, "name")
		if name == listener && conditionListTrue(m, "Accepted", g.GetGeneration()) && conditionListTrue(m, "ResolvedRefs", g.GetGeneration()) && conditionListTrue(m, "Programmed", g.GetGeneration()) {
			return true
		}
	}
	return false
}
func routeReady(o *unstructured.Unstructured, listener string) bool {
	list, _, _ := unstructured.NestedSlice(o.Object, "status", "parents")
	for _, raw := range list {
		m, ok := raw.(map[string]interface{})
		if !ok {
			continue
		}
		controller, _, _ := unstructured.NestedString(m, "controllerName")
		name, _, _ := unstructured.NestedString(m, "parentRef", "name")
		ns, _, _ := unstructured.NestedString(m, "parentRef", "namespace")
		section, _, _ := unstructured.NestedString(m, "parentRef", "sectionName")
		if controller == "gateway.envoyproxy.io/gatewayclass-controller" && name == "platform-gateway" && ns == "envoy-gateway-system" && section == listener && conditionListTrue(m, "Accepted", o.GetGeneration()) && conditionListTrue(m, "ResolvedRefs", o.GetGeneration()) {
			return true
		}
	}
	return false
}
func ratePolicyReady(o *unstructured.Unstructured, listener string) bool {
	list, _, _ := unstructured.NestedSlice(o.Object, "status", "ancestors")
	for _, raw := range list {
		m, ok := raw.(map[string]interface{})
		if !ok {
			continue
		}
		controller, _, _ := unstructured.NestedString(m, "controllerName")
		name, _, _ := unstructured.NestedString(m, "ancestorRef", "name")
		ns, _, _ := unstructured.NestedString(m, "ancestorRef", "namespace")
		section, _, _ := unstructured.NestedString(m, "ancestorRef", "sectionName")
		if controller == "gateway.envoyproxy.io/gatewayclass-controller" && name == "platform-gateway" && ns == "envoy-gateway-system" && (section == "" || section == listener) && conditionListTrue(m, "Accepted", o.GetGeneration()) {
			return true
		}
	}
	return false
}
func conditionTrue(o map[string]interface{}, name string) bool {
	s, _, _ := unstructured.NestedSlice(o, "status", "conditions")
	return conditionsMatch(s, name, 0)
}
func conditionListTrue(o map[string]interface{}, name string, generation int64) bool {
	s, _, _ := unstructured.NestedSlice(o, "conditions")
	return conditionsMatch(s, name, generation)
}
func conditionsMatch(s []interface{}, name string, generation int64) bool {
	for _, v := range s {
		m, ok := v.(map[string]interface{})
		if !ok {
			continue
		}
		t, _, _ := unstructured.NestedString(m, "type")
		status, _, _ := unstructured.NestedString(m, "status")
		gen, _, _ := unstructured.NestedInt64(m, "observedGeneration")
		if t == name && status == "True" && (generation == 0 || gen == generation) {
			return true
		}
	}
	return false
}
func waitGatewayCondition(ctx context.Context, check func() (bool, error)) error {
	for {
		ok, e := check()
		if ok && e == nil {
			return nil
		}
		if e != nil && !apierrors.IsNotFound(e) {
			return e
		}
		select {
		case <-ctx.Done():
			return ctx.Err()
		case <-time.After(3 * time.Second):
		}
	}
}
