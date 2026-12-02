package main

import (
	"context"
	"encoding/json"
	"log"
	"os"
	"sync"
	"time"

	"k8s.io/apimachinery/pkg/api/meta"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/runtime"
)

var syncMu sync.Mutex

func runClusterSyncLoop() {
	interval := 5 * time.Minute
	if raw := os.Getenv("CLUSTER_SYNC_INTERVAL"); raw != "" {
		if parsed, err := time.ParseDuration(raw); err == nil && parsed >= time.Minute {
			interval = parsed
		}
	}
	for {
		ctx, cancel := context.WithTimeout(context.Background(), 4*time.Minute)
		if err := syncCluster(ctx); err != nil {
			log.Printf("Synchronizacja Kubernetes nie powiodla sie: %v", err)
		} else {
			log.Printf("Synchronizacja Kubernetes zakonczona")
		}
		cancel()
		time.Sleep(interval)
	}
}

func syncCluster(ctx context.Context) error {
	syncMu.Lock()
	defer syncMu.Unlock()
	started := time.Now().UTC()
	tx, err := clusterDB.BeginTx(ctx, nil)
	if err != nil {
		return err
	}
	defer tx.Rollback()

	namespaces, err := kubeClient.CoreV1().Namespaces().List(ctx, metav1.ListOptions{})
	if err != nil {
		return err
	}
	for _, ns := range namespaces.Items {
		labels, _ := json.Marshal(ns.Labels)
		_, err = tx.ExecContext(ctx, `INSERT INTO namespaces(name,status,labels,created_at,synced_at)
			VALUES($1,$2,$3::jsonb,$4,$5)
			ON CONFLICT(name) DO UPDATE SET status=EXCLUDED.status,labels=EXCLUDED.labels,created_at=EXCLUDED.created_at,synced_at=EXCLUDED.synced_at`,
			ns.Name, string(ns.Status.Phase), string(labels), ns.CreationTimestamp.Time, started)
		if err != nil {
			return err
		}
	}

	clusterName := os.Getenv("KUBERNETES_CLUSTER_NAME")
	if clusterName == "" {
		clusterName = "default"
	}

	// Zapisujemy obiekty jako JSONB. Pozwala to zachowac pelna specyfikacje
	// zasobow i obsluzyc takze rodzaje, ktore nie maja osobnych tabel.
	objects := []struct {
		kind string
		list func() ([]runtime.Object, error)
	}{
		{"Node", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().Nodes().List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"Pod", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().Pods("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"Service", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().Services("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"PersistentVolume", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().PersistentVolumes().List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"PersistentVolumeClaim", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().PersistentVolumeClaims("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"ConfigMap", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().ConfigMaps("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"ServiceAccount", func() ([]runtime.Object, error) {
			x, e := kubeClient.CoreV1().ServiceAccounts("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"Deployment", func() ([]runtime.Object, error) {
			x, e := kubeClient.AppsV1().Deployments("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"StatefulSet", func() ([]runtime.Object, error) {
			x, e := kubeClient.AppsV1().StatefulSets("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"DaemonSet", func() ([]runtime.Object, error) {
			x, e := kubeClient.AppsV1().DaemonSets("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"ReplicaSet", func() ([]runtime.Object, error) {
			x, e := kubeClient.AppsV1().ReplicaSets("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"Ingress", func() ([]runtime.Object, error) {
			x, e := kubeClient.NetworkingV1().Ingresses("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
		{"NetworkPolicy", func() ([]runtime.Object, error) {
			x, e := kubeClient.NetworkingV1().NetworkPolicies("").List(ctx, metav1.ListOptions{})
			if e != nil {
				return nil, e
			}
			out := make([]runtime.Object, 0, len(x.Items))
			for i := range x.Items {
				out = append(out, &x.Items[i])
			}
			return out, nil
		}},
	}

	for _, item := range objects {
		list, listErr := item.list()
		if listErr != nil {
			return listErr
		}
		for _, obj := range list {
			accessor, accessErr := meta.Accessor(obj)
			if accessErr != nil {
				return accessErr
			}
			data, marshalErr := json.Marshal(obj)
			if marshalErr != nil {
				return marshalErr
			}
			namespace := accessor.GetNamespace() // pusty lancuch dla zasobow klastrowych
			apiVersion := apiVersionForKind(item.kind)
			_, err = tx.ExecContext(ctx, `INSERT INTO resource_inventory(cluster_name,namespace_name,resource_kind,resource_name,api_version,uid,resource_version,object_data,synced_at)
				VALUES($1,$2,$3,$4,$5,$6,$7,$8::jsonb,$9)
				ON CONFLICT(cluster_name,resource_kind,namespace_name,resource_name) DO UPDATE SET api_version=EXCLUDED.api_version,uid=EXCLUDED.uid,resource_version=EXCLUDED.resource_version,object_data=EXCLUDED.object_data,synced_at=EXCLUDED.synced_at`,
				clusterName, namespace, item.kind, accessor.GetName(), apiVersion, string(accessor.GetUID()), accessor.GetResourceVersion(), string(data), started)
			if err != nil {
				return err
			}
		}
	}

	// Projekcja najczesciej uzywanych zasobow do tabel relacyjnych.
	// Pelny obiekt nadal pozostaje w resource_inventory jako zrodlo szczegolow.
	statements := []string{
		`INSERT INTO workloads(namespace_id,name,kind,desired_replicas,ready_replicas,labels,created_at,synced_at)
		 SELECT ns.id,ri.resource_name,ri.resource_kind,
		        NULLIF(ri.object_data #>> '{spec,replicas}','')::integer,
		        NULLIF(ri.object_data #>> '{status,readyReplicas}','')::integer,
		        COALESCE(ri.object_data #> '{metadata,labels}','{}'::jsonb),
		        NULLIF(ri.object_data #>> '{metadata,creationTimestamp}','')::timestamptz,$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind IN ('Deployment','StatefulSet','DaemonSet','ReplicaSet') AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,kind,name) DO UPDATE SET desired_replicas=EXCLUDED.desired_replicas,ready_replicas=EXCLUDED.ready_replicas,labels=EXCLUDED.labels,created_at=EXCLUDED.created_at,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO pods(namespace_id,name,status,node_name,pod_ip,created_at,synced_at)
		 SELECT ns.id,ri.resource_name,ri.object_data #>> '{status,phase}',ri.object_data #>> '{spec,nodeName}',
		        NULLIF(ri.object_data #>> '{status,podIP}','')::inet,
		        NULLIF(ri.object_data #>> '{metadata,creationTimestamp}','')::timestamptz,$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='Pod' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET status=EXCLUDED.status,node_name=EXCLUDED.node_name,pod_ip=EXCLUDED.pod_ip,created_at=EXCLUDED.created_at,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO containers(pod_id,name,image,ready,restart_count,state)
		 SELECT p.id,c->>'name',c->>'image',COALESCE((SELECT (s->>'ready')::boolean FROM jsonb_array_elements(COALESCE(ri.object_data #> '{status,containerStatuses}','[]'::jsonb)) s WHERE s->>'name'=c->>'name' LIMIT 1),false),
		        COALESCE((SELECT (s->>'restartCount')::integer FROM jsonb_array_elements(COALESCE(ri.object_data #> '{status,containerStatuses}','[]'::jsonb)) s WHERE s->>'name'=c->>'name' LIMIT 1),0),
		        COALESCE((SELECT s->'state' FROM jsonb_array_elements(COALESCE(ri.object_data #> '{status,containerStatuses}','[]'::jsonb)) s WHERE s->>'name'=c->>'name' LIMIT 1),'{}'::jsonb)
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name JOIN pods p ON p.namespace_id=ns.id AND p.name=ri.resource_name
		 CROSS JOIN LATERAL jsonb_array_elements(COALESCE(ri.object_data #> '{spec,containers}','[]'::jsonb)) c
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='Pod' AND ri.synced_at=$1
		 ON CONFLICT(pod_id,name) DO UPDATE SET image=EXCLUDED.image,ready=EXCLUDED.ready,restart_count=EXCLUDED.restart_count,state=EXCLUDED.state`,
		`INSERT INTO services(namespace_id,name,service_type,cluster_ip,selector,ports,synced_at)
		 SELECT ns.id,ri.resource_name,ri.object_data #>> '{spec,type}',NULLIF(NULLIF(ri.object_data #>> '{spec,clusterIP}','None'),'')::inet,
		        COALESCE(ri.object_data #> '{spec,selector}','{}'::jsonb),COALESCE(ri.object_data #> '{spec,ports}','[]'::jsonb),$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='Service' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET service_type=EXCLUDED.service_type,cluster_ip=EXCLUDED.cluster_ip,selector=EXCLUDED.selector,ports=EXCLUDED.ports,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO ingresses(namespace_id,name,ingress_class,rules,synced_at)
		 SELECT ns.id,ri.resource_name,ri.object_data #>> '{spec,ingressClassName}',COALESCE(ri.object_data #> '{spec,rules}','[]'::jsonb),$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='Ingress' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET ingress_class=EXCLUDED.ingress_class,rules=EXCLUDED.rules,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO persistent_volumes(name,capacity,access_modes,reclaim_policy,storage_class,status,claim_name,synced_at)
		 SELECT ri.resource_name,ri.object_data #>> '{spec,capacity,storage}',COALESCE(ri.object_data #> '{spec,accessModes}','[]'::jsonb),
		        ri.object_data #>> '{spec,persistentVolumeReclaimPolicy}',ri.object_data #>> '{spec,storageClassName}',
		        ri.object_data #>> '{status,phase}',ri.object_data #>> '{spec,claimRef,name}',$1
		 FROM resource_inventory ri WHERE ri.cluster_name=$2 AND ri.resource_kind='PersistentVolume' AND ri.synced_at=$1
		 ON CONFLICT(name) DO UPDATE SET capacity=EXCLUDED.capacity,access_modes=EXCLUDED.access_modes,reclaim_policy=EXCLUDED.reclaim_policy,storage_class=EXCLUDED.storage_class,status=EXCLUDED.status,claim_name=EXCLUDED.claim_name,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO persistent_volume_claims(namespace_id,name,status,volume_name,requested_storage,storage_class,access_modes,synced_at)
		 SELECT ns.id,ri.resource_name,ri.object_data #>> '{status,phase}',ri.object_data #>> '{spec,volumeName}',ri.object_data #>> '{spec,resources,requests,storage}',
		        ri.object_data #>> '{spec,storageClassName}',COALESCE(ri.object_data #> '{spec,accessModes}','[]'::jsonb),$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='PersistentVolumeClaim' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET status=EXCLUDED.status,volume_name=EXCLUDED.volume_name,requested_storage=EXCLUDED.requested_storage,storage_class=EXCLUDED.storage_class,access_modes=EXCLUDED.access_modes,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO config_maps(namespace_id,name,data,synced_at)
		 SELECT ns.id,ri.resource_name,COALESCE(ri.object_data->'data','{}'::jsonb),$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='ConfigMap' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET data=EXCLUDED.data,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO service_accounts(namespace_id,name,automount_token,synced_at)
		 SELECT ns.id,ri.resource_name,NULLIF(ri.object_data #>> '{automountServiceAccountToken}','')::boolean,$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='ServiceAccount' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET automount_token=EXCLUDED.automount_token,synced_at=EXCLUDED.synced_at`,
		`INSERT INTO network_policies(namespace_id,name,pod_selector,policy_types,ingress_rules,egress_rules,synced_at)
		 SELECT ns.id,ri.resource_name,COALESCE(ri.object_data #> '{spec,podSelector}','{}'::jsonb),COALESCE(ri.object_data #> '{spec,policyTypes}','[]'::jsonb),
		        COALESCE(ri.object_data #> '{spec,ingress}','[]'::jsonb),COALESCE(ri.object_data #> '{spec,egress}','[]'::jsonb),$1
		 FROM resource_inventory ri JOIN namespaces ns ON ns.name=ri.namespace_name
		 WHERE ri.cluster_name=$2 AND ri.resource_kind='NetworkPolicy' AND ri.synced_at=$1
		 ON CONFLICT(namespace_id,name) DO UPDATE SET pod_selector=EXCLUDED.pod_selector,policy_types=EXCLUDED.policy_types,ingress_rules=EXCLUDED.ingress_rules,egress_rules=EXCLUDED.egress_rules,synced_at=EXCLUDED.synced_at`,
	}
	if _, err = tx.ExecContext(ctx, `DELETE FROM containers`); err != nil {
		return err
	}
	for _, statement := range statements {
		if _, err = tx.ExecContext(ctx, statement, started, clusterName); err != nil {
			return err
		}
	}

	// Usuwamy stare rekordy z tabel projekcyjnych. Tabele inventory i namespaces
	// sa czyszczone ponizej, po zakonczonym pelnym odczycie klastra.
	for _, table := range []string{"pods", "workloads", "services", "ingresses", "persistent_volume_claims", "persistent_volumes", "config_maps", "service_accounts", "network_policies"} {
		if _, err = tx.ExecContext(ctx, "DELETE FROM "+table+" WHERE synced_at < $1", started); err != nil {
			return err
		}
	}

	// Usuwamy z inwentaryzacji obiekty, ktorych nie bylo w pelnym przebiegu.
	_, err = tx.ExecContext(ctx, `DELETE FROM resource_inventory WHERE cluster_name=$1 AND synced_at < $2`, clusterName, started)
	if err != nil {
		return err
	}
	_, err = tx.ExecContext(ctx, `DELETE FROM namespaces WHERE synced_at < $1`, started)
	if err != nil {
		return err
	}
	if err = tx.Commit(); err != nil {
		return err
	}
	return nil
}

func apiVersionForKind(kind string) string {
	switch kind {
	case "Deployment", "StatefulSet", "DaemonSet", "ReplicaSet":
		return "apps/v1"
	case "Ingress", "NetworkPolicy":
		return "networking.k8s.io/v1"
	default:
		return "v1"
	}
}
