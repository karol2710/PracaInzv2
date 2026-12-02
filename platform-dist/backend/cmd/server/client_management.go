package main

import (
	"context"
	"database/sql"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/discovery"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/metadata"
	"log"
	"net/http"
	"os"
	"sort"
	"strconv"
	"strings"
	"sync"
	"time"
)

type cmNS struct {
	Name string `json:"name"`
	UID  string `json:"uid"`
}
type cmKind struct {
	GVR   schema.GroupVersionResource
	Kind  string
	Verbs []string
}

var cmDiscovery struct {
	sync.Mutex
	until   time.Time
	kinds   []cmKind
	warning string
}

func cmDiscover() ([]cmKind, string, error) {
	cmDiscovery.Lock()
	defer cmDiscovery.Unlock()
	if time.Now().Before(cmDiscovery.until) {
		return cmDiscovery.kinds, cmDiscovery.warning, nil
	}
	cfg := *manualConfig
	cfg.Timeout = 15 * time.Second
	disc, e := discovery.NewDiscoveryClientForConfig(&cfg)
	if e != nil {
		return nil, "", e
	}
	lists, e := disc.ServerPreferredNamespacedResources()
	if len(lists) == 0 && e != nil {
		return nil, "", e
	}
	kinds := []cmKind{}
	seen := map[string]bool{}
	for _, l := range lists {
		if l == nil {
			continue
		}
		gv, err := schema.ParseGroupVersion(l.GroupVersion)
		if err != nil {
			continue
		}
		for _, a := range l.APIResources {
			key := gv.Group + "/" + a.Name
			if !a.Namespaced || strings.Contains(a.Name, "/") || !cmHasVerb(a.Verbs, "list") || seen[key] {
				continue
			}
			seen[key] = true
			kinds = append(kinds, cmKind{gv.WithResource(a.Name), a.Kind, a.Verbs})
		}
	}
	warning := ""
	if e != nil {
		warning = "API discovery incomplete: " + e.Error()
	}
	cmDiscovery.kinds = kinds
	cmDiscovery.warning = warning
	cmDiscovery.until = time.Now().Add(30 * time.Second)
	return kinds, warning, nil
}
func cmResolve(version, resource, kind string) (cmKind, error) {
	kinds, _, e := cmDiscover()
	if e != nil {
		return cmKind{}, e
	}
	for _, k := range kinds {
		if k.GVR.GroupVersion().String() == version && k.GVR.Resource == resource && k.Kind == kind {
			return k, nil
		}
	}
	return cmKind{}, fmt.Errorf("API resource not served; reload inventory")
}
func cmNamespaces(ctx context.Context, id int64) ([]cmNS, error) {
	rows, e := clientsDB.QueryContext(ctx, `SELECT namespace_name,COALESCE(kubernetes_uid,'') FROM client_namespaces WHERE client_id=$1 ORDER BY namespace_name`, id)
	if e != nil {
		return nil, e
	}
	defer rows.Close()
	out := []cmNS{}
	for rows.Next() {
		var n cmNS
		if e = rows.Scan(&n.Name, &n.UID); e != nil {
			return nil, e
		}
		out = append(out, n)
	}
	return out, rows.Err()
}
func cmVerify(ctx context.Context, n cmNS, missingOK bool) error {
	if n.UID == "" {
		return fmt.Errorf("unverified namespace %s", n.Name)
	}
	o, e := kubeClient.CoreV1().Namespaces().Get(ctx, n.Name, metav1.GetOptions{})
	if apierrors.IsNotFound(e) && missingOK {
		return nil
	}
	if e != nil {
		return e
	}
	if string(o.UID) != n.UID || o.Labels["platform-client"] != "true" {
		return fmt.Errorf("namespace identity mismatch: %s", n.Name)
	}
	return nil
}
func cmManageable(ctx context.Context, id int64) error {
	var state string
	if e := clientsDB.QueryRowContext(ctx, `SELECT provisioning_status FROM clients WHERE id=$1`, id).Scan(&state); e != nil {
		return e
	}
	if state != "active" && state != "suspended" {
		return fmt.Errorf("client is not available for management")
	}
	return nil
}
func cmFail(w http.ResponseWriter, status int, msg string) {
	writeJSON(w, status, map[string]any{"error": msg})
}
func clientManagementHandler(w http.ResponseWriter, r *http.Request) {
	if manualConfig == nil || os.Getenv("CLIENT_MANAGEMENT_ENABLED") != "true" {
		cmFail(w, 409, "Client Management disabled")
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 4*time.Minute)
	defer cancel()
	path := strings.Trim(strings.TrimPrefix(r.URL.Path, "/api/v1/client-management"), "/")
	if path == "" {
		if r.Method != http.MethodGet {
			methodNotAllowed(w)
			return
		}
		rows, e := clientsDB.QueryContext(ctx, `SELECT id::text,client_name,provisioning_status FROM clients ORDER BY client_name`)
		if e != nil {
			cmFail(w, 503, "Database unavailable")
			return
		}
		defer rows.Close()
		out := []map[string]string{}
		for rows.Next() {
			var id, n, s string
			if rows.Scan(&id, &n, &s) != nil {
				cmFail(w, 503, "Database unavailable")
				return
			}
			out = append(out, map[string]string{"id": id, "name": n, "status": s})
		}
		if rows.Err() != nil {
			cmFail(w, 503, "Database unavailable")
			return
		}
		writeJSON(w, 200, map[string]any{"clients": out})
		return
	}
	parts := strings.Split(path, "/")
	id, e := strconv.ParseInt(parts[0], 10, 64)
	if e != nil || id <= 0 {
		cmFail(w, 400, "Invalid client ID")
		return
	}
	if len(parts) == 2 && parts[1] == "info" {
		cmClientInfo(ctx, w, r, id)
		return
	}
	var status, name string
	if e = clientsDB.QueryRowContext(ctx, `SELECT provisioning_status,client_name FROM clients WHERE id=$1`, id).Scan(&status, &name); e != nil {
		if e == sql.ErrNoRows {
			cmFail(w, 404, "Client not found")
		} else {
			cmFail(w, 503, "Database unavailable")
		}
		return
	}
	ns, e := cmNamespaces(ctx, id)
	if e != nil {
		cmFail(w, 503, "Database unavailable")
		return
	}
	d, e := dynamic.NewForConfig(manualConfig)
	if e != nil {
		cmFail(w, 503, "Kubernetes unavailable")
		return
	}
	if len(parts) == 2 && parts[1] == "publish" {
		cmPublishService(ctx, w, r, d, id, ns, status)
		return
	}
	if len(parts) == 1 && r.Method == http.MethodDelete {
		if os.Getenv("CLIENT_DELETION_ENABLED") != "true" {
			cmFail(w, 409, "Client deletion disabled")
			return
		}
		r.Body = http.MaxBytesReader(w, r.Body, 4096)
		dec := json.NewDecoder(r.Body)
		dec.DisallowUnknownFields()
		var confirmation struct {
			Confirm string `json:"confirm"`
		}
		if dec.Decode(&confirmation) != nil || dec.Decode(new(any)) != io.EOF || confirmation.Confirm != name {
			cmFail(w, 400, "Client name confirmation required")
			return
		}
		select {
		case manualGate <- struct{}{}:
			defer func() { <-manualGate }()
		default:
			cmFail(w, 429, "Another operation is running")
			return
		}
		if cmAutoRBACEnabled() {
			if err := cmReconcileRBAC(ctx); err != nil {
				log.Printf("RBAC before client deletion: %v", err)
			}
		}
		if e = cmDeleteClient(ctx, d, id, ns); e != nil {
			cmFail(w, 409, e.Error())
			return
		}
		writeJSON(w, 200, map[string]string{"status": "deleted"})
		return
	}
	if len(parts) == 2 && parts[1] == "resources" && r.Method == http.MethodGet {
		cmList(ctx, w, d, id, ns, status == "active" || status == "suspended")
		return
	}
	if len(parts) != 5 || parts[1] != "resources" {
		cmFail(w, 404, "Unknown endpoint")
		return
	}
	if status != "active" && status != "suspended" {
		cmFail(w, 409, "Client not available for management")
		return
	}
	if parts[3] == "Gateway listener" {
		cmManageListener(ctx, w, r, d, id, ns, parts[2], parts[4])
		return
	}
	if cmAutoRBACEnabled() && (parts[2] == "(cluster)" || parts[2] == "velero" || parts[3] == "Namespace") {
		if err := cmReconcileRBAC(ctx); err != nil {
			log.Printf("RBAC before external operation: %v", err)
		}
	}
	res, obj, k, e := cmTarget(ctx, d, id, ns, parts[2], parts[3], parts[4], r.URL.Query().Get("apiVersion"), r.URL.Query().Get("resource"))
	if e != nil {
		status := 409
		if apierrors.IsForbidden(e) {
			status = 403
		}
		if apierrors.IsNotFound(e) {
			status = 404
		}
		cmFail(w, status, e.Error())
		return
	}
	uid := types.UID(r.URL.Query().Get("uid"))
	if uid == "" || uid != obj.GetUID() {
		cmFail(w, 409, "Resource identity changed; reload")
		return
	}
	verb := map[string]string{"GET": "get", "PUT": "update", "DELETE": "delete"}[r.Method]
	if verb == "" || !cmHasVerb(k.Verbs, verb) {
		cmFail(w, 405, "Operation not supported by Kubernetes API")
		return
	}
	if r.Method == http.MethodGet {
		obj.SetManagedFields(nil)
		delete(obj.Object, "status")
		writeJSON(w, 200, obj.Object)
		return
	}
	select {
	case manualGate <- struct{}{}:
		defer func() { <-manualGate }()
	default:
		cmFail(w, 429, "Another operation is running")
		return
	}
	if e = cmManageable(ctx, id); e != nil {
		cmFail(w, 409, "Client state changed; reload")
		return
	}
	// Re-resolve after taking the mutation gate, including external ownership.
	res, obj, k, e = cmTarget(ctx, d, id, ns, parts[2], parts[3], parts[4], r.URL.Query().Get("apiVersion"), r.URL.Query().Get("resource"))
	if e != nil || obj.GetUID() != uid {
		cmFail(w, 409, "Resource identity or ownership changed; reload")
		return
	}
	if r.Method == http.MethodDelete {
		uid := types.UID(r.URL.Query().Get("uid"))
		if uid == "" || uid != obj.GetUID() {
			cmFail(w, 409, "Resource identity changed")
			return
		}
		policy := metav1.DeletePropagationForeground
		if parts[3] == "Schedule" {
			policy = metav1.DeletePropagationOrphan
		}
		rv := obj.GetResourceVersion()
		opts := metav1.DeleteOptions{Preconditions: &metav1.Preconditions{UID: &uid, ResourceVersion: &rv}, PropagationPolicy: &policy}
		opts.DryRun = []string{metav1.DryRunAll}
		if e = res.Delete(ctx, obj.GetName(), opts); e == nil {
			opts.DryRun = nil
			e = res.Delete(ctx, obj.GetName(), opts)
		}
		if e != nil {
			status := 409
			if apierrors.IsForbidden(e) {
				status = 403
			}
			cmFail(w, status, manualKubeError(parts[3], "Delete", obj.GetName(), e))
			return
		}
		writeJSON(w, 202, map[string]string{"status": "deletion requested"})
		return
	}
	if r.Method != http.MethodPut {
		methodNotAllowed(w)
		return
	}
	r.Body = http.MaxBytesReader(w, r.Body, 2<<20)
	raw, e := io.ReadAll(r.Body)
	if e != nil {
		cmFail(w, 400, "Invalid body")
		return
	}
	var next unstructured.Unstructured
	if e = next.UnmarshalJSON(raw); e != nil || next.GetUID() != obj.GetUID() || next.GetResourceVersion() != obj.GetResourceVersion() || next.GetName() != obj.GetName() || next.GetNamespace() != obj.GetNamespace() || next.GetKind() != obj.GetKind() || next.GetAPIVersion() != obj.GetAPIVersion() {
		cmFail(w, 409, "Object identity/version changed; reload editor")
		return
	}
	if e = cmCheckExternalUpdate(parts[3], obj, &next); e != nil {
		cmFail(w, 422, e.Error())
		return
	}
	delete(next.Object, "status")
	next.SetManagedFields(nil)
	opts := metav1.UpdateOptions{DryRun: []string{metav1.DryRunAll}, FieldValidation: "Strict", FieldManager: "admin-api-management"}
	if _, e = res.Update(ctx, &next, opts); e == nil {
		opts.DryRun = nil
		_, e = res.Update(ctx, &next, opts)
	}
	if e != nil {
		status := 422
		if apierrors.IsForbidden(e) {
			status = 403
		}
		if apierrors.IsConflict(e) {
			status = 409
		}
		cmFail(w, status, manualKubeError(parts[3], "Update", obj.GetName(), e))
		return
	}
	writeJSON(w, 200, map[string]string{"status": "updated"})
}
func cmInventoryRow(k cmKind, o metav1.Object, phase string, active bool) map[string]any {
	return map[string]any{"kind": k.Kind, "name": o.GetName(), "namespace": o.GetNamespace(), "uid": string(o.GetUID()), "status": phase, "created": o.GetCreationTimestamp().Time, "apiVersion": k.GVR.GroupVersion().String(), "resource": k.GVR.Resource, "editable": active && cmHasVerb(k.Verbs, "get") && cmHasVerb(k.Verbs, "update"), "deletable": active && cmHasVerb(k.Verbs, "get") && cmHasVerb(k.Verbs, "delete")}
}
func cmList(ctx context.Context, w http.ResponseWriter, d dynamic.Interface, id int64, ns []cmNS, active bool) {
	kinds, warning, e := cmDiscover()
	if e != nil {
		cmFail(w, 503, "Discovery unavailable: "+e.Error())
		return
	}
	md, e := metadata.NewForConfig(manualConfig)
	if e != nil {
		cmFail(w, 503, "Metadata client unavailable")
		return
	}
	out := []map[string]any{}
	warnings := []string{}
	if warning != "" {
		warnings = append(warnings, warning)
	}
	verified := []cmNS{}
	for _, n := range ns {
		if e := cmVerify(ctx, n, false); e != nil {
			warnings = append(warnings, n.Name+": "+e.Error())
			continue
		}
		verified = append(verified, n)
	}
	type task struct {
		n cmNS
		k cmKind
	}
	type result struct {
		rows    []map[string]any
		warning string
		err     error
	}
	jobs := make(chan task)
	results := make(chan result)
	var wg sync.WaitGroup
	listCtx, cancel := context.WithCancel(ctx)
	defer cancel()
	for i := 0; i < 8; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for t := range jobs {
				rr := result{}
				token := ""
				for {
					opts := metav1.ListOptions{Limit: 200, Continue: token}
					if t.k.Kind == "Secret" || t.k.Kind != "Pod" && t.k.Kind != "Deployment" && t.k.Kind != "StatefulSet" && t.k.Kind != "ReplicaSet" && t.k.Kind != "Job" && t.k.Kind != "PersistentVolumeClaim" && t.k.Kind != "Certificate" {
						page, err := md.Resource(t.k.GVR).Namespace(t.n.Name).List(listCtx, opts)
						if err != nil {
							rr.err = err
							break
						}
						for _, o := range page.Items {
							phase := ""
							if o.DeletionTimestamp != nil {
								phase = "Terminating"
							}
							rr.rows = append(rr.rows, cmInventoryRow(t.k, &o, phase, active))
						}
						token = page.GetContinue()
					} else {
						page, err := d.Resource(t.k.GVR).Namespace(t.n.Name).List(listCtx, opts)
						if err != nil {
							rr.err = err
							break
						}
						for _, o := range page.Items {
							rr.rows = append(rr.rows, cmInventoryRow(t.k, &o, cmResourceStatus(&o, t.k.Kind), active))
						}
						token = page.GetContinue()
					}
					if len(rr.rows) > 10000 {
						rr.err = errors.New("Too many resources")
						break
					}
					if token == "" {
						break
					}
				}
				if rr.err != nil && !apierrors.IsNotFound(rr.err) {
					rr.warning = t.n.Name + "/" + t.k.Kind + " (" + t.k.GVR.GroupVersion().String() + "): " + rr.err.Error()
				}
				select {
				case results <- rr:
				case <-listCtx.Done():
					return
				}
			}
		}()
	}
	go func() {
		defer close(jobs)
		for _, n := range verified {
			for _, k := range kinds {
				select {
				case jobs <- task{n, k}:
				case <-listCtx.Done():
					return
				}
			}
		}
	}()
	go func() { wg.Wait(); close(results) }()
	for rr := range results {
		if rr.warning != "" {
			warnings = append(warnings, rr.warning)
		}
		out = append(out, rr.rows...)
		if len(out) > 10000 {
			cancel()
			cmFail(w, 413, "Too many resources")
			return
		}
	}
	if ctx.Err() != nil {
		cmFail(w, 503, "Inventory timed out")
		return
	}
	valid := map[string]bool{}
	verified2 := []cmNS{}
	for _, n := range verified {
		if cmVerify(ctx, n, false) != nil {
			warnings = append(warnings, n.Name+": identity changed")
			continue
		}
		valid[n.Name] = true
		verified2 = append(verified2, n)
	}
	filtered := []map[string]any{}
	for _, o := range out {
		if valid[fmt.Sprint(o["namespace"])] {
			filtered = append(filtered, o)
		}
	}
	out = filtered
	for _, n := range verified2 {
		out = append(out, map[string]any{"kind": "Namespace", "name": n.Name, "namespace": n.Name, "uid": n.UID, "status": "Verified", "apiVersion": "v1", "resource": "namespaces", "editable": active, "deletable": false})
	}
	cmListExternal(ctx, d, id, verified2, active, &out, &warnings)
	sort.Slice(out, func(i, j int) bool {
		return fmt.Sprint(out[i]["namespace"], out[i]["kind"], out[i]["name"]) < fmt.Sprint(out[j]["namespace"], out[j]["kind"], out[j]["name"])
	})
	writeJSON(w, 200, map[string]any{"resources": out, "warnings": warnings})
}

func cmHasVerb(verbs []string, verb string) bool {
	for _, v := range verbs {
		if v == verb {
			return true
		}
	}
	return false
}
func cmResourceStatus(o *unstructured.Unstructured, kind string) string {
	if o.GetDeletionTimestamp() != nil {
		return "Terminating"
	}
	phase, _, _ := unstructured.NestedString(o.Object, "status", "phase")
	if phase != "" {
		return phase
	}
	switch kind {
	case "Deployment", "StatefulSet", "ReplicaSet":
		desired, ok, _ := unstructured.NestedInt64(o.Object, "spec", "replicas")
		if ok {
			ready, _, _ := unstructured.NestedInt64(o.Object, "status", "readyReplicas")
			return fmt.Sprintf("%d/%d Ready", ready, desired)
		}
	case "Job":
		s, _, _ := unstructured.NestedInt64(o.Object, "status", "succeeded")
		a, _, _ := unstructured.NestedInt64(o.Object, "status", "active")
		f, _, _ := unstructured.NestedInt64(o.Object, "status", "failed")
		return fmt.Sprintf("Succeeded %d / Active %d / Failed %d", s, a, f)
	}
	conditions, _, _ := unstructured.NestedSlice(o.Object, "status", "conditions")
	for _, raw := range conditions {
		c := cmMap(raw)
		if cmText(c, "type") == "Ready" {
			return "Ready: " + cmText(c, "status")
		}
	}
	return ""
}
