package main

import (
	"context"
	"database/sql"
	"fmt"
	apierrors "k8s.io/apimachinery/pkg/api/errors"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/apis/meta/v1/unstructured"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/dynamic"
	"time"
)

// ProvisionPlan is constructed by the authenticated API from persisted client data.
// This initial implementation supports one namespace and one optional chart.
type ProvisionPlan struct {
	ClientID, JobID, NamespaceID, HelmReleaseID int64
	Params                                      ClientTemplateParams
	Helm                                        *PreparedHelm
	Backends                                    []HelmBackendCandidate
}

type ClientProvisioner struct {
	DB   *sql.DB
	Kube *ProvisioningKube
	// Must return a restricted, namespace-scoped deployment identity, not admin credentials.
	HelmClient func(context.Context, string, types.UID) (dynamic.Interface, error)
	// Must configure Gateway, certificate, route and rate policy and verify readiness.
	Publish func(context.Context, ProvisionPlan, types.UID) error
}

// Run claims an existing pending job. Interrupted jobs require reconciliation;
// never reset a running/failed job to pending automatically.
func (p *ClientProvisioner) Run(ctx context.Context, plan ProvisionPlan) (err error) {
	if p.DB == nil || p.Kube == nil || p.Publish == nil || (plan.Helm != nil && p.HelmClient == nil) {
		return fmt.Errorf("provisioner not configured")
	}
	if err = validateProvisionPlan(plan); err != nil {
		return err
	}
	if plan.Helm != nil {
		if err = ValidateHelmObjects(plan.Helm.Objects, plan.Params.Namespace); err != nil {
			return err
		}
	}
	tx, e := p.DB.BeginTx(ctx, nil)
	if e != nil {
		return e
	}
	defer tx.Rollback()
	var id int64
	e = tx.QueryRowContext(ctx, `UPDATE client_provisioning_jobs SET status='running',current_step='namespace',attempt_count=attempt_count+1,started_at=now(),updated_at=now() WHERE id=$1 AND client_id=$2 AND status='pending' RETURNING id`, plan.JobID, plan.ClientID).Scan(&id)
	if e != nil {
		return e
	}
	var ns string
	e = tx.QueryRowContext(ctx, `SELECT namespace_name FROM client_namespaces WHERE id=$1 AND client_id=$2 AND kubernetes_uid IS NULL FOR UPDATE`, plan.NamespaceID, plan.ClientID).Scan(&ns)
	if e != nil {
		return e
	}
	if ns != plan.Params.Namespace {
		return fmt.Errorf("namespace mismatch")
	}
	if plan.Helm != nil {
		var rid int64
		e = tx.QueryRowContext(ctx, `SELECT id FROM client_helm_releases WHERE id=$1 AND client_id=$2 AND namespace_id=$3 FOR UPDATE`, plan.HelmReleaseID, plan.ClientID, plan.NamespaceID).Scan(&rid)
		if e != nil {
			return e
		}
	}
	r, e := tx.ExecContext(ctx, `UPDATE clients SET provisioning_status='provisioning',updated_at=now() WHERE id=$1 AND provisioning_status='pending'`, plan.ClientID)
	if e != nil {
		return e
	}
	n, e := r.RowsAffected()
	if e != nil || n != 1 {
		return fmt.Errorf("client not pending")
	}
	if e = tx.Commit(); e != nil {
		return e
	}
	step := "namespace"
	defer func() {
		if err != nil {
			c, cancel := context.WithTimeout(context.Background(), 10*time.Second)
			defer cancel()
			if e := p.finish(c, plan, false, step); e != nil {
				err = fmt.Errorf("provisioning failed at %s; status persistence also failed: %w", step, e)
			}
		}
	}()
	advance := func(s string) error {
		step = s
		_, e := p.DB.ExecContext(ctx, `UPDATE client_provisioning_jobs SET current_step=$2,updated_at=now() WHERE id=$1 AND status='running'`, plan.JobID, s)
		return e
	}
	create := func(name string) error {
		objs, e := RenderClientTemplate(name, plan.Params)
		if e != nil {
			return e
		}
		for _, o := range objs {
			if _, e = p.Kube.CreatePlatformObject(ctx, o, ns, true); e != nil {
				return e
			}
			created, e := p.Kube.CreatePlatformObject(ctx, o, ns, false)
			if e != nil {
				return e
			}
			if e = p.receipt(ctx, plan.JobID, created); e != nil {
				return e
			}
			if created.GetKind() == "Namespace" {
				_, e = p.DB.ExecContext(ctx, `UPDATE client_namespaces SET kubernetes_uid=$2 WHERE id=$1 AND client_id=$3`, plan.NamespaceID, string(created.GetUID()), plan.ClientID)
				if e != nil {
					return e
				}
			}
		}
		return nil
	}
	if err = p.Kube.NamespaceAvailable(ctx, ns); err != nil {
		return err
	}
	if err = create("client-namespace.yaml"); err != nil {
		return err
	}
	var uidString string
	if err = p.DB.QueryRowContext(ctx, `SELECT kubernetes_uid FROM client_namespaces WHERE id=$1 AND client_id=$2`, plan.NamespaceID, plan.ClientID).Scan(&uidString); err != nil {
		return err
	}
	uid := types.UID(uidString)
	if err = advance("isolation"); err != nil {
		return err
	}
	for _, name := range []string{"client-networkpolicy.yaml", "client-limits-quota.yaml"} {
		if err = create(name); err != nil {
			return err
		}
	}
	if err = advance("client_rbac"); err != nil {
		return err
	}
	if err = p.verifyNamespace(ctx, ns, uid); err != nil {
		return err
	}
	if err = create("client-rbac.yaml"); err != nil {
		return err
	}
	if cmAutoRBACEnabled() {
		if err = advance("management_rbac"); err != nil {
			return err
		}
		if err = cmEnsureBindings(ctx, cmNS{Name: ns, UID: string(uid)}); err != nil {
			return err
		}
	}
	if err = advance("service_account"); err != nil {
		return err
	}
	wait, cancel := context.WithTimeout(ctx, 30*time.Second)
	defer cancel()
	for {
		err = p.Kube.DisableDefaultToken(wait, ns, uid)
		if err == nil {
			break
		}
		if !apierrors.IsNotFound(err) {
			return err
		}
		select {
		case <-wait.Done():
			return wait.Err()
		case <-time.After(time.Second):
		}
	}
	if err = advance("application"); err != nil {
		return err
	}
	if plan.Helm != nil {
		var client dynamic.Interface
		client, err = p.HelmClient(ctx, ns, uid)
		if err != nil {
			return err
		}
		var receipts []CreatedHelmObject
		receipts, err = DeployPreparedHelm(ctx, client, plan.Helm, ns, uid, p.verifyNamespace)
		for _, o := range receipts {
			c, stop := context.WithTimeout(context.Background(), 10*time.Second)
			_, e = p.DB.ExecContext(c, `INSERT INTO client_provisioning_objects(job_id,api_version,kind,namespace_name,object_name,object_uid) VALUES($1,$2,$3,$4,$5,$6)`, plan.JobID, o.Resource.GroupVersion().String(), o.Resource.Resource, ns, o.Name, string(o.UID))
			stop()
			if e != nil {
				return e
			}
		}
		if err != nil {
			return err
		}
		_, err = p.DB.ExecContext(ctx, `UPDATE client_helm_releases SET chart_sha256=$2,deployment_status='deployed' WHERE id=$1 AND client_id=$3`, plan.HelmReleaseID, plan.Helm.ChartSHA256, plan.ClientID)
		if err != nil {
			return err
		}
	}
	// Empty environments do not need a Service. Only selected container ports
	// without an existing Service get a platform-generated ClusterIP.
	for _, backend := range plan.Backends {
		if backend.Source != "container" {
			continue
		}
		if err = p.verifyNamespace(ctx, ns, uid); err != nil {
			return err
		}
		obj, e := generatedBackendService(ns, backend)
		if e != nil {
			return e
		}
		if _, e = p.Kube.CreatePlatformObject(ctx, obj, ns, true); e != nil {
			return e
		}
		created, e := p.Kube.CreatePlatformObject(ctx, obj, ns, false)
		if e != nil {
			return e
		}
		if e = p.receipt(ctx, plan.JobID, created); e != nil {
			return e
		}
	}
	if err = advance("backup"); err != nil {
		return err
	}
	if err = create("client-backup-schedule.yaml"); err != nil {
		return err
	}
	if err = advance("certificate_and_gateway"); err != nil {
		return err
	}
	if err = p.Publish(ctx, plan, uid); err != nil {
		return err
	}
	step = "finish"
	return p.finish(ctx, plan, true, step)
}

func (p *ClientProvisioner) receipt(ctx context.Context, job int64, o *unstructured.Unstructured) error {
	_, e := p.DB.ExecContext(ctx, `INSERT INTO client_provisioning_objects(job_id,api_version,kind,namespace_name,object_name,object_uid) VALUES($1,$2,$3,$4,$5,$6)`, job, o.GetAPIVersion(), o.GetKind(), o.GetNamespace(), o.GetName(), string(o.GetUID()))
	return e
}
func (p *ClientProvisioner) finish(ctx context.Context, plan ProvisionPlan, success bool, step string) error {
	tx, e := p.DB.BeginTx(ctx, nil)
	if e != nil {
		return e
	}
	defer tx.Rollback()
	job, client := "failed", "failed"
	var code any = "provisioning_failed"
	if success {
		job, client, code = "succeeded", "active", nil
	}
	r, e := tx.ExecContext(ctx, `UPDATE client_provisioning_jobs SET status=$2,current_step=$3,error_code=$4,finished_at=now(),updated_at=now() WHERE id=$1 AND client_id=$5 AND status='running'`, plan.JobID, job, step, code, plan.ClientID)
	if e != nil {
		return e
	}
	n, e := r.RowsAffected()
	if e != nil || n != 1 {
		return fmt.Errorf("job state changed")
	}
	_, e = tx.ExecContext(ctx, `UPDATE clients SET provisioning_status=$2,updated_at=now() WHERE id=$1 AND provisioning_status='provisioning'`, plan.ClientID, client)
	if e != nil {
		return e
	}
	return tx.Commit()
}

// Keep the namespace UID check available to the Gateway module.
func (p *ClientProvisioner) verifyNamespace(ctx context.Context, ns string, uid types.UID) error {
	o, e := p.Kube.dynamic.Resource(namespaceGVR()).Get(ctx, ns, metav1.GetOptions{})
	if e != nil {
		return e
	}
	if uid == "" || o.GetUID() != uid || o.GetDeletionTimestamp() != nil {
		return fmt.Errorf("namespace identity changed")
	}
	return nil
}
