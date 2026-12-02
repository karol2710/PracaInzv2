package main

import (
	"context"
	"errors"
	"fmt"
	"log"
	"os"
	"reflect"
	"sort"
	"strings"
	"sync"
	"time"

	rbacv1 "k8s.io/api/rbac/v1"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/util/validation"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/util/retry"
)

const (
	cmManualRole     = "platform-manual-deployer"
	cmResourcesRole  = "platform-client-management-resources"
	cmNamespacesRole = "platform-client-management-delete"
	cmPVsRole        = "platform-client-management-pvs"
	cmSchedulesRole  = "platform-client-management-schedules"
)

var cmRBACMutex sync.Mutex

func cmAutoRBACEnabled() bool { return os.Getenv("CLIENT_MANAGEMENT_ENABLED") == "true" }

func cmAllowedNamespace(name string) bool {
	if len(validation.IsDNS1123Label(name)) != 0 || len(name) > 42 || strings.HasPrefix(name, "kube-") || strings.HasPrefix(name, "rke2-") {
		return false
	}
	switch name {
	case "default", "admin-api", "velero", "seaweedfs", "cert-manager", "envoy-gateway-system", "longhorn-system", "metallb-system":
		return false
	}
	return true
}

// Fixed bindings, never bind arbitrary roles or grant another subject. Identity
// must already have been persisted by provisioning, or read from the DB.
func cmEnsureBindings(ctx context.Context, n cmNS) error {
	if !cmAllowedNamespace(n.Name) || n.UID == "" {
		return fmt.Errorf("invalid client namespace identity")
	}
	ns, e := kubeClient.CoreV1().Namespaces().Get(ctx, n.Name, metav1.GetOptions{})
	if e != nil {
		return e
	}
	if string(ns.UID) != n.UID || ns.Labels["platform-client"] != "true" || ns.DeletionTimestamp != nil || ns.Status.Phase != "Active" {
		return fmt.Errorf("namespace %s is not active and verified", n.Name)
	}
	subject := rbacv1.Subject{Kind: "ServiceAccount", Name: "admin-api-sa", Namespace: "admin-api"}
	for _, name := range []string{cmManualRole, cmResourcesRole} {
		ref := rbacv1.RoleRef{APIGroup: rbacv1.GroupName, Kind: "ClusterRole", Name: name}
		r := kubeClient.RbacV1().RoleBindings(n.Name)
		live, e := r.Get(ctx, name, metav1.GetOptions{})
		if apierrors.IsNotFound(e) {
			desired := &rbacv1.RoleBinding{ObjectMeta: metav1.ObjectMeta{Name: name, Namespace: n.Name}, RoleRef: ref, Subjects: []rbacv1.Subject{subject}}
			live, e = r.Create(ctx, desired, metav1.CreateOptions{FieldManager: "admin-api-rbac-reconciler", FieldValidation: "Strict"})
			if apierrors.IsAlreadyExists(e) {
				live, e = r.Get(ctx, name, metav1.GetOptions{})
			}
		}
		if e != nil {
			return fmt.Errorf("binding %s/%s: %w", n.Name, name, e)
		}
		if live.DeletionTimestamp != nil || live.RoleRef != ref || !reflect.DeepEqual(live.Subjects, []rbacv1.Subject{subject}) {
			return fmt.Errorf("conflicting binding %s/%s: refusing to adopt", n.Name, name)
		}
	}
	return cmVerify(ctx, n, false)
}

// One rule per group/resource. Only served, top-level namespaced resources;
// do not grant create, patch, bind, escalate or any subresource.
func cmDiscoveredRules(kinds []cmKind) []rbacv1.PolicyRule {
	out := []rbacv1.PolicyRule{}
	for _, k := range kinds {
		if k.GVR.Resource == "" || k.GVR.Resource == "*" || k.GVR.Group == "*" || strings.Contains(k.GVR.Resource, "/") || !cmHasVerb(k.Verbs, "list") {
			continue
		}
		verbs := []string{}
		for _, v := range []string{"get", "list", "update", "delete"} {
			if cmHasVerb(k.Verbs, v) {
				verbs = append(verbs, v)
			}
		}
		out = append(out, rbacv1.PolicyRule{APIGroups: []string{k.GVR.Group}, Resources: []string{k.GVR.Resource}, Verbs: verbs})
	}
	sort.Slice(out, func(i, j int) bool {
		return out[i].APIGroups[0]+"/"+out[i].Resources[0] < out[j].APIGroups[0]+"/"+out[j].Resources[0]
	})
	return out
}
func cmExactRules(group, resource string, names []string) []rbacv1.PolicyRule {
	if len(names) == 0 {
		return []rbacv1.PolicyRule{}
	}
	copyNames := append([]string(nil), names...)
	sort.Strings(copyNames)
	return []rbacv1.PolicyRule{{APIGroups: []string{group}, Resources: []string{resource}, ResourceNames: copyNames, Verbs: []string{"get", "update", "delete"}}}
}
func cmRulesEqual(a, b []rbacv1.PolicyRule) bool {
	return (len(a) == 0 && len(b) == 0) || reflect.DeepEqual(a, b)
}
func cmUpdateClusterRules(ctx context.Context, name string, rules []rbacv1.PolicyRule) error {
	r := kubeClient.RbacV1().ClusterRoles()
	return retry.RetryOnConflict(retry.DefaultRetry, func() error {
		o, e := r.Get(ctx, name, metav1.GetOptions{})
		if e != nil {
			return e
		}
		if o.AggregationRule != nil || o.DeletionTimestamp != nil {
			return fmt.Errorf("unexpected ClusterRole %s", name)
		}
		for k := range o.Labels {
			if strings.HasPrefix(k, "rbac.authorization.k8s.io/aggregate-to-") {
				return fmt.Errorf("unexpected aggregation label on %s", name)
			}
		}
		if cmRulesEqual(o.Rules, rules) {
			return nil
		}
		o.Rules = rules
		_, e = r.Update(ctx, o, metav1.UpdateOptions{FieldManager: "admin-api-rbac-reconciler", FieldValidation: "Strict"})
		return e
	})
}
func cmUpdateScheduleRules(ctx context.Context, rules []rbacv1.PolicyRule) error {
	r := kubeClient.RbacV1().Roles("velero")
	return retry.RetryOnConflict(retry.DefaultRetry, func() error {
		o, e := r.Get(ctx, cmSchedulesRole, metav1.GetOptions{})
		if e != nil {
			return e
		}
		if o.DeletionTimestamp != nil {
			return fmt.Errorf("schedule role terminating")
		}
		if cmRulesEqual(o.Rules, rules) {
			return nil
		}
		o.Rules = rules
		_, e = r.Update(ctx, o, metav1.UpdateOptions{FieldManager: "admin-api-rbac-reconciler", FieldValidation: "Strict"})
		return e
	})
}

// Verify the two cluster-wide exact-name grants and reject a cluster-wide
// binding of either namespaced management role before modifying any rules.
func cmCheckClusterBindings(ctx context.Context) error {
	r := kubeClient.RbacV1()
	list, e := r.ClusterRoleBindings().List(ctx, metav1.ListOptions{})
	if e != nil {
		return e
	}
	seen := map[string]bool{}
	subject := rbacv1.Subject{Kind: "ServiceAccount", Name: "admin-api-sa", Namespace: "admin-api"}
	for _, b := range list.Items {
		name := b.RoleRef.Name
		if name == cmResourcesRole || name == cmManualRole {
			return fmt.Errorf("unsafe cluster-wide binding %s", b.Name)
		}
		if name == cmNamespacesRole || name == cmPVsRole {
			if b.Name != name || b.RoleRef.Kind != "ClusterRole" || b.RoleRef.APIGroup != rbacv1.GroupName || !reflect.DeepEqual(b.Subjects, []rbacv1.Subject{subject}) || b.DeletionTimestamp != nil {
				return fmt.Errorf("unexpected cluster binding %s", b.Name)
			}
			seen[name] = true
		}
	}
	if !seen[cmNamespacesRole] || !seen[cmPVsRole] {
		return fmt.Errorf("Stage 71 bootstrap bindings missing")
	}
	b, e := r.RoleBindings("velero").Get(ctx, cmSchedulesRole, metav1.GetOptions{})
	if e != nil {
		return e
	}
	if b.RoleRef != (rbacv1.RoleRef{APIGroup: rbacv1.GroupName, Kind: "Role", Name: cmSchedulesRole}) || !reflect.DeepEqual(b.Subjects, []rbacv1.Subject{subject}) || b.DeletionTimestamp != nil {
		return fmt.Errorf("unexpected Velero schedule binding")
	}
	return nil
}

// Rebuild exact-name permissions from the database AND live namespace/PVC
// identities. Reconciliation is fail-closed on mismatches, and never modifies
// Helm deployer privileges. Run periodically and before global operations.
func cmReconcileRBAC(ctx context.Context) error {
	cmRBACMutex.Lock()
	defer cmRBACMutex.Unlock()
	if e := ctx.Err(); e != nil {
		return e
	}
	if e := cmCheckClusterBindings(ctx); e != nil {
		return e
	}
	rows, e := clientsDB.QueryContext(ctx, `SELECT n.namespace_name,n.kubernetes_uid,c.provisioning_status,COALESCE((SELECT CASE WHEN count(DISTINCT o.object_uid)=1 THEN min(o.object_uid) ELSE NULL END FROM client_provisioning_objects o JOIN client_provisioning_jobs j ON j.id=o.job_id WHERE j.client_id=c.id AND o.kind='Schedule' AND o.api_version='velero.io/v1' AND o.namespace_name='velero' AND o.object_name=n.namespace_name||'-daily' AND o.object_uid<>''),'') FROM client_namespaces n JOIN clients c ON c.id=n.client_id WHERE c.provisioning_status IN ('active','suspended','provisioning','deleting') AND n.kubernetes_uid IS NOT NULL AND n.kubernetes_uid<>'' ORDER BY n.namespace_name`)
	if e != nil {
		return e
	}
	type rec struct {
		n           cmNS
		state       string
		scheduleUID string
	}
	records := []rec{}
	for rows.Next() {
		var v rec
		if e = rows.Scan(&v.n.Name, &v.n.UID, &v.state, &v.scheduleUID); e != nil {
			rows.Close()
			return e
		}
		records = append(records, v)
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return e
	}
	nsNames := []string{}
	scheduleNames := []string{}
	pvNames := []string{}
	verified := map[string]cmNS{}
	claims := map[string]string{}
	var issues []error
	d, err := dynamic.NewForConfig(manualConfig)
	if err != nil {
		return err
	}
	verifySchedule := func(n cmNS, uid string) {
		if uid == "" {
			return
		}
		o, e := cmGetSchedule(ctx, d, cmScheduleReceipt{Name: n.Name + "-daily", UID: uid, Namespace: n.Name})
		if e != nil {
			issues = append(issues, e)
			return
		}
		if o != nil {
			scheduleNames = append(scheduleNames, n.Name+"-daily")
		}
	}
	for _, v := range records {
		n := v.n
		if !cmAllowedNamespace(n.Name) {
			issues = append(issues, fmt.Errorf("invalid DB namespace %s", n.Name))
			continue
		}
		live, err := kubeClient.CoreV1().Namespaces().Get(ctx, n.Name, metav1.GetOptions{})
		if apierrors.IsNotFound(err) && v.state == "deleting" {
			verifySchedule(n, v.scheduleUID)
			continue
		}
		if err != nil {
			if apierrors.IsNotFound(err) {
				issues = append(issues, fmt.Errorf("namespace missing: %s", n.Name))
				continue
			}
			return err
		}
		if string(live.UID) != n.UID || live.Labels["platform-client"] != "true" {
			issues = append(issues, fmt.Errorf("namespace identity mismatch: %s", n.Name))
			continue
		}
		nsNames = append(nsNames, n.Name)
		verifySchedule(n, v.scheduleUID)
		if v.state == "deleting" || live.DeletionTimestamp != nil || live.Status.Phase != "Active" {
			continue
		}
		if err = cmEnsureBindings(ctx, n); err != nil {
			issues = append(issues, err)
			continue
		}
		list, err := kubeClient.CoreV1().PersistentVolumeClaims(n.Name).List(ctx, metav1.ListOptions{})
		if err != nil {
			return err
		}
		verified[n.Name] = n
		for _, p := range list.Items {
			if p.Spec.VolumeName != "" && p.UID != "" {
				claims[n.Name+"/"+p.Name+"/"+string(p.UID)] = p.Spec.VolumeName
			}
		}
	}
	pvs, e := kubeClient.CoreV1().PersistentVolumes().List(ctx, metav1.ListOptions{})
	if e != nil {
		return e
	}
	for _, p := range pvs.Items {
		r := p.Spec.ClaimRef
		if r != nil && r.UID != "" && claims[r.Namespace+"/"+r.Name+"/"+string(r.UID)] == p.Name {
			if n, ok := verified[r.Namespace]; ok {
				if e = cmVerify(ctx, n, false); e != nil {
					return e
				}
				pvNames = append(pvNames, p.Name)
			}
		}
	}
	// Never remove grants just because discovery was incomplete. A future complete
	// discovery refresh adds new CRDs automatically.
	kinds, warn, e := cmDiscover()
	if e != nil || warn != "" || len(kinds) == 0 {
		issues = append(issues, fmt.Errorf("management discovery incomplete; existing resource rules retained: %v %s", e, warn))
	} else if e = cmUpdateClusterRules(ctx, cmResourcesRole, cmDiscoveredRules(kinds)); e != nil {
		issues = append(issues, e)
	}
	if e = cmUpdateClusterRules(ctx, cmNamespacesRole, cmExactRules("", "namespaces", nsNames)); e != nil {
		issues = append(issues, e)
	}
	if e = cmUpdateClusterRules(ctx, cmPVsRole, cmExactRules("", "persistentvolumes", pvNames)); e != nil {
		issues = append(issues, e)
	}
	if e = cmUpdateScheduleRules(ctx, cmExactRules("velero.io", "schedules", scheduleNames)); e != nil {
		issues = append(issues, e)
	}
	return errors.Join(issues...)
}

func cmRunRBACLoop(ctx context.Context) {
	if !cmAutoRBACEnabled() {
		return
	}
	ticker := time.NewTicker(60 * time.Second)
	defer ticker.Stop()
	for {
		c, stop := context.WithTimeout(ctx, 90*time.Second)
		e := cmReconcileRBAC(c)
		stop()
		if e != nil && ctx.Err() == nil {
			log.Printf("Client RBAC reconciliation: %v", e)
		}
		select {
		case <-ctx.Done():
			return
		case <-ticker.C:
		}
	}
}
