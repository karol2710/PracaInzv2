package main

import (
	"context"
	"encoding/json"
	"fmt"
	"io"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/dynamic"
	"net/http"
)

func cmTarget(ctx context.Context, d dynamic.Interface, id int64, ns []cmNS, scope, kind, name, version, resource string) (dynamic.ResourceInterface, *unstructured.Unstructured, cmKind, error) {
	fail := func(e error) (dynamic.ResourceInterface, *unstructured.Unstructured, cmKind, error) {
		return nil, nil, cmKind{}, e
	}
	var res dynamic.ResourceInterface
	var k cmKind
	var obj *unstructured.Unstructured
	var e error
	switch {
	case scope == "(cluster)" && kind == "PersistentVolume" && version == "v1" && resource == "persistentvolumes":
		k = cmKind{schema.GroupVersionResource{Version: "v1", Resource: resource}, kind, []string{"get", "update", "delete"}}
		res = d.Resource(k.GVR)
		obj, e = res.Get(ctx, name, metav1.GetOptions{})
		if e != nil {
			return fail(e)
		}
		if e = cmVerifyPV(ctx, obj, ns); e != nil {
			return fail(e)
		}
	case scope == "velero" && kind == "Schedule" && version == "velero.io/v1" && resource == "schedules":
		schedules, err := cmSchedules(ctx, id, ns)
		if err != nil {
			return fail(err)
		}
		for _, v := range schedules {
			if v.Name == name {
				for _, n := range ns {
					if n.Name == v.Namespace {
						if err = cmVerify(ctx, n, false); err != nil {
							return fail(err)
						}
					}
				}
				obj, e = cmGetSchedule(ctx, d, v)
				if e != nil {
					return fail(e)
				}
				break
			}
		}
		if obj == nil {
			return fail(fmt.Errorf("Schedule not owned or unavailable"))
		}
		res = cmScheduleResource(d)
		k = cmKind{schema.GroupVersionResource{Group: "velero.io", Version: "v1", Resource: "schedules"}, kind, []string{"get", "update", "delete"}}
	default:
		var n cmNS
		for _, v := range ns {
			if v.Name == scope {
				n = v
				break
			}
		}
		if n.Name == "" {
			return fail(fmt.Errorf("Namespace not owned"))
		}
		if e = cmVerify(ctx, n, false); e != nil {
			return fail(e)
		}
		if kind == "Namespace" && version == "v1" && resource == "namespaces" && name == scope {
			k = cmKind{schema.GroupVersionResource{Version: "v1", Resource: "namespaces"}, kind, []string{"get", "update"}}
			res = d.Resource(k.GVR)
		} else {
			k, e = cmResolve(version, resource, kind)
			if e != nil {
				return fail(e)
			}
			res = d.Resource(k.GVR).Namespace(n.Name)
		}
		obj, e = res.Get(ctx, name, metav1.GetOptions{})
		if e != nil {
			return fail(e)
		}
		if kind == "Namespace" && string(obj.GetUID()) != n.UID {
			return fail(fmt.Errorf("Namespace identity changed"))
		}
		if e = cmVerify(ctx, n, false); e != nil {
			return fail(e)
		}
	}
	return res, obj, k, nil
}
func cmVerifyPV(ctx context.Context, o *unstructured.Unstructured, ns []cmNS) error {
	ref, _, _ := unstructured.NestedMap(o.Object, "spec", "claimRef")
	for _, n := range ns {
		if n.Name != cmText(ref, "namespace") {
			continue
		}
		if e := cmVerify(ctx, n, false); e != nil {
			return e
		}
		p, e := kubeClient.CoreV1().PersistentVolumeClaims(n.Name).Get(ctx, cmText(ref, "name"), metav1.GetOptions{})
		if e != nil {
			return e
		}
		if string(p.UID) == cmText(ref, "uid") && p.Spec.VolumeName == o.GetName() {
			return nil
		}
	}
	return fmt.Errorf("PV ownership cannot be verified against a live bound PVC")
}
func cmCheckExternalUpdate(kind string, old, next *unstructured.Unstructured) error {
	switch kind {
	case "PersistentVolume":
		a, _, _ := unstructured.NestedMap(old.Object, "spec", "claimRef")
		b, _, _ := unstructured.NestedMap(next.Object, "spec", "claimRef")
		for _, k := range []string{"namespace", "name", "uid"} {
			if cmText(a, k) != cmText(b, k) {
				return fmt.Errorf("Cannot transfer PV ownership in Client Management")
			}
		}
	case "Schedule":
		if old.GetNamespace() != "velero" {
			return nil
		}
		a, _, _ := unstructured.NestedStringSlice(old.Object, "spec", "template", "includedNamespaces")
		b, _, _ := unstructured.NestedStringSlice(next.Object, "spec", "template", "includedNamespaces")
		if len(a) != 1 || len(b) != 1 || a[0] != b[0] {
			return fmt.Errorf("Cannot change schedule ownership")
		}
		f, _, _ := unstructured.NestedBool(next.Object, "spec", "template", "includeClusterResources")
		if f {
			return fmt.Errorf("Client schedule cannot include cluster resources")
		}
	case "Namespace":
		if next.GetLabels()["platform-client"] != "true" {
			return fmt.Errorf("Cannot remove client ownership label")
		}
	}
	return nil
}
func cmListExternal(ctx context.Context, d dynamic.Interface, id int64, ns []cmNS, active bool, out *[]map[string]any, warnings *[]string) {
	if len(ns) == 0 {
		return
	}
	pvs, e := d.Resource(schema.GroupVersionResource{Version: "v1", Resource: "persistentvolumes"}).List(ctx, metav1.ListOptions{})
	if e != nil {
		*warnings = append(*warnings, "PV inventory: "+e.Error())
	} else {
		for _, p := range pvs.Items {
			if cmVerifyPV(ctx, &p, ns) != nil {
				continue
			}
			k := cmKind{schema.GroupVersionResource{Version: "v1", Resource: "persistentvolumes"}, "PersistentVolume", []string{"get", "update", "delete"}}
			row := cmInventoryRow(k, &p, cmResourceStatus(&p, k.Kind), active)
			row["namespace"] = "(cluster)"
			*out = append(*out, row)
		}
	}
	schedules, e := cmSchedules(ctx, id, ns)
	if e != nil {
		*warnings = append(*warnings, e.Error())
	} else {
		for _, v := range schedules {
			o, e := cmGetSchedule(ctx, d, v)
			if e != nil {
				*warnings = append(*warnings, e.Error())
				continue
			}
			if o == nil {
				continue
			}
			k := cmKind{schema.GroupVersionResource{Group: "velero.io", Version: "v1", Resource: "schedules"}, "Schedule", []string{"get", "update", "delete"}}
			*out = append(*out, cmInventoryRow(k, o, cmResourceStatus(o, k.Kind), active))
		}
	}
	names, owners, e := cmGatewayOwners(ctx, id, ns)
	if e != nil {
		*warnings = append(*warnings, e.Error())
		return
	}
	g, _, removed, e := cmReadGateway(ctx, d, names, owners)
	if e != nil {
		*warnings = append(*warnings, e.Error())
		return
	}
	for _, name := range removed {
		*out = append(*out, map[string]any{"kind": "Gateway listener", "name": name, "namespace": "envoy-gateway-system", "uid": string(g.GetUID()), "resourceVersion": g.GetResourceVersion(), "status": "Configured", "editable": active, "deletable": active, "apiVersion": "gateway.networking.k8s.io/v1", "resource": "gateways"})
	}
}
func cmManageListener(ctx context.Context, w http.ResponseWriter, r *http.Request, d dynamic.Interface, id int64, ns []cmNS, scope, name string) {
	if scope != "envoy-gateway-system" || r.URL.Query().Get("apiVersion") != "gateway.networking.k8s.io/v1" || r.URL.Query().Get("resource") != "gateways" {
		cmFail(w, 400, "Invalid listener target")
		return
	}
	if r.Method != "GET" && r.Method != "PUT" && r.Method != "DELETE" {
		methodNotAllowed(w)
		return
	}
	if r.Method != "GET" {
		select {
		case manualGate <- struct{}{}:
			defer func() { <-manualGate }()
		default:
			cmFail(w, 429, "Another operation is running")
			return
		}
	}
	if e := cmManageable(ctx, id); e != nil {
		cmFail(w, 409, "Client state changed; reload")
		return
	}
	names, owners, e := cmGatewayOwners(ctx, id, ns)
	if e != nil {
		cmFail(w, 409, e.Error())
		return
	}
	owner, ok := owners[name]
	if !ok {
		cmFail(w, 403, "Listener not owned")
		return
	}
	for _, n := range ns {
		if n.Name == owner.Namespace {
			if e = cmVerify(ctx, n, false); e != nil {
				cmFail(w, 409, e.Error())
				return
			}
		}
	}
	g, _, owned, e := cmReadGateway(ctx, d, names, owners)
	if e != nil {
		cmFail(w, 409, e.Error())
		return
	}
	found := false
	for _, v := range owned {
		if v == name {
			found = true
		}
	}
	if !found || types.UID(r.URL.Query().Get("uid")) != g.GetUID() {
		cmFail(w, 409, "Listener identity changed")
		return
	}
	list, _, _ := unstructured.NestedSlice(g.Object, "spec", "listeners")
	idx := -1
	for i, v := range list {
		if cmText(cmMap(v), "name") == name {
			idx = i
			break
		}
	}
	if idx < 0 {
		cmFail(w, 404, "Listener missing")
		return
	}
	if r.Method == "GET" {
		writeJSON(w, 200, map[string]any{"apiVersion": "gateway.networking.k8s.io/v1", "kind": "Gateway listener", "metadata": map[string]any{"name": name, "namespace": scope, "uid": string(g.GetUID()), "resourceVersion": g.GetResourceVersion()}, "spec": list[idx]})
		return
	}
	if r.Method == "DELETE" {
		if r.URL.Query().Get("resourceVersion") != g.GetResourceVersion() {
			cmFail(w, 409, "Gateway version changed; reload inventory")
			return
		}
		list = append(list[:idx], list[idx+1:]...)
	} else {
		r.Body = http.MaxBytesReader(w, r.Body, 2<<20)
		raw, err := io.ReadAll(r.Body)
		var next unstructured.Unstructured
		if err != nil || json.Unmarshal(raw, &next) != nil || next.GetName() != name || next.GetNamespace() != scope || next.GetUID() != g.GetUID() || next.GetResourceVersion() != g.GetResourceVersion() || next.GetKind() != "Gateway listener" || next.GetAPIVersion() != "gateway.networking.k8s.io/v1" {
			cmFail(w, 409, "Listener version changed; reload")
			return
		}
		spec, ok, err := unstructured.NestedMap(next.Object, "spec")
		if err != nil || !ok || cmText(spec, "name") != name {
			cmFail(w, 422, "Invalid listener spec")
			return
		}
		list[idx] = spec
	}
	if _, _, e = cmFilterListeners(list, names, owners); e != nil {
		cmFail(w, 422, e.Error())
		return
	}
	if e = unstructured.SetNestedSlice(g.Object, list, "spec", "listeners"); e != nil {
		cmFail(w, 422, e.Error())
		return
	}
	opts := metav1.UpdateOptions{DryRun: []string{metav1.DryRunAll}, FieldValidation: "Strict", FieldManager: "admin-api-management"}
	res := cmGatewayResource(d)
	if _, e = res.Update(ctx, g, opts); e == nil {
		opts.DryRun = nil
		_, e = res.Update(ctx, g, opts)
	}
	if e != nil {
		cmFail(w, 422, e.Error())
		return
	}
	writeJSON(w, 200, map[string]string{"status": "updated"})
}
