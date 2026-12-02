package main

import (
	"context"
	"fmt"

	apierrors "k8s.io/apimachinery/pkg/api/errors"
	"k8s.io/apimachinery/pkg/api/meta"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/discovery"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/rest"
	"k8s.io/client-go/restmapper"
)

type ProvisioningKube struct {
	dynamic   dynamic.Interface
	discovery discovery.DiscoveryInterface
}

func NewProvisioningKube(config *rest.Config) (*ProvisioningKube, error) {
	if config == nil {
		return nil, fmt.Errorf("missing Kubernetes config")
	}
	d, err := dynamic.NewForConfig(config)
	if err != nil {
		return nil, err
	}
	c, err := discovery.NewDiscoveryClientForConfig(config)
	if err != nil {
		return nil, err
	}
	return &ProvisioningKube{d, c}, nil
}

// CreatePlatformObject accepts trusted, rendered platform templates only.
// Create rather than apply prevents silently adopting existing resources.
func (k *ProvisioningKube) CreatePlatformObject(ctx context.Context, obj *unstructured.Unstructured, namespace string, dryRun bool) (*unstructured.Unstructured, error) {
	if obj == nil || namespace == "" {
		return nil, fmt.Errorf("missing object or namespace")
	}
	gvk := obj.GroupVersionKind()
	allowed := map[string]string{"/v1/Namespace": "", "/v1/Service": namespace, "/v1/ResourceQuota": namespace, "/v1/ServiceAccount": namespace, "rbac.authorization.k8s.io/v1/Role": namespace, "rbac.authorization.k8s.io/v1/RoleBinding": namespace, "networking.k8s.io/v1/NetworkPolicy": namespace, "gateway.networking.k8s.io/v1/HTTPRoute": namespace, "gateway.networking.k8s.io/v1/ReferenceGrant": namespace, "gateway.envoyproxy.io/v1alpha1/BackendTrafficPolicy": namespace, "cert-manager.io/v1/Certificate": namespace, "velero.io/v1/Schedule": "velero"}
	key := gvk.Group + "/" + gvk.Version + "/" + gvk.Kind
	expected, ok := allowed[key]
	if !ok || obj.GetNamespace() != expected {
		return nil, fmt.Errorf("unexpected kind or namespace: %s", key)
	}
	if gvk.Kind == "Namespace" && obj.GetName() != namespace {
		return nil, fmt.Errorf("namespace mismatch")
	}
	groups, err := restmapper.GetAPIGroupResources(k.discovery)
	if err != nil {
		return nil, err
	}
	mapping, err := restmapper.NewDiscoveryRESTMapper(groups).RESTMapping(gvk.GroupKind(), gvk.Version)
	if err != nil {
		return nil, err
	}
	var r dynamic.ResourceInterface = k.dynamic.Resource(mapping.Resource)
	if mapping.Scope.Name() == meta.RESTScopeNameNamespace {
		if expected == "" {
			return nil, fmt.Errorf("missing namespace")
		}
		r = k.dynamic.Resource(mapping.Resource).Namespace(expected)
	} else if gvk.Kind != "Namespace" {
		return nil, fmt.Errorf("unexpected cluster scope")
	}
	opts := metav1.CreateOptions{FieldManager: "admin-api-provisioning", FieldValidation: "Strict"}
	if dryRun {
		opts.DryRun = []string{metav1.DryRunAll}
	}
	return r.Create(ctx, obj, opts)
}

func (k *ProvisioningKube) NamespaceAvailable(ctx context.Context, name string) error {
	_, err := k.dynamic.Resource(namespaceGVR()).Get(ctx, name, metav1.GetOptions{})
	if apierrors.IsNotFound(err) {
		return nil
	}
	if err != nil {
		return err
	}
	return fmt.Errorf("namespace %q already exists", name)
}

// DisableDefaultToken modifies only the default account in a namespace whose UID was recorded by provisioning.
func (k *ProvisioningKube) DisableDefaultToken(ctx context.Context, namespace string, uid types.UID) error {
	if uid == "" {
		return fmt.Errorf("missing namespace UID")
	}
	ns, err := k.dynamic.Resource(namespaceGVR()).Get(ctx, namespace, metav1.GetOptions{})
	if err != nil {
		return err
	}
	if ns.GetUID() != uid {
		return fmt.Errorf("namespace UID mismatch")
	}
	r := k.dynamic.Resource(serviceAccountGVR()).Namespace(namespace)
	sa, err := r.Get(ctx, "default", metav1.GetOptions{})
	if err != nil {
		return err
	}
	sa.Object["automountServiceAccountToken"] = false
	_, err = r.Update(ctx, sa, metav1.UpdateOptions{FieldManager: "admin-api-provisioning"})
	return err
}
func namespaceGVR() schema.GroupVersionResource {
	return schema.GroupVersionResource{Version: "v1", Resource: "namespaces"}
}
func serviceAccountGVR() schema.GroupVersionResource {
	return schema.GroupVersionResource{Version: "v1", Resource: "serviceaccounts"}
}
