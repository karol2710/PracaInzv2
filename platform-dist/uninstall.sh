#!/usr/bin/env bash
# Destructive, dedicated platform clusters only. Dry run by default.
set -Eeuo pipefail
trap 'rc=$?; echo "UNINSTALL ERROR: line $LINENO, exit code $rc: $BASH_COMMAND" >&2' ERR
umask 077
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
MODE=''; EXEC=false; LOCAL_ONLY=false; CONF=''
usage(){ cat <<'HELP'
Usage:
  sudo ./uninstall.sh --full [--config OLD-platform.conf] [--execute]
  sudo ./uninstall.sh --platform-only [--config OLD-platform.conf] [--execute]
  sudo ./uninstall.sh --full --local-only [--execute]
Without --execute only show the target and plan. Interactive confirmation required.
--full: uninstall RKE2 on all listed nodes, delete default Longhorn data and local installer state.
--platform-only: remove platform and clients from a DEDICATED live cluster, keep RKE2.
--local-only: offline recovery; run separately on every worker then every server.
Host database backup directory is preserved. Never run on a shared cluster.
HELP
}
die(){ echo "ERROR: $*" >&2; exit 1; }
while (($#)); do case "$1" in
 --full|--platform-only) [[ -z $MODE ]] || die 'Select one mode'; MODE=${1#--};;
 --execute) EXEC=true;; --local-only) LOCAL_ONLY=true;;
 --config) shift; (($#)) || die 'Missing config file'; CONF=$1;;
 -h|--help) usage; exit 0;; *) die "Unknown option: $1";; esac; shift; done
[[ -n $MODE ]] || { usage; exit 2; }
[[ $LOCAL_ONLY == false || $MODE == full ]] || die '--local-only is for --full only.'
[[ $EXEC == false || $EUID == 0 ]] || die 'Run with sudo.'
if [[ $LOCAL_ONLY == false ]]; then
 CONF=${CONF:-$ROOT/platform.conf}; [[ -r $CONF ]] || die "Missing configuration: $CONF"
 # Only source a trusted copy of the ORIGINAL installation configuration.
 set -a; source "$CONF"; set +a
 export KUBECONFIG=${KUBECONFIG:-/etc/rancher/rke2/rke2.yaml}
fi
export PATH="/var/lib/rancher/rke2/bin:/usr/local/bin:$PATH"
PLATFORM_ROOT=false
if [[ -f $ROOT/install.sh && -f $ROOT/manifests/render.py && -f $ROOT/platform.conf ]]; then PLATFORM_ROOT=true; fi
[[ $MODE != platform-only || $PLATFORM_ROOT == true ]] || die 'Platform-only requires the complete platform-dist package.'
if [[ $EXEC == true ]]; then
 if [[ $PLATFORM_ROOT == true ]]; then mkdir -p state; exec 9>state/install.lock; else exec 9>/run/lock/platform-uninstall.lock; fi
 flock -n 9 || die 'Installer or cleanup already running.'
fi
stop_db_timer(){
 if command -v systemctl >/dev/null; then
  if systemctl cat platform-postgres-backup.timer >/dev/null 2>&1; then systemctl disable --now platform-postgres-backup.timer; fi
  if systemctl cat platform-postgres-backup.service >/dev/null 2>&1; then systemctl stop platform-postgres-backup.service; fi
  rm -f /etc/systemd/system/platform-postgres-backup.{timer,service}
  systemctl daemon-reload
 fi
 rm -f /usr/local/sbin/platform-postgres-backup /etc/platform/postgres-backup.conf
}
clear_local_state(){
 # Remove only fixed, installer-owned paths. Do not remove source tree or host backups.
 if [[ $PLATFORM_ROOT == true ]]; then
  rm -rf -- "$ROOT/state" "$ROOT/desktop/site" "$ROOT/rendered-preview"
 else
  echo "Standalone mode: not deleting local project directories. Remove only the old platform-dist/state and desktop/site manually if applicable."
 fi
}
# Run unchanged on each host; no wildcard cleanup of unrelated services/disks.
node_reset(){
 set -Eeuo pipefail
 local expected=$1 path='' f
 [[ $(hostname) == "$expected" ]] || { echo "Host identity mismatch: $(hostname) != $expected" >&2; return 1; }
 [[ $EUID == 0 ]] || { echo 'Root required on this node' >&2; return 1; }
 if command -v systemctl >/dev/null; then
  if systemctl cat platform-postgres-backup.timer >/dev/null 2>&1; then systemctl disable --now platform-postgres-backup.timer; fi
  if systemctl cat platform-postgres-backup.service >/dev/null 2>&1; then systemctl stop platform-postgres-backup.service; fi
  rm -f /etc/systemd/system/platform-postgres-backup.{timer,service}
  systemctl daemon-reload
 fi
 rm -f /usr/local/sbin/platform-postgres-backup /etc/platform/postgres-backup.conf
 for f in /usr/local/bin/rke2-uninstall.sh /usr/bin/rke2-uninstall.sh /opt/rke2/bin/rke2-uninstall.sh; do
  if [[ -x $f ]]; then path=$f; break; fi
 done
 if [[ -n $path ]]; then
  echo "[$expected] $path"; "$path"
 elif systemctl is-active --quiet rke2-server || systemctl is-active --quiet rke2-agent || [[ -d /var/lib/rancher/rke2 || -e /etc/rancher/rke2/config.yaml ]]; then
  echo "[$expected] RKE2 remnants but no official uninstall script. Refusing manual broad removal." >&2; return 1
 fi
 if [[ -d /var/lib/longhorn ]]; then
  [[ ! -L /var/lib/longhorn ]] || { echo 'Longhorn data directory is a symlink; inspect manually.' >&2; return 1; }
  command -v findmnt >/dev/null || { echo "findmnt required" >&2; return 1; }
  local mounts; mounts=$(findmnt -rn -o TARGET) || return 1
  if grep -Eq '^/var/lib/longhorn(/|$)' <<< "$mounts"; then
   echo 'Active mount in /var/lib/longhorn; detach/unmount safely before retrying.' >&2; return 1
  fi
  rm -rf --one-file-system -- /var/lib/longhorn
 fi
 if [[ -f /etc/apparmor.d/platform-containerd-fixed ]]; then
  if [[ -r /sys/kernel/security/apparmor/profiles ]] && grep -q '^platform-containerd-fixed ' /sys/kernel/security/apparmor/profiles; then
   apparmor_parser -R /etc/apparmor.d/platform-containerd-fixed
  fi
  rm -f /etc/apparmor.d/platform-containerd-fixed
 fi
 rm -f /etc/modules-load.d/platform-longhorn.conf
 echo "[$expected] reset done (host backup directories retained)."
}
confirm(){
 local token=$1 answer
 echo 'DESTRUCTIVE: deletes all platform client namespaces, DBs, PVCs and local S3 backups.' >&2
 echo 'Keep verified backups outside the cluster. Host PostgreSQL dumps will not be deleted.' >&2
 [[ $EXEC == true ]] || { echo 'DRY RUN: no modifications. Add --execute to perform the plan.'; exit 0; }
 read -r -p "Type exactly '$token': " answer
 [[ $answer == "$token" ]] || die 'Cancelled.'
}
if [[ $LOCAL_ONLY == true ]]; then
 host=$(hostname); printf 'OFFLINE local RKE2 and Longhorn reset on %s\n' "$host"
 confirm "Delete $host"
 node_reset "$host"
 clear_local_state
 exit 0
fi
command -v kubectl >/dev/null || die 'kubectl unavailable; use --full --local-only on each node if the cluster is broken.'
[[ -r $KUBECONFIG ]] || die 'No readable RKE2 kubeconfig.'
# Avoid deleting resources in a cluster different from the one used by the installer.
uid=$(kubectl get ns kube-system -o jsonpath='{.metadata.uid}')
[[ -n $uid ]] || die 'Cannot identify cluster.'
if [[ -f state/identity ]]; then
 read -r old_uid _ < state/identity
 [[ $old_uid == "$uid" ]] || die 'Local state belongs to another cluster.'
fi
kubectl get nodes -o wide
printf 'Mode: %s\nCluster UID: %s\nKubeconfig: %s\n' "$MODE" "$uid" "$KUBECONFIG"
if [[ $MODE == platform-only ]]; then
 [[ -n $(kubectl -n kube-system get cm platform-installation --ignore-not-found -o name) ]] || die 'Missing platform-installation marker. Use full reset only if this is your dedicated cluster.'
 command -v helm >/dev/null || die 'Helm required.'
 command -v python3 >/dev/null || die 'Python required.'
 python3 -c 'import yaml' || die 'PyYAML required.'
fi
# Determine all node identities and roles before destructive execution.
# Full mode never assumes that the new default configuration lists the old cluster's workers.
declare -A TARGET=() ROLE=()
if [[ $MODE == full ]]; then
 readarray -t node_rows < <(kubectl get nodes -o json | python3 -c 'import json,sys
for n in json.load(sys.stdin)["items"]:
 l=n["metadata"].get("labels",{}); print(n["metadata"]["name"],"server" if any(x in l for x in ("node-role.kubernetes.io/control-plane","node-role.kubernetes.io/master","node-role.kubernetes.io/etcd")) else "worker")')
 ((${#node_rows[@]})) || die 'No cluster nodes found.'
 for row in "${node_rows[@]}"; do read -r node role <<< "$row"; ROLE[$node]=$role; done
 for target in ${NODE_SSH_TARGETS:-}; do
  if [[ $target == local ]]; then node=$(hostname)
  else [[ $target =~ ^[a-zA-Z0-9_][a-zA-Z0-9_.@:-]*$ ]] || die 'Invalid SSH target'; node=$(ssh -o BatchMode=yes -o ConnectTimeout=10 -- "$target" 'if [ "$(id -u)" -ne 0 ]; then sudo -n true || exit 1; fi; hostname'); fi
  [[ -n ${ROLE[$node]:-} && -z ${TARGET[$node]:-} ]] || die "Unknown or duplicate node $node ($target)"
  TARGET[$node]=$target
 done
 [[ ${#TARGET[@]} == ${#ROLE[@]} ]] || die 'NODE_SSH_TARGETS from the old installation must cover every node. No cleanup performed.'
 for node in "${!ROLE[@]}"; do printf '%s -> %s (%s)\n' "$node" "${TARGET[$node]}" "${ROLE[$node]}"; done
fi
# Validate tenant namespaces before deletion; never accept protected namespace labels.
list_clients(){ kubectl get ns -l platform-client=true -o json | python3 -c 'import json,re,sys
for n in json.load(sys.stdin)["items"]:
 s=n["metadata"]["name"]
 if not re.fullmatch(r"[a-z0-9]([a-z0-9-]*[a-z0-9])?",s) or s.startswith(("kube-","rke2-")) or s in {"default","admin-api","velero","seaweedfs","cert-manager","envoy-gateway-system","longhorn-system","metallb-system"}: raise SystemExit("Protected namespace labelled as client: "+s)
 print(s)'; }
clients=$(list_clients) || die 'Cannot verify client namespaces.'
printf 'Client namespaces:\n%s\n' "$clients"
confirm "Delete $(hostname)"
stop_db_timer
k(){ kubectl "$@"; }
ns_exists(){ [[ -n $(k get ns "$1" --ignore-not-found -o name) ]]; }
# Remove client workloads and storage while all their controllers still exist.
quiesce(){
 if ns_exists admin-api && [[ -n $(k -n admin-api get deployment admin-api-deployment --ignore-not-found -o name) ]]; then k -n admin-api scale deployment/admin-api-deployment --replicas=0; fi
 if ns_exists velero && k get crd schedules.velero.io --ignore-not-found -o name | grep -q .; then
  k -n velero delete schedules.velero.io --all --timeout=120s
 fi
 for ns in $clients; do k delete ns "$ns" --ignore-not-found --timeout=600s; done
 # Delete dedicated administrative/backup workloads but not Velero's controllers yet.
 for ns in admin-api seaweedfs; do k delete ns "$ns" --ignore-not-found --timeout=600s; done
}
if [[ $MODE == full ]]; then
 # Best-effort clean detach while API still works. If it fails, stop and give the explicit offline recovery route.
 trap 'echo "Clean reset interrupted. Inspect cluster/volume state. For irrecoverable cluster use --full --local-only on EACH node." >&2' ERR
 quiesce
 # Prefer all workers and then remote servers, local server last.
 for role in worker server; do
  for node in "${!ROLE[@]}"; do
   [[ ${ROLE[$node]} == "$role" && ${TARGET[$node]} != local ]] || continue
   { declare -f node_reset; printf 'node_reset %q\n' "$node"; } | ssh -o BatchMode=yes -o ConnectTimeout=10 -- "${TARGET[$node]}" 'if [ "$(id -u)" -eq 0 ]; then exec bash -s; else exec sudo -n bash -s; fi'
  done
 done
 for node in "${!ROLE[@]}"; do [[ ${TARGET[$node]} != local ]] || node_reset "$node"; done
 clear_local_state
 echo 'All listed hosts reset. Reinstall RKE2 before install.sh. Host PostgreSQL backups preserved.'
 exit 0
fi
# Platform-only mode: retain RKE2's bundled controllers and CRDs.
# Remove Helm releases before namespaces (release secrets are required by Helm).
# SeaweedFS Helm release is removed separately below, so quiesce it WITHOUT deleting its namespace yet.
if ns_exists admin-api && [[ -n $(k -n admin-api get deployment admin-api-deployment --ignore-not-found -o name) ]]; then k -n admin-api scale deployment/admin-api-deployment --replicas=0; fi
if ns_exists velero && k get crd schedules.velero.io --ignore-not-found -o name | grep -q .; then k -n velero delete schedules.velero.io --all --timeout=120s; fi
for ns in $clients; do k delete ns "$ns" --ignore-not-found --timeout=600s; done
# Exact release/namespace pairs from install.sh. No broad Helm uninstall.
unhelm(){
 local release=$1 ns=$2 releases
 ns_exists "$ns" || return 0
 releases=$(helm list --all -n "$ns" -o json)
 if python3 -c 'import json,sys;sys.exit(0 if any(x["name"]==sys.argv[1] for x in json.load(sys.stdin)) else 1)' "$release" <<< "$releases"; then
  helm uninstall "$release" -n "$ns" --wait --timeout 15m
 fi
}
# Remove backup workloads while their Longhorn storage is still available.
k delete ns admin-api --ignore-not-found --timeout=600s
if ns_exists velero; then k delete ns velero --ignore-not-found --timeout=600s; fi
unhelm seaweedfs seaweedfs
k delete ns seaweedfs --ignore-not-found --timeout=600s
# Stop if there is another Longhorn consumer; never delete arbitrary PVs.
for attempt in {1..60}; do
 if k get pv -o json | python3 -c 'import json,sys; p=[v["metadata"]["name"] for v in json.load(sys.stdin)["items"] if v.get("spec",{}).get("storageClassName")=="platform-storageclass" or v.get("spec",{}).get("csi",{}).get("driver")=="driver.longhorn.io"]; print("Remaining Longhorn PVs:",p);sys.exit(bool(p))'; then break; fi
 [[ $attempt -lt 60 ]] || die 'Longhorn PVs remain; investigate before uninstalling storage.'
 sleep 5
done
# Longhorn official deletion confirmation + uninstall hook.
if ns_exists longhorn-system; then
 if [[ -n $(k -n longhorn-system get settings.longhorn.io deleting-confirmation-flag --ignore-not-found -o name) ]]; then
  k -n longhorn-system patch settings.longhorn.io deleting-confirmation-flag --type=merge -p '{"value":"true"}'
 fi
 unhelm longhorn longhorn-system
fi
# Delete platform's own Gateway resources before removing controllers, not shared Gateway API CRDs.
if ns_exists envoy-gateway-system && [[ -n $(k get crd gateways.gateway.networking.k8s.io --ignore-not-found -o name) ]]; then
 k -n envoy-gateway-system delete gateway platform-gateway admin-gateway --ignore-not-found --timeout=300s
fi
if [[ -n $(k get crd gatewayclasses.gateway.networking.k8s.io --ignore-not-found -o name) ]]; then k delete gatewayclass platform-envoy --ignore-not-found --timeout=300s; fi
for issuer in local-ca-issuer local-selfsigned letsencrypt-prod letsencrypt-staging; do
 if [[ -n $(k get crd clusterissuers.cert-manager.io --ignore-not-found -o name) ]]; then k delete clusterissuer "$issuer" --ignore-not-found --timeout=180s; fi
done
unhelm eg envoy-gateway-system
unhelm cert-manager cert-manager
unhelm metallb metallb-system
# VPA was installed by the upstream VPA scripts, not Helm.
if [[ -n $(k get crd verticalpodautoscalers.autoscaling.k8s.io --ignore-not-found -o name) ]]; then
 vpa="$ROOT/state/autoscaler/vertical-pod-autoscaler"
 if [[ ! -f $vpa/hack/vpa-down.sh ]]; then
  command -v git >/dev/null || die 'Need git or original VPA source cache.'
  mkdir -p "$ROOT/state"
  [[ -d "$ROOT/state/vpa-cleanup/.git" ]] || git clone --depth 1 --branch "vertical-pod-autoscaler-${VPA_VERSION:?}" https://github.com/kubernetes/autoscaler.git "$ROOT/state/vpa-cleanup"
  vpa="$ROOT/state/vpa-cleanup/vertical-pod-autoscaler"
 fi
 vpa_rc=0
 (cd "$vpa"; TAG="$VPA_VERSION" bash hack/vpa-down.sh) || vpa_rc=$?

 echo "VPA uninstall exit code: $vpa_rc"

 remaining=$(kubectl -n kube-system get deployment \
    vpa-admission-controller \
    vpa-recommender \
    vpa-updater \
    --ignore-not-found -o name)

 if [[ -n "$remaining" ]]; then
    die "VPA deployments remain: $remaining"
 fi

 remaining=$(kubectl get crd \
    verticalpodautoscalers.autoscaling.k8s.io \
    verticalpodautoscalercheckpoints.autoscaling.k8s.io \
    --ignore-not-found -o name)

 if [[ -n "$remaining" ]]; then
     die "VPA CRDs remain: $remaining"
 fi

 remaining=$(kubectl get mutatingwebhookconfiguration \
    vpa-webhook-config --ignore-not-found -o name)

 if [[ -n "$remaining" ]]; then
     die "VPA webhook remains: $remaining"
 fi

 echo "VPA removal verified."
fi
for ns in longhorn-system envoy-gateway-system cert-manager metallb-system; do k delete ns "$ns" --ignore-not-found --timeout=600s; done
# Platform policies, roles, bindings: exact names from supplied manifest files.
python3 - "$ROOT" <<'PY' | while read -r kind name; do kubectl delete "$kind" "$name" --ignore-not-found --timeout=180s; done
import pathlib,sys,yaml
p=pathlib.Path(sys.argv[1])/'manifests'; items=set()
for f in ('stage71-rbac-guardrails.yaml','stage71-rbac-permissions.yaml','provisioner.yaml','helm-identity-rbac.yaml','admin-api-client-rbac.yaml','manual-resource-rbac.yaml','manual-cluster-resource-rbac.yaml','client-admission-policies.yaml','helm-identity-policies.yaml','client-workload-role-policy.yaml'):
 for d in yaml.safe_load_all((p/f).read_text()):
  if d and d['kind'] in ('ClusterRole','ClusterRoleBinding','ValidatingAdmissionPolicy','ValidatingAdmissionPolicyBinding'):items.add((d['kind'].lower(),d['metadata']['name']))
for n in ('admin-api-cr','platform-client-management-resources','platform-client-management-delete','platform-client-management-pvs'):
 items.add(('clusterrole',n))
for n in ('admin-api-crb','platform-client-management-delete','platform-client-management-pvs','velero'):
 items.add(('clusterrolebinding',n))
for k,n in sorted(items,key=lambda i:({'validatingadmissionpolicybinding':0,'validatingadmissionpolicy':1,'clusterrolebinding':2,'clusterrole':3}[i[0]],i[1])):print(k,n)
PY
k delete storageclass platform-storageclass longhorn-static \
    --ignore-not-found --timeout=120s

k delete csidriver driver.longhorn.io \
    --ignore-not-found --timeout=120s

k delete mutatingwebhookconfiguration \
    envoy-gateway-topology-injector.envoy-gateway-system \
    --ignore-not-found --timeout=120s

k delete clusterrolebinding \
    eg-gateway-helm-certgen:envoy-gateway-system \
    --ignore-not-found --timeout=120s

k delete clusterrole \
    eg-gateway-helm-certgen:envoy-gateway-system \
    --ignore-not-found --timeout=120s
k delete volumesnapshotclass longhorn-velero --ignore-not-found --timeout=120s
# Only platform-exclusive CRD groups in this dedicated cluster; leave RKE2 metrics/snapshot/Gateway API intact.
crds=$(k get crd -o json | python3 -c 'import json,sys
for d in json.load(sys.stdin)["items"]:
 if d["spec"]["group"] in {"longhorn.io","velero.io","metallb.io","gateway.envoyproxy.io","cert-manager.io","acme.cert-manager.io"} or d["metadata"]["name"] in {"verticalpodautoscalers.autoscaling.k8s.io","verticalpodautoscalercheckpoints.autoscaling.k8s.io"}:print(d["metadata"]["name"])')
for crd in $crds; do k delete crd "$crd" --ignore-not-found --timeout=300s; done
k -n kube-system delete cm platform-installation --ignore-not-found
echo "===== Verifying platform removal ====="

verify_absent(){
    local remaining
    remaining=$(k get "$@" --ignore-not-found -o name) \
        || die "Cannot verify resources: $*"

    [[ -z "$remaining" ]] \
        || die "Resources still present: $remaining"
}

verify_absent namespace \
    admin-api seaweedfs velero longhorn-system \
    envoy-gateway-system cert-manager metallb-system

verify_absent storageclass \
    platform-storageclass longhorn-static

verify_absent csidriver driver.longhorn.io

verify_absent gatewayclass platform-envoy

verify_absent volumesnapshotclass longhorn-velero

verify_absent mutatingwebhookconfiguration \
    envoy-gateway-topology-injector.envoy-gateway-system \
    vpa-webhook-config

verify_absent clusterrole \
    eg-gateway-helm-certgen:envoy-gateway-system

verify_absent clusterrolebinding \
    eg-gateway-helm-certgen:envoy-gateway-system

echo "Platform removal verified."
clear_local_state
echo 'Platform removed. RKE2 retained. No force-deletion of finalizers; host packages and PostgreSQL backups preserved.'
echo 'Default Longhorn host data is retained in platform-only mode. For a guaranteed empty disk/etcd use --full instead.'
