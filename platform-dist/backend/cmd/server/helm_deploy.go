package main

import (
	"context"
	"fmt"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/dynamic"
	"sort"
)

// CreatedHelmObject is a receipt for durable provisioning bookkeeping.
type CreatedHelmObject struct {
	Resource schema.GroupVersionResource
	Name     string
	UID      types.UID
}

// DeployPreparedHelm uses a separately restricted namespace deployment identity.
// This creates rendered resources, NOT a native Helm release. On partial failure
// the caller must persist receipts and reconcile; no existing object is adopted.
func DeployPreparedHelm(ctx context.Context, client dynamic.Interface, prepared *PreparedHelm, namespace string, namespaceUID types.UID, verify func(context.Context, string, types.UID) error) ([]CreatedHelmObject, error) {
	if client == nil || prepared == nil || namespaceUID == "" || verify == nil {
		return nil, fmt.Errorf("missing deployment inputs")
	}
	objects := make([]*unstructured.Unstructured, 0, len(prepared.Objects))
	for _, o := range prepared.Objects {
		if o == nil {
			return nil, fmt.Errorf("nil manifest")
		}
		objects = append(objects, o.DeepCopy())
	}
	if err := ValidateHelmObjects(objects, namespace); err != nil {
		return nil, err
	}
	resources := map[string]schema.GroupVersionResource{
		"v1/ConfigMap": {Version: "v1", Resource: "configmaps"}, "v1/Secret": {Version: "v1", Resource: "secrets"}, "v1/Service": {Version: "v1", Resource: "services"}, "v1/PersistentVolumeClaim": {Version: "v1", Resource: "persistentvolumeclaims"},
		"apps/v1/Deployment": {Group: "apps", Version: "v1", Resource: "deployments"}, "apps/v1/StatefulSet": {Group: "apps", Version: "v1", Resource: "statefulsets"}, "batch/v1/Job": {Group: "batch", Version: "v1", Resource: "jobs"}, "batch/v1/CronJob": {Group: "batch", Version: "v1", Resource: "cronjobs"}}
	rank := func(o *unstructured.Unstructured) int {
		switch o.GetKind() {
		case "ConfigMap", "Secret", "PersistentVolumeClaim":
			return 0
		case "Service":
			return 1
		default:
			return 2
		}
	}
	sort.SliceStable(objects, func(i, j int) bool { return rank(objects[i]) < rank(objects[j]) })
	checkNS := func() error { return verify(ctx, namespace, namespaceUID) }
	if err := checkNS(); err != nil {
		return nil, err
	}
	for _, o := range objects {
		g, ok := resources[o.GetAPIVersion()+"/"+o.GetKind()]
		if !ok {
			return nil, fmt.Errorf("unsupported deployment kind")
		}
		result, e := client.Resource(g).Namespace(namespace).Create(ctx, o, metav1.CreateOptions{DryRun: []string{metav1.DryRunAll}, FieldValidation: "Strict", FieldManager: "admin-api-helm"})
		if e != nil {
			return nil, fmt.Errorf("dry-run rejected %s/%s", o.GetKind(), o.GetName())
		}
		if result == nil {
			return nil, fmt.Errorf("empty dry-run response")
		}
	}
	receipts := []CreatedHelmObject{}
	for _, o := range objects {
		if err := checkNS(); err != nil {
			return receipts, err
		}
		g := resources[o.GetAPIVersion()+"/"+o.GetKind()]
		created, e := client.Resource(g).Namespace(namespace).Create(ctx, o, metav1.CreateOptions{FieldValidation: "Strict", FieldManager: "admin-api-helm"})
		if e != nil {
			return receipts, fmt.Errorf("creation failed for %s/%s", o.GetKind(), o.GetName())
		}
		receipts = append(receipts, CreatedHelmObject{g, created.GetName(), created.GetUID()})
	}
	return receipts, nil
}
