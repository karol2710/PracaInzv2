package main

import (
	"context"
	"crypto/rand"
	"crypto/sha256"
	"database/sql"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"reflect"

	corev1 "k8s.io/api/core/v1"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/util/retry"
)

type publicationInput struct {
	Namespace string `json:"namespace"`
	Service   string `json:"service"`
	UID       string `json:"uid"`
	Domain    string `json:"domain"`
	Issuer    string `json:"issuer"`
	Port      int64  `json:"port"`
	Rate      int64  `json:"rateLimitRps"`
}
type publicationIntent struct {
	ID, Job          int64
	Key              string
	Reserved, Legacy bool
}
type publicationResource struct {
	Object *unstructured.Unstructured
	GVR    schema.GroupVersionResource
}
type publicationPlan struct {
	Resources      []publicationResource
	Listener       map[string]any
	Secret, Issuer string
}
type publicationQuery interface {
	QueryRowContext(context.Context, string, ...any) *sql.Row
}

func publishObject(api, kind, ns, name string, spec map[string]any) *unstructured.Unstructured {
	return &unstructured.Unstructured{Object: map[string]any{"apiVersion": api, "kind": kind, "metadata": map[string]any{"namespace": ns, "name": name}, "spec": spec}}
}
func publishPlan(in publicationInput) publicationPlan {
	suffix := fmt.Sprintf("%x", sha256.Sum256([]byte(in.Domain)))[:24]
	route, listener, secret := "platform-route-"+suffix, "client-"+suffix, "platform-tls-"+suffix
	issuer := map[string]string{"local": "local-ca-issuer", "staging": "letsencrypt-staging", "production": "letsencrypt-prod"}[in.Issuer]
	cert := publishObject("cert-manager.io/v1", "Certificate", in.Namespace, "platform-cert-"+suffix, map[string]any{"secretName": secret, "dnsNames": []any{in.Domain}, "issuerRef": map[string]any{"group": "cert-manager.io", "kind": "ClusterIssuer", "name": issuer}})
	grant := publishObject("gateway.networking.k8s.io/v1beta1", "ReferenceGrant", in.Namespace, "platform-grant-"+suffix, map[string]any{"from": []any{map[string]any{"group": "gateway.networking.k8s.io", "kind": "Gateway", "namespace": "envoy-gateway-system"}}, "to": []any{map[string]any{"group": "", "kind": "Secret", "name": secret}}})
	rt := publishObject("gateway.networking.k8s.io/v1", "HTTPRoute", in.Namespace, route, map[string]any{"hostnames": []any{in.Domain}, "parentRefs": []any{map[string]any{"group": "gateway.networking.k8s.io", "kind": "Gateway", "namespace": "envoy-gateway-system", "name": "platform-gateway", "sectionName": listener}}, "rules": []any{map[string]any{"matches": []any{map[string]any{"path": map[string]any{"type": "PathPrefix", "value": "/"}}}, "backendRefs": []any{map[string]any{"name": in.Service, "port": in.Port}}}}})
	rate := publishObject("gateway.envoyproxy.io/v1alpha1", "BackendTrafficPolicy", in.Namespace, route+"-ratelimit", map[string]any{"targetRefs": []any{map[string]any{"group": "gateway.networking.k8s.io", "kind": "HTTPRoute", "name": route}}, "rateLimit": map[string]any{"local": map[string]any{"rules": []any{map[string]any{"limit": map[string]any{"requests": in.Rate, "unit": "Second"}}}}}})
	return publicationPlan{Resources: []publicationResource{{cert, schema.GroupVersionResource{Group: "cert-manager.io", Version: "v1", Resource: "certificates"}}, {grant, schema.GroupVersionResource{Group: "gateway.networking.k8s.io", Version: "v1beta1", Resource: "referencegrants"}}, {rate, platformRateGVR}, {rt, platformRouteGVR}}, Secret: secret, Issuer: issuer, Listener: map[string]any{"name": listener, "hostname": in.Domain, "port": int64(443), "protocol": "HTTPS", "tls": map[string]any{"mode": "Terminate", "certificateRefs": []any{map[string]any{"group": "", "kind": "Secret", "name": secret, "namespace": in.Namespace}}}, "allowedRoutes": map[string]any{"namespaces": map[string]any{"from": "Selector", "selector": map[string]any{"matchLabels": map[string]any{"kubernetes.io/metadata.name": in.Namespace}}}}}}
}
func publishVerifyService(ctx context.Context, n cmNS, in publicationInput) error {
	if err := verifyManualNamespace(ctx, n.Name, n.UID); err != nil {
		return err
	}
	svc, e := kubeClient.CoreV1().Services(n.Name).Get(ctx, in.Service, metav1.GetOptions{})
	if e != nil {
		return fmt.Errorf("Service lookup: %w", e)
	}
	if string(svc.UID) != in.UID || svc.DeletionTimestamp != nil || svc.Spec.Type != corev1.ServiceTypeClusterIP || svc.Spec.ClusterIP == "None" || svc.Spec.ClusterIP == "" || len(svc.Spec.Selector) == 0 {
		return fmt.Errorf("select a verified ClusterIP Service with selector")
	}
	for _, p := range svc.Spec.Ports {
		if int64(p.Port) == in.Port && p.Protocol == corev1.ProtocolTCP {
			return nil
		}
	}
	return fmt.Errorf("TCP Service port not found")
}
func publishReceipt(ctx context.Context, q publicationQuery, job int64, o *unstructured.Unstructured) (string, error) {
	var uid string
	e := q.QueryRowContext(ctx, `SELECT object_uid FROM client_provisioning_objects WHERE job_id=$1 AND api_version=$2 AND kind=$3 AND namespace_name=$4 AND object_name=$5`, job, o.GetAPIVersion(), o.GetKind(), o.GetNamespace(), o.GetName()).Scan(&uid)
	if e == sql.ErrNoRows {
		return "", nil
	}
	return uid, e
}
func publishRecordReceipt(ctx context.Context, job int64, o *unstructured.Unstructured) error {
	if o.GetUID() == "" {
		return fmt.Errorf("missing resource UID")
	}
	_, e := clientsDB.ExecContext(ctx, `INSERT INTO client_provisioning_objects(job_id,api_version,kind,namespace_name,object_name,object_uid) VALUES($1,$2,$3,$4,$5,$6) ON CONFLICT (job_id,api_version,kind,namespace_name,object_name) DO NOTHING`, job, o.GetAPIVersion(), o.GetKind(), o.GetNamespace(), o.GetName(), string(o.GetUID()))
	if e != nil {
		return e
	}
	uid, e := publishReceipt(ctx, clientsDB, job, o)
	if e != nil {
		return e
	}
	if uid != string(o.GetUID()) {
		return fmt.Errorf("recorded resource UID changed: %s", o.GetName())
	}
	return nil
}

// Compare to the admission-defaulted desired spec, not to an incomplete raw
// JSON template. The dry-run update is NEVER committed. A changed live spec is
// refused rather than reconciled by overwriting the administrator's changes.
func publishCheckResource(ctx context.Context, q publicationQuery, d dynamic.Interface, r publicationResource, intent publicationIntent) (*unstructured.Unstructured, string, error) {
	want := r.Object
	res := d.Resource(r.GVR).Namespace(want.GetNamespace())
	receipt, e := publishReceipt(ctx, q, intent.Job, want)
	if e != nil {
		return nil, "", e
	}
	live, e := res.Get(ctx, want.GetName(), metav1.GetOptions{})
	if apierrors.IsNotFound(e) {
		if receipt != "" {
			return nil, receipt, fmt.Errorf("recorded %s %s was removed; refusing to recreate", want.GetKind(), want.GetName())
		}
		return nil, "", nil
	}
	if e != nil {
		return nil, receipt, fmt.Errorf("%s lookup: %w", want.GetKind(), e)
	}
	if live.GetDeletionTimestamp() != nil || !publishOwnsObject(intent.Reserved, intent.Key, live.GetAnnotations()[publicationAnnotation], receipt, string(live.GetUID())) {
		return nil, receipt, fmt.Errorf("unowned or replaced %s %s", want.GetKind(), want.GetName())
	}
	dry := live.DeepCopy()
	spec, _, e := unstructured.NestedMap(want.Object, "spec")
	if e != nil {
		return nil, receipt, e
	}
	if e = unstructured.SetNestedMap(dry.Object, spec, "spec"); e != nil {
		return nil, receipt, e
	}
	expected, e := res.Update(ctx, dry, metav1.UpdateOptions{DryRun: []string{metav1.DryRunAll}, FieldValidation: "Strict", FieldManager: "admin-api-publication"})
	if e != nil {
		return nil, receipt, fmt.Errorf("%s validation: %w", want.GetKind(), e)
	}
	actualSpec, _, e := unstructured.NestedMap(live.Object, "spec")
	if e != nil {
		return nil, receipt, e
	}
	expectedSpec, _, e := unstructured.NestedMap(expected.Object, "spec")
	if e != nil {
		return nil, receipt, e
	}
	if !reflect.DeepEqual(actualSpec, expectedSpec) {
		return nil, receipt, fmt.Errorf("existing %s %s specification differs; no overwrite", want.GetKind(), want.GetName())
	}
	return live, receipt, nil
}
func publishCheckSecret(ctx context.Context, ns string, plan publicationPlan, cert *unstructured.Unstructured) error {
	s, e := kubeClient.CoreV1().Secrets(ns).Get(ctx, plan.Secret, metav1.GetOptions{})
	if apierrors.IsNotFound(e) {
		return nil
	}
	if e != nil {
		return fmt.Errorf("TLS Secret lookup failed: %w", e)
	}
	if cert == nil || s.DeletionTimestamp != nil || s.Type != corev1.SecretTypeTLS || s.Annotations["cert-manager.io/certificate-name"] != cert.GetName() || s.Annotations["cert-manager.io/issuer-name"] != plan.Issuer || s.Annotations["cert-manager.io/issuer-kind"] != "ClusterIssuer" || s.Annotations["cert-manager.io/issuer-group"] != "cert-manager.io" {
		return fmt.Errorf("TLS Secret exists without matching certificate ownership")
	}
	for _, o := range s.OwnerReferences {
		if o.Kind == "Certificate" && (o.Name != cert.GetName() || o.UID != cert.GetUID()) {
			return fmt.Errorf("TLS Secret Certificate UID mismatch")
		}
	}
	return nil
}
func publishGateway(ctx context.Context, d dynamic.Interface, plan publicationPlan, allowExisting, dry bool) error {
	return retry.RetryOnConflict(retry.DefaultRetry, func() error {
		r := cmGatewayResource(d)
		g, e := r.Get(ctx, "platform-gateway", metav1.GetOptions{})
		if e != nil {
			return e
		}
		class, _, _ := unstructured.NestedString(g.Object, "spec", "gatewayClassName")
		if class != "platform-envoy" || g.GetDeletionTimestamp() != nil {
			return fmt.Errorf("unexpected Gateway")
		}
		list, ok, e := unstructured.NestedSlice(g.Object, "spec", "listeners")
		if e != nil || !ok {
			return fmt.Errorf("Gateway listeners unavailable")
		}
		next, changed, e := publishListenerPlan(list, plan.Listener, allowExisting)
		if e != nil || !changed {
			return e
		}
		if e = unstructured.SetNestedSlice(g.Object, next, "spec", "listeners"); e != nil {
			return e
		}
		opts := metav1.UpdateOptions{FieldManager: "admin-api-publication", FieldValidation: "Strict"}
		if dry {
			opts.DryRun = []string{metav1.DryRunAll}
		}
		_, e = r.Update(ctx, g, opts)
		return e
	})
}
func publishKey() (string, error) {
	var b [16]byte
	_, e := rand.Read(b[:])
	return hex.EncodeToString(b[:]), e
}
func publishLockClient(ctx context.Context, tx *sql.Tx, id int64) error {
	var state string
	if e := tx.QueryRowContext(ctx, `SELECT provisioning_status FROM clients WHERE id=$1 FOR UPDATE`, id).Scan(&state); e != nil {
		return e
	}
	if state != "active" {
		return fmt.Errorf("client no longer active")
	}
	return nil
}

// Reserve the immutable request before any Kubernetes mutation. Legacy Stage
// 69 reservations may be adopted only if a matching certificate UID receipt
// proves that it was the manual publication path, not a Helm/base domain.
func publishReserve(ctx context.Context, d dynamic.Interface, id int64, n cmNS, in publicationInput, plan publicationPlan) (publicationIntent, error) {
	out := publicationIntent{}
	tx, e := clientsDB.BeginTx(ctx, nil)
	if e != nil {
		return out, e
	}
	defer tx.Rollback()
	if e = publishLockClient(ctx, tx, id); e != nil {
		return out, e
	}
	if e = tx.QueryRowContext(ctx, `SELECT id FROM client_provisioning_jobs WHERE client_id=$1 AND status='succeeded' ORDER BY id LIMIT 1`, id).Scan(&out.Job); e != nil {
		return out, fmt.Errorf("missing successful provisioning record: %w", e)
	}
	var nsID int64
	if e = tx.QueryRowContext(ctx, `SELECT id FROM client_namespaces WHERE client_id=$1 AND namespace_name=$2 AND kubernetes_uid=$3`, id, n.Name, n.UID).Scan(&nsID); e != nil {
		return out, e
	}
	var owner, storedNS, port int64
	var service, issuer string
	e = tx.QueryRowContext(ctx, `SELECT id,client_id,COALESCE(namespace_id,0),COALESCE(backend_service,''),COALESCE(backend_port,0),certificate_environment FROM client_domains WHERE domain_name=$1 FOR UPDATE`, in.Domain).Scan(&out.ID, &owner, &storedNS, &service, &port, &issuer)
	if e != nil && e != sql.ErrNoRows {
		return out, e
	}
	if e == nil {
		out.Reserved = true
		if owner != id || storedNS != nsID || service != in.Service || port != in.Port || issuer != in.Issuer {
			return out, fmt.Errorf("domain already reserved for a different client or publication")
		}
		var nsUID, svcUID string
		var rate int64
		e = tx.QueryRowContext(ctx, `SELECT publication_key,namespace_uid,service_uid,rate_limit_rps FROM client_service_publications WHERE domain_id=$1`, out.ID).Scan(&out.Key, &nsUID, &svcUID, &rate)
		if e == sql.ErrNoRows {
			out.Legacy = true
		} else if e != nil {
			return out, e
		} else if nsUID != n.UID || svcUID != in.UID || rate != in.Rate {
			return out, fmt.Errorf("publication parameters changed (UID or rate); use original request")
		}
	}
	var cert *unstructured.Unstructured
	routeOwned := false
	for i, r := range plan.Resources {
		live, receipt, e := publishCheckResource(ctx, tx, d, r, out)
		if e != nil {
			return out, e
		}
		if i == 0 {
			cert = live
			if out.Legacy && (live == nil || receipt == "") {
				return out, fmt.Errorf("legacy domain reservation has no verified Certificate receipt; manual reconciliation required")
			}
		}
		if i == len(plan.Resources)-1 {
			routeOwned = live != nil && receipt != ""
		}
		if live == nil {
			if _, e = d.Resource(r.GVR).Namespace(n.Name).Create(ctx, r.Object, metav1.CreateOptions{FieldManager: "admin-api-publication", FieldValidation: "Strict", DryRun: []string{metav1.DryRunAll}}); e != nil {
				return out, fmt.Errorf("%s preflight: %w", r.Object.GetKind(), e)
			}
		}
	}
	if e = publishCheckSecret(ctx, n.Name, plan, cert); e != nil {
		return out, e
	}
	if e = publishGateway(ctx, d, plan, out.Reserved && routeOwned, true); e != nil {
		return out, e
	}
	if !out.Reserved {
		e = tx.QueryRowContext(ctx, `INSERT INTO client_domains(client_id,namespace_id,domain_name,backend_service,backend_port,certificate_environment) VALUES($1,$2,$3,$4,$5,$6) RETURNING id`, id, nsID, in.Domain, in.Service, in.Port, in.Issuer).Scan(&out.ID)
		if e != nil {
			return out, fmt.Errorf("domain reservation failed: %w", e)
		}
	}
	if out.Key == "" {
		out.Key, e = publishKey()
		if e != nil {
			return out, e
		}
		_, e = tx.ExecContext(ctx, `INSERT INTO client_service_publications(domain_id,publication_key,namespace_uid,service_uid,rate_limit_rps) VALUES($1,$2,$3,$4,$5)`, out.ID, out.Key, n.UID, in.UID, in.Rate)
		if e != nil {
			return out, e
		}
	}
	if e = tx.Commit(); e != nil {
		return out, fmt.Errorf("reservation outcome unknown; retry same request: %w", e)
	}
	return out, nil
}

func publishResume(ctx context.Context, d dynamic.Interface, id int64, n cmNS, in publicationInput, plan publicationPlan, intent publicationIntent) error {
	// A second transaction holds the client row lock until the listener update,
	// serializing with Delete Client across API replicas. Receipts commit via a
	// separate connection BEFORE Gateway mutation, to preserve cleanup ownership.
	lock, e := clientsDB.BeginTx(ctx, nil)
	if e != nil {
		return e
	}
	defer lock.Rollback()
	if e = publishLockClient(ctx, lock, id); e != nil {
		return e
	}
	var key string
	if e = lock.QueryRowContext(ctx, `SELECT publication_key FROM client_service_publications WHERE domain_id=$1`, intent.ID).Scan(&key); e != nil || key != intent.Key {
		return fmt.Errorf("publication reservation changed")
	}
	if e = publishVerifyService(ctx, n, in); e != nil {
		return e
	}
	intent.Reserved = true
	for i, r := range plan.Resources {
		if e = publishVerifyService(ctx, n, in); e != nil {
			return e
		}
		live, _, e := publishCheckResource(ctx, lock, d, r, intent)
		if e != nil {
			return e
		}
		if i == 0 {
			if e = publishCheckSecret(ctx, n.Name, plan, live); e != nil {
				return e
			}
		}
		if live == nil {
			obj := r.Object.DeepCopy()
			obj.SetAnnotations(map[string]string{publicationAnnotation: intent.Key})
			live, e = d.Resource(r.GVR).Namespace(n.Name).Create(ctx, obj, metav1.CreateOptions{FieldManager: "admin-api-publication", FieldValidation: "Strict"})
			if apierrors.IsAlreadyExists(e) {
				live, _, e = publishCheckResource(ctx, lock, d, r, intent)
			}
			if e != nil {
				return fmt.Errorf("%s creation: %w", obj.GetKind(), e)
			}
			if live == nil || live.GetAnnotations()[publicationAnnotation] != intent.Key {
				return fmt.Errorf("created resource marker missing; refusing to adopt")
			}
		}
		if e = cmVerify(ctx, n, false); e != nil {
			return e
		}
		if e = publishRecordReceipt(ctx, intent.Job, live); e != nil {
			return e
		}
	}
	if e = publishVerifyService(ctx, n, in); e != nil {
		return e
	}
	if e = publishGateway(ctx, d, plan, true, false); e != nil {
		return e
	}
	return lock.Commit()
}
func publishFail(w http.ResponseWriter, e error, partial bool) {
	status := 409
	if apierrors.IsForbidden(e) {
		status = 403
	}
	msg := e.Error()
	if partial {
		msg = "Publication reserved; retry with the SAME Service, UID, domain, issuer, port and rate. " + msg
	}
	cmFail(w, status, msg)
}
func cmPublishService(ctx context.Context, w http.ResponseWriter, r *http.Request, d dynamic.Interface, id int64, names []cmNS, status string) {
	if r.Method != http.MethodPost {
		methodNotAllowed(w)
		return
	}
	if status != "active" {
		cmFail(w, 409, "Client must be active")
		return
	}
	var in publicationInput
	dec := json.NewDecoder(http.MaxBytesReader(w, r.Body, 8192))
	dec.DisallowUnknownFields()
	if dec.Decode(&in) != nil || dec.Decode(new(any)) != io.EOF || !publishDomainValid(in.Domain, in.Issuer) || in.Port < 1 || in.Port > 65535 || in.Rate < 1 || in.Rate > 2147483647 || in.UID == "" {
		cmFail(w, 400, "Invalid publication input")
		return
	}
	select {
	case manualGate <- struct{}{}:
		defer func() { <-manualGate }()
	default:
		cmFail(w, 429, "Another operation is running")
		return
	}
	var n cmNS
	for _, v := range names {
		if v.Name == in.Namespace {
			n = v
		}
	}
	if n.Name == "" {
		cmFail(w, 409, "Namespace identity not verified")
		return
	}
	if e := cmEnsureBindings(ctx, n); e != nil {
		publishFail(w, e, false)
		return
	}
	if e := publishVerifyService(ctx, n, in); e != nil {
		publishFail(w, e, false)
		return
	}
	plan := publishPlan(in)
	intent, e := publishReserve(ctx, d, id, n, in, plan)
	if e != nil {
		publishFail(w, e, false)
		return
	}
	if e = publishResume(ctx, d, id, n, in, plan, intent); e != nil {
		publishFail(w, e, true)
		return
	}
	code := 201
	if intent.Reserved {
		code = 200
	}
	writeJSON(w, code, map[string]any{"status": "submitted", "domain": in.Domain, "certificate": plan.Resources[0].Object.GetName(), "route": plan.Resources[len(plan.Resources)-1].Object.GetName(), "resumed": intent.Reserved})
}
