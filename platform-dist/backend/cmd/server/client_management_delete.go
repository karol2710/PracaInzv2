package main

import (
	"context"
	"database/sql"
	"fmt"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/runtime/schema"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/util/retry"
	"time"
)

type cmScheduleReceipt struct{ Name, UID, Namespace string }

func cmSchedules(ctx context.Context, id int64, ns []cmNS) ([]cmScheduleReceipt, error) {
	expected := map[string]string{}
	for _, n := range ns {
		expected[n.Name+"-daily"] = n.Name
	}
	rows, e := clientsDB.QueryContext(ctx, `SELECT DISTINCT o.object_name,o.object_uid FROM client_provisioning_objects o JOIN client_provisioning_jobs j ON j.id=o.job_id WHERE j.client_id=$1 AND o.kind='Schedule' AND o.api_version='velero.io/v1' AND o.namespace_name='velero'`, id)
	if e != nil {
		return nil, e
	}
	defer rows.Close()
	out := []cmScheduleReceipt{}
	seen := map[string]bool{}
	for rows.Next() {
		var v cmScheduleReceipt
		if e = rows.Scan(&v.Name, &v.UID); e != nil {
			return nil, e
		}
		v.Namespace = expected[v.Name]
		if v.Namespace == "" || seen[v.Name] || v.UID == "" {
			return nil, fmt.Errorf("ambiguous schedule receipt: %s", v.Name)
		}
		seen[v.Name] = true
		out = append(out, v)
	}
	if e = rows.Err(); e != nil {
		return nil, e
	}
	for name := range expected {
		if !seen[name] {
			return nil, fmt.Errorf("missing schedule receipt: %s", name)
		}
	}
	return out, nil
}
func cmScheduleResource(d dynamic.Interface) dynamic.ResourceInterface {
	return d.Resource(schema.GroupVersionResource{Group: "velero.io", Version: "v1", Resource: "schedules"}).Namespace("velero")
}
func cmGetSchedule(ctx context.Context, d dynamic.Interface, v cmScheduleReceipt) (*unstructured.Unstructured, error) {
	o, e := cmScheduleResource(d).Get(ctx, v.Name, metav1.GetOptions{})
	if apierrors.IsNotFound(e) {
		return nil, nil
	}
	if e != nil {
		return nil, e
	}
	if string(o.GetUID()) != v.UID {
		return nil, fmt.Errorf("schedule identity changed: %s", v.Name)
	}
	included, ok, e := unstructured.NestedStringSlice(o.Object, "spec", "template", "includedNamespaces")
	if e != nil || !ok || len(included) != 1 || included[0] != v.Namespace {
		return nil, fmt.Errorf("schedule scope changed: %s", v.Name)
	}
	return o, nil
}
func cmDeleteSchedules(ctx context.Context, d dynamic.Interface, schedules []cmScheduleReceipt, dry bool) error {
	for _, v := range schedules {
		o, e := cmGetSchedule(ctx, d, v)
		if e != nil {
			return e
		}
		if o == nil {
			continue
		}
		uid, rv := o.GetUID(), o.GetResourceVersion()
		policy := metav1.DeletePropagationOrphan
		opts := metav1.DeleteOptions{Preconditions: &metav1.Preconditions{UID: &uid, ResourceVersion: &rv}, PropagationPolicy: &policy}
		if dry {
			opts.DryRun = []string{metav1.DryRunAll}
		}
		if e = cmScheduleResource(d).Delete(ctx, v.Name, opts); e != nil && !apierrors.IsNotFound(e) {
			return e
		}
	}
	return nil
}
func cmGatewayOwners(ctx context.Context, id int64, ns []cmNS) (map[string]bool, map[string]cmListenerOwner, error) {
	names := map[string]bool{}
	domains := map[string]map[string]bool{}
	for _, n := range ns {
		names[n.Name] = true
		domains[n.Name] = map[string]bool{}
	}
	rows, e := clientsDB.QueryContext(ctx, `SELECT n.namespace_name,d.domain_name FROM client_domains d JOIN client_namespaces n ON n.id=d.namespace_id WHERE d.client_id=$1 AND n.client_id=$1 AND d.backend_service IS NOT NULL`, id)
	if e != nil {
		return nil, nil, e
	}
	for rows.Next() {
		var n, host string
		if e = rows.Scan(&n, &host); e != nil {
			rows.Close()
			return nil, nil, e
		}
		if !names[n] {
			rows.Close()
			return nil, nil, fmt.Errorf("invalid domain ownership")
		}
		domains[n][host] = true
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return nil, nil, e
	}
	rows, e = clientsDB.QueryContext(ctx, `SELECT DISTINCT o.namespace_name,o.object_name FROM client_provisioning_objects o JOIN client_provisioning_jobs j ON j.id=o.job_id WHERE j.client_id=$1 AND o.kind='HTTPRoute' AND o.api_version='gateway.networking.k8s.io/v1'`, id)
	if e != nil {
		return nil, nil, e
	}
	defer rows.Close()
	owners := map[string]cmListenerOwner{}
	for rows.Next() {
		var n, route string
		if e = rows.Scan(&n, &route); e != nil {
			return nil, nil, e
		}
		listener, ok := cmListenerName(route)
		if !ok || !names[n] {
			return nil, nil, fmt.Errorf("unrecognized route receipt: %s/%s", n, route)
		}
		if old, exists := owners[listener]; exists && old.Namespace != n {
			return nil, nil, fmt.Errorf("ambiguous listener receipt")
		}
		owners[listener] = cmListenerOwner{n, domains[n]}
	}
	return names, owners, rows.Err()
}
func cmGatewayResource(d dynamic.Interface) dynamic.ResourceInterface {
	return d.Resource(platformGatewayGVR).Namespace("envoy-gateway-system")
}
func cmReadGateway(ctx context.Context, d dynamic.Interface, names map[string]bool, owners map[string]cmListenerOwner) (*unstructured.Unstructured, []any, []string, error) {
	o, e := cmGatewayResource(d).Get(ctx, "platform-gateway", metav1.GetOptions{})
	if e != nil {
		return nil, nil, nil, e
	}
	list, ok, e := unstructured.NestedSlice(o.Object, "spec", "listeners")
	if e != nil || !ok {
		return nil, nil, nil, fmt.Errorf("gateway listener list unavailable")
	}
	keep, removed, e := cmFilterListeners(list, names, owners)
	return o, keep, removed, e
}
func cmDeleteListeners(ctx context.Context, d dynamic.Interface, names map[string]bool, owners map[string]cmListenerOwner, dry bool) error {
	return retry.RetryOnConflict(retry.DefaultRetry, func() error {
		o, keep, removed, e := cmReadGateway(ctx, d, names, owners)
		if e != nil {
			return e
		}
		if len(removed) == 0 {
			return nil
		}
		if e = unstructured.SetNestedSlice(o.Object, keep, "spec", "listeners"); e != nil {
			return e
		}
		opts := metav1.UpdateOptions{FieldValidation: "Strict", FieldManager: "admin-api-gateway"}
		if dry {
			opts.DryRun = []string{metav1.DryRunAll}
		}
		_, e = cmGatewayResource(d).Update(ctx, o, opts)
		return e
	})
}
func cmState(ctx context.Context, tx *sql.Tx, id int64) error {
	var state string
	if e := tx.QueryRowContext(ctx, `SELECT provisioning_status FROM clients WHERE id=$1 FOR UPDATE`, id).Scan(&state); e != nil {
		return e
	}
	if state != "active" && state != "deleting" && state != "suspended" {
		return fmt.Errorf("client state %s requires manual reconciliation", state)
	}
	var open int
	if e := tx.QueryRowContext(ctx, `SELECT count(*) FROM client_provisioning_jobs WHERE client_id=$1 AND status IN ('pending','running')`, id).Scan(&open); e != nil || open != 0 {
		return fmt.Errorf("provisioning job active or unavailable")
	}
	return nil
}
func cmDeleteNamespaces(ctx context.Context, ns []cmNS, dry bool) error {
	for _, n := range ns {
		live, e := kubeClient.CoreV1().Namespaces().Get(ctx, n.Name, metav1.GetOptions{})
		if apierrors.IsNotFound(e) {
			continue
		}
		if e != nil {
			return e
		}
		if string(live.UID) != n.UID || live.Labels["platform-client"] != "true" {
			return fmt.Errorf("namespace identity changed: %s", n.Name)
		}
		uid := types.UID(n.UID)
		opts := metav1.DeleteOptions{Preconditions: &metav1.Preconditions{UID: &uid}}
		if dry {
			opts.DryRun = []string{metav1.DryRunAll}
		}
		e = kubeClient.CoreV1().Namespaces().Delete(ctx, n.Name, opts)
		if e != nil && !apierrors.IsNotFound(e) {
			return e
		}
	}
	return nil
}

// Durable client state is the retry marker; UID checks make repeated operations
// safe. External cleanup is preflighted before disabling accounts. Historical
// backups, retained PVs and unowned cluster-scoped resources are not erased.
func cmDeleteClient(ctx context.Context, d dynamic.Interface, id int64, ns []cmNS) error {
	if len(ns) == 0 {
		return fmt.Errorf("no verified namespace records; manual reconciliation required")
	}
	for _, n := range ns {
		if e := cmVerify(ctx, n, true); e != nil {
			return e
		}
	}
	// Keep the row lock until preflight has completed, but commit before any real
	// Kubernetes mutation. Manual apply and management share manualGate.
	tx, e := clientsDB.BeginTx(ctx, nil)
	if e != nil {
		return e
	}
	defer tx.Rollback()
	if e = cmState(ctx, tx, id); e != nil {
		return e
	}
	schedules, e := cmSchedules(ctx, id, ns)
	if e != nil {
		return e
	}
	names, owners, e := cmGatewayOwners(ctx, id, ns)
	if e != nil {
		return e
	}
	if e = cmDeleteSchedules(ctx, d, schedules, true); e != nil {
		return fmt.Errorf("schedule preflight: %w", e)
	}
	if e = cmDeleteListeners(ctx, d, names, owners, true); e != nil {
		return fmt.Errorf("gateway preflight: %w", e)
	}
	if e = cmDeleteNamespaces(ctx, ns, true); e != nil {
		return fmt.Errorf("namespace preflight: %w", e)
	}
	if _, e = tx.ExecContext(ctx, `UPDATE clients SET provisioning_status='deleting',updated_at=now() WHERE id=$1`, id); e != nil {
		return e
	}
	if _, e = tx.ExecContext(ctx, `UPDATE app_users SET is_active=false WHERE client_id=$1`, id); e != nil {
		return e
	}
	if _, e = tx.ExecContext(ctx, `UPDATE app_sessions SET revoked_at=now() WHERE user_id IN (SELECT id FROM app_users WHERE client_id=$1) AND revoked_at IS NULL`, id); e != nil {
		return e
	}
	if e = tx.Commit(); e != nil {
		return e
	}
	for _, n := range ns {
		if e = cmVerify(ctx, n, true); e != nil {
			return e
		}
	}
	if e = cmDeleteSchedules(ctx, d, schedules, false); e != nil {
		return e
	}
	if e = cmDeleteListeners(ctx, d, names, owners, false); e != nil {
		return e
	}
	if e = cmDeleteNamespaces(ctx, ns, false); e != nil {
		return e
	}
	wait, cancel := context.WithTimeout(ctx, 150*time.Second)
	defer cancel()
	for _, v := range schedules {
		for {
			o, e := cmGetSchedule(wait, d, v)
			if e != nil {
				return fmt.Errorf("schedule deletion pending: %s; retry later", v.Name)
			}
			if o == nil {
				break
			}
			select {
			case <-wait.Done():
				return fmt.Errorf("schedule terminating: %s; retry later", v.Name)
			case <-time.After(2 * time.Second):
			}
		}
	}
	for _, n := range ns {
		for {
			o, e := kubeClient.CoreV1().Namespaces().Get(wait, n.Name, metav1.GetOptions{})
			if apierrors.IsNotFound(e) {
				break
			}
			if e != nil {
				return fmt.Errorf("deletion pending; reload and retry: %s", n.Name)
			}
			if string(o.UID) != n.UID {
				return fmt.Errorf("namespace name reused: %s", n.Name)
			}
			select {
			case <-wait.Done():
				return fmt.Errorf("namespace terminating; retry Delete Client later: %s", n.Name)
			case <-time.After(2 * time.Second):
			}
		}
	}
	// Verify that no owned listeners were re-added while waiting. Never mark
	// database cleanup complete until all known external platform objects are gone.
	_, _, remaining, e := cmReadGateway(ctx, d, names, owners)
	if e != nil {
		return e
	}
	if len(remaining) != 0 {
		return fmt.Errorf("client gateway listeners remain; retry deletion")
	}
	// Do not directly erase volumes; Delete reclaim policy is handled by CSI.
	// Wait for still-referenced Delete PVs, and keep Retain PVs intentionally.
	pvs, e := kubeClient.CoreV1().PersistentVolumes().List(ctx, metav1.ListOptions{})
	if e != nil {
		return e
	}
	for _, p := range pvs.Items {
		if p.Spec.ClaimRef != nil && names[p.Spec.ClaimRef.Namespace] && string(p.Spec.PersistentVolumeReclaimPolicy) == "Delete" {
			return fmt.Errorf("PV %s still awaiting storage cleanup; retry deletion later", p.Name)
		}
	}
	tx, e = clientsDB.BeginTx(ctx, nil)
	if e != nil {
		return e
	}
	defer tx.Rollback()
	var state string
	if e = tx.QueryRowContext(ctx, `SELECT provisioning_status FROM clients WHERE id=$1 FOR UPDATE`, id).Scan(&state); e != nil {
		return e
	}
	if state != "deleting" {
		return fmt.Errorf("client state changed")
	}
	for _, q := range []string{`DELETE FROM app_users WHERE client_id=$1`, `DELETE FROM client_provisioning_objects WHERE job_id IN (SELECT id FROM client_provisioning_jobs WHERE client_id=$1)`, `DELETE FROM client_provisioning_jobs WHERE client_id=$1`, `DELETE FROM client_yaml_files WHERE client_id=$1`, `DELETE FROM client_domains WHERE client_id=$1`, `DELETE FROM client_helm_releases WHERE client_id=$1`, `DELETE FROM clients WHERE id=$1 AND provisioning_status='deleting'`} {
		if _, e = tx.ExecContext(ctx, q, id); e != nil {
			return e
		}
	}
	return tx.Commit()
}
