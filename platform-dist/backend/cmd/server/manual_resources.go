package main

import (
	"context"
	"database/sql"
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"os"
	"time"

	corev1 "k8s.io/api/core/v1"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/util/validation"
	"k8s.io/client-go/discovery"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/rest"
)

type manualNamespace struct {
	Name       string `json:"name"`
	UID        string `json:"uid"`
	ClientName string `json:"clientName"`
}

var manualConfig *rest.Config
var manualGate = make(chan struct{}, 1)

func manualNamespaceOK(n *corev1.Namespace, uid string) bool {
	return n != nil && uid != "" && string(n.UID) == uid && n.DeletionTimestamp == nil && n.Status.Phase == corev1.NamespaceActive && n.Labels["platform-client"] == "true"
}
func manualNamespacesHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		methodNotAllowed(w)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 30*time.Second)
	defer cancel()
	rows, e := clientsDB.QueryContext(ctx, `SELECT n.namespace_name,n.kubernetes_uid,c.client_name FROM client_namespaces n JOIN clients c ON c.id=n.client_id WHERE c.provisioning_status='active' AND n.kubernetes_uid IS NOT NULL AND n.kubernetes_uid<>'' ORDER BY n.namespace_name`)
	if e != nil {
		http.Error(w, "Namespace database unavailable", 503)
		return
	}
	defer rows.Close()
	list := []manualNamespace{}
	for rows.Next() {
		var n manualNamespace
		if e = rows.Scan(&n.Name, &n.UID, &n.ClientName); e != nil {
			http.Error(w, "Namespace database unavailable", 503)
			return
		}
		list = append(list, n)
	}
	if rows.Err() != nil {
		http.Error(w, "Namespace database unavailable", 503)
		return
	}
	rows.Close()
	live, e := kubeClient.CoreV1().Namespaces().List(ctx, metav1.ListOptions{LabelSelector: "platform-client=true"})
	if e != nil {
		http.Error(w, "Kubernetes unavailable", 503)
		return
	}
	byName := map[string]*corev1.Namespace{}
	for i := range live.Items {
		n := &live.Items[i]
		byName[n.Name] = n
	}
	result := []manualNamespace{}
	for _, n := range list {
		if manualNamespaceOK(byName[n.Name], n.UID) {
			result = append(result, n)
		}
	}
	writeJSON(w, 200, map[string]interface{}{"namespaces": result})
}
func verifyManualNamespace(ctx context.Context, ns, uid string) error {
	var stored string
	e := clientsDB.QueryRowContext(ctx, `SELECT n.kubernetes_uid FROM client_namespaces n JOIN clients c ON c.id=n.client_id WHERE n.namespace_name=$1 AND c.provisioning_status='active' AND n.kubernetes_uid IS NOT NULL`, ns).Scan(&stored)
	if e == sql.ErrNoRows || (e == nil && stored != uid) {
		return fmt.Errorf("namespace is not an active client or UID changed")
	}
	if e != nil {
		return fmt.Errorf("namespace database unavailable")
	}
	n, e := kubeClient.CoreV1().Namespaces().Get(ctx, ns, metav1.GetOptions{})
	if e != nil || !manualNamespaceOK(n, uid) {
		return fmt.Errorf("client namespace unavailable or identity changed")
	}
	return nil
}

// The API's ServiceAccount has a separate RoleBinding in each authorized
// client namespace. Helm continues to use its original short-lived token.
func buildManualResource(in manualResourceInput) (*unstructured.Unstructured, schema.GroupVersionResource, error) {
	var g schema.GroupVersionResource
	def, ok := manualKinds[in.Kind]
	if !ok {
		return nil, g, fmt.Errorf("unsupported resource kind")
	}
	if len(validation.IsDNS1123Subdomain(in.Name)) != 0 || (!def.Global && len(validation.IsDNS1123Label(in.Namespace)) != 0) {
		return nil, g, fmt.Errorf("invalid resource or namespace name")
	}
	raw, err := buildManualManifest(in)
	if err != nil {
		return nil, g, err
	}
	g = schema.GroupVersionResource{Group: def.Group, Version: def.Version, Resource: def.Resource}
	obj := &unstructured.Unstructured{}
	if err = obj.UnmarshalJSON(raw); err != nil {
		return nil, g, err
	}
	return obj, g, nil
}

type manualPrepared struct {
	in     manualResourceInput
	object *unstructured.Unstructured
	gvr    schema.GroupVersionResource
	client dynamic.Interface
}
type manualResult struct {
	Kind      string `json:"kind"`
	Name      string `json:"name"`
	Namespace string `json:"namespace"`
	UID       string `json:"uid"`
}

func (p manualPrepared) resource() dynamic.ResourceInterface {
	r := p.client.Resource(p.gvr)
	if manualKinds[p.in.Kind].Global {
		return r
	}
	return r.Namespace(p.in.Namespace)
}

func verifyManualScope(ctx context.Context, in manualResourceInput) error {
	if manualKinds[in.Kind].Global {
		if os.Getenv("MANUAL_CLUSTER_RESOURCES_ENABLED") != "true" {
			return fmt.Errorf("cluster-scoped manual resource creation disabled")
		}
		return nil
	}
	return verifyManualNamespace(ctx, in.Namespace, in.NamespaceUID)
}

func manualCheckDiscovery(d discovery.DiscoveryInterface, def manualKindInfo, kind string) error {
	list, err := d.ServerResourcesForGroupVersion(def.apiVersion())
	if err != nil || list == nil {
		return fmt.Errorf("API %s unavailable for %s; check API/CRD installation", def.apiVersion(), kind)
	}
	for _, r := range list.APIResources {
		if r.Name == def.Resource && r.Kind == kind && r.Namespaced == !def.Global {
			for _, verb := range r.Verbs {
				if verb == "create" {
					return nil
				}
			}
		}
	}
	return fmt.Errorf("API resource %s not served with create support", kind)
}

func manualKubeError(kind, phase, name string, err error) string {
	// Admission errors may echo submitted Secret values. Do not echo them to
	// logs/responses. The user can inspect cluster diagnostics as administrator.
	if kind == "Secret" {
		return fmt.Sprintf("%s Secret/%s rejected (Kubernetes reason: %s); inspect cluster diagnostics", phase, name, apierrors.ReasonForError(err))
	}
	return fmt.Sprintf("%s %s/%s: %v", phase, kind, name, err)
}

func manualApplyHandler(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}
	if manualConfig == nil || os.Getenv("MANUAL_RESOURCE_DEPLOYMENT_ENABLED") != "true" {
		http.Error(w, "Manual resource deployment disabled", 409)
		return
	}
	select {
	case manualGate <- struct{}{}:
		defer func() { <-manualGate }()
	default:
		http.Error(w, "Another manual deployment is running", 429)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 3*time.Minute)
	defer cancel()
	r.Body = http.MaxBytesReader(w, r.Body, 2<<20)
	dec := json.NewDecoder(r.Body)
	dec.DisallowUnknownFields()
	var req manualRequest
	if e := dec.Decode(&req); e != nil {
		http.Error(w, "Invalid resource JSON envelope", 400)
		return
	}
	if dec.Decode(new(interface{})) != io.EOF || len(req.Resources) < 1 || len(req.Resources) > 20 {
		http.Error(w, "Expected 1-20 resources", 400)
		return
	}
	fail := func(status int, msg string, created []manualResult, unknown bool) {
		writeJSON(w, status, map[string]interface{}{"error": msg, "created": created, "outcomeUnknown": unknown})
	}
	prepared := []manualPrepared{}
	seen := map[string]bool{}
	identities := map[string]string{}
	for _, in := range req.Resources {
		key := in.Namespace + "/" + in.Kind + "/" + in.Name
		if seen[key] {
			fail(400, "Duplicate resource: "+key, nil, false)
			return
		}
		seen[key] = true
		if old, ok := identities[in.Namespace]; ok && old != in.NamespaceUID {
			fail(400, "Conflicting namespace UID", nil, false)
			return
		}
		identities[in.Namespace] = in.NamespaceUID
		obj, g, e := buildManualResource(in)
		if e != nil {
			fail(422, key+": "+e.Error(), nil, false)
			return
		}
		if e = verifyManualScope(ctx, in); e != nil {
			fail(409, key+": "+e.Error(), nil, false)
			return
		}
		prepared = append(prepared, manualPrepared{in: in, object: obj, gvr: g})
	}
	client, e := dynamic.NewForConfig(manualConfig)
	if e != nil {
		fail(503, "Cannot initialize manual deployment client", nil, false)
		return
	}
	disc, e := discovery.NewDiscoveryClientForConfig(manualConfig)
	if e != nil {
		fail(503, "Cannot initialize Kubernetes discovery", nil, false)
		return
	}
	checked := map[string]bool{}
	for i := range prepared {
		p := &prepared[i]
		p.client = client
		if !checked[p.in.Kind] {
			if e := manualCheckDiscovery(disc, manualKinds[p.in.Kind], p.in.Kind); e != nil {
				fail(422, e.Error(), nil, false)
				return
			}
			checked[p.in.Kind] = true
		}
	}
	// All workload dry-runs must succeed before creating any workload.
	for _, p := range prepared {
		if e := verifyManualScope(ctx, p.in); e != nil {
			fail(409, e.Error(), nil, false)
			return
		}
		_, e := p.resource().Create(ctx, p.object, metav1.CreateOptions{DryRun: []string{metav1.DryRunAll}, FieldValidation: "Strict", FieldManager: "admin-api-manual"})
		if e != nil {
			fail(422, manualKubeError(p.in.Kind, "Dry-run", p.in.Name, e), nil, false)
			return
		}
	}
	created := []manualResult{}
	for _, p := range prepared {
		if e := verifyManualScope(ctx, p.in); e != nil {
			fail(409, e.Error(), created, false)
			return
		}
		o, e := p.resource().Create(ctx, p.object, metav1.CreateOptions{FieldValidation: "Strict", FieldManager: "admin-api-manual"})
		if e != nil {
			fail(409, manualKubeError(p.in.Kind, "Create", p.in.Name, e), created, !apierrors.IsAlreadyExists(e) && !apierrors.IsInvalid(e) && !apierrors.IsForbidden(e))
			return
		}
		created = append(created, manualResult{p.in.Kind, o.GetName(), o.GetNamespace(), string(o.GetUID())})
	}
	writeJSON(w, 201, map[string]interface{}{"created": created, "status": "created"})
}
