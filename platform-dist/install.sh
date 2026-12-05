#!/usr/bin/env bash
# Fresh RKE2 only. Separate uninstall.sh handles destructive cleanup. No automatic upgrades.
set -Eeuo pipefail
umask 077
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
MODE=install
if [[ ${1:-} == --render-only ]]; then MODE=render; shift; fi
CONF=${1:-$ROOT/platform.conf}
[[ $MODE == render || $EUID == 0 ]] || { echo 'Uruchom jako root (sudo).'; exit 1; }
[[ -f "$CONF" ]] || { echo "Brak konfiguracji: $CONF"; exit 1; }
set -a
# shellcheck source=/dev/null
source "$CONF"
set +a
export PATH="/var/lib/rancher/rke2/bin:/usr/local/bin:$PATH"
python3 - <<'PY'
import ipaddress,os,re
E=os.environ
p=E['METALLB_POOL']; lo,hi=map(ipaddress.IPv4Address,p.split('-'))
a,b=map(ipaddress.IPv4Address,(E['ADMIN_IP'],E['PUBLIC_IP']))
assert lo<=a<=hi and lo<=b<=hi and a!=b,'IP Gateway muszą być różne i należeć do puli'
assert len(E['API_HOST'])<=63 and '.' in E['API_HOST'] and all(re.fullmatch(r'[a-z0-9](?:[a-z0-9-]*[a-z0-9])?',x) for x in E['API_HOST'].split('.')),'Niepoprawna domena API (max 63 znaki)'
assert E['API_RUNTIME_CONFIG'] in ('true','false')
if E['API_RUNTIME_CONFIG']=='false':
 assert (E['API_HOST'],E['CLIENT_BACKUP_CRON'],E['CLIENT_BACKUP_TTL'])==('api.twoja-domena.local','0 0 * * *','720h'), 'Niestandardowy API_HOST / harmonogram / TTL wymaga nowego obrazu z backend/ i API_RUNTIME_CONFIG=true'
else:
 assert E['API_IMAGE']!='yoghlol/pracainz:1.1','Ustaw własny zbudowany obraz runtime-config, nie 1.1'
assert re.fullmatch(r'[0-9*/,-]+(?: [0-9*/,-]+){4}',E['CLIENT_BACKUP_CRON']),'Niepoprawny cron (5 pól liczbowych)'
assert re.fullmatch(r'[1-9][0-9]*h',E['CLIENT_BACKUP_TTL']),'TTL w pełnych godzinach'
assert re.fullmatch(r'[a-z0-9][a-z0-9.-]{1,61}[a-z0-9]',E['S3_BUCKET']),'Niepoprawna nazwa bucket'
assert re.fullmatch(r'[a-z0-9-]+',E['S3_REGION'])
assert re.fullmatch(r'[a-z0-9.-]+',E['CLUSTER_DOMAIN'])
assert E['DB_BACKUP_ENABLED'] in ('true','false')
assert E['DB_BACKUP_DIR'].startswith('/') and E['DB_BACKUP_DIR']!='/'; assert int(E['DB_BACKUP_RETENTION_DAYS'])>=1
assert E['HOSTS_ALREADY_PREPARED'] in ('true','false')
assert E['NODE_SSH_TARGETS'] or E['HOSTS_ALREADY_PREPARED']=='true','Podaj SSH do wszystkich hostów albo świadomie potwierdź przygotowane hosty'
assert not E['APPARMOR_PROFILE_FILE'] or os.path.isfile(E['APPARMOR_PROFILE_FILE']),'Brak profilu AppArmor'
assert os.path.isfile(E['CLUSTER_SCHEMA_FILE']),'Brak schematu admin_cluster'
assert E['KUBECONFIG'].startswith('/'),'KUBECONFIG musi być ścieżką absolutną'
for k in ('LOCAL_CA_DURATION','LOCAL_CA_RENEW_BEFORE','ADMIN_CERT_DURATION','ADMIN_CERT_RENEW_BEFORE'): assert re.fullmatch(r'[1-9][0-9]*h',E[k]),k
assert int(E['LOCAL_CA_DURATION'][:-1])>int(E['LOCAL_CA_RENEW_BEFORE'][:-1]); assert int(E['ADMIN_CERT_DURATION'][:-1])>int(E['ADMIN_CERT_RENEW_BEFORE'][:-1])
assert int(E['LONGHORN_REPLICAS'])>=1
assert int(E['LONGHORN_CSI_REPLICAS'])>=1
assert 1<=int(E['LONGHORN_INSTANCE_CPU_PERCENT'])<=100
assert int(E['CPU_RESERVE_M'])>=500, 'Minimalny zapas CPU: 500m'
assert E['PLATFORM_CPU_PROFILE'] in ('single','multi')
assert int(E['LONGHORN_GLOBAL_MANAGER_REPLICAS'])>=1
assert 60<=int(E['DB_BACKUP_TIMEOUT_SEC'])<=86400
assert E['ENVOY_VERSION']=='1.10.0', 'Ten pakiet jest przygotowany dla Envoy Gateway 1.10.0'
for k in ('API_CPU_REQUEST','POSTGRES_CPU_REQUEST','SEAWEEDFS_CPU_REQUEST','ENVOY_PROXY_CPU_REQUEST'): assert re.fullmatch(r'[1-9][0-9]*m',E[k]),k
for k in ('HELM_ENABLED','MANUAL_CLUSTER_RESOURCES_ENABLED','CLIENT_DELETION_ENABLED'): assert E[k] in ('true','false'),k
assert E['HELM_ENABLED']=='false' or E['HELM_ALLOWED_HOSTS'],'Brak allowlisty Helm'
for k in ('POSTGRES_SIZE','SEAWEEDFS_SIZE'): assert re.fullmatch('[1-9][0-9]*Gi',E[k]),k
assert 0<int(E['LONGHORN_MIN_FREE_PERCENT'])<100 and int(E['LONGHORN_OVERPROVISION_PERCENT'])>0 and 0<=int(E['LONGHORN_RESERVED_PERCENT'])<100
PY

if [[ $MODE == render ]]; then
 python3 -c 'import yaml' || { echo 'Wymagany moduł Python PyYAML'; exit 1; }
 python3 manifests/render.py "${2:-rendered-preview}"
 echo 'Render manifestów zakończony. Nie wykonano operacji na klastrze.'
 exit 0
fi
mkdir -p state
exec 9>state/install.lock
flock -n 9 || { echo 'Instalator już pracuje'; exit 1; }
SECRET_TMP=''
trap 'if [[ -n ${SECRET_TMP:-} ]]; then rm -rf -- "$SECRET_TMP"; fi' EXIT
diagnose(){ local rc=$1 line=$2; trap - ERR; set +e; echo "BŁĄD instalacji (linia $line, kod $rc). Zachowaj state, PVC i Secrety. Po naprawie ponów ten sam instalator." >&2; kubectl get pods -A -o wide >&2; kubectl get events -A --field-selector type=Warning --sort-by=.lastTimestamp | tail -40 >&2; python3 "$ROOT/manifests/cpu-audit.py" >&2; exit "$rc"; }
trap 'diagnose "$?" "$LINENO"' ERR
log(){ printf '\n===== %s =====\n' "$*"; }
die(){ echo "$*" >&2; exit 1; }
step(){ local n=$1; shift; if [[ -f state/$n.done ]]; then log "Pominięto zakończony krok $n"; else log "$n"; "$@"; touch "state/$n.done"; fi; }
for c in kubectl python3 openssl curl tar sha256sum flock base64; do command -v "$c" >/dev/null || die "Brak $c"; done
python3 -c 'import yaml' 2>/dev/null || { apt-get update; apt-get install -y python3-yaml; }
[[ -r "$KUBECONFIG" ]] || die 'Brak kubeconfig RKE2'
kubectl get nodes -o wide
python3 manifests/cpu-audit.py
kubectl wait --for=condition=Ready nodes --all --timeout=120s
# Validate topology before writing the permanent installation marker.
kubectl get nodes -o json | python3 -c 'import json,sys,os; nodes=json.load(sys.stdin)["items"]; targets=os.environ["NODE_SSH_TARGETS"].split(); assert not targets or len(set(targets))==len(targets)==len(nodes),"NODE_SSH_TARGETS must contain one unique target for each node. Choose the correct platform.conf before installing."'
kubectl get nodes -o json | python3 -c 'import json,sys,ipaddress; ranges=[ipaddress.ip_network(x) for x in ("10.0.0.0/8","172.16.0.0/12","192.168.0.0/16")]; o=json.load(sys.stdin); cidrs=[ipaddress.ip_network(c) for n in o["items"] for c in n["spec"].get("podCIDRs",[])]; assert cidrs and all(c.version==4 and any(c.subnet_of(r) for r in ranges) for c in cidrs),"Wymagany prywatny IPv4 Pod CIDR zgodny z wbudowaną NetworkPolicy."' 
kubectl auth can-i create clusterroles | grep -qx yes || die 'Wymagany administrator klastra'
# RKE2 owns Gateway API. Do not downgrade/delete its CRDs or admission policy.
python3 manifests/gateway-preflight.py
# Require a normal RKE2 base with bundled metrics/snapshot APIs; never overwrite existing controllers.
for crd in volumesnapshots.snapshot.storage.k8s.io volumesnapshotcontents.snapshot.storage.k8s.io volumesnapshotclasses.snapshot.storage.k8s.io; do kubectl get crd "$crd" >/dev/null || die "Brak $crd: włącz domyślny snapshot-controller RKE2 przed instalacją."; done
kubectl get daemonsets -n kube-system -o json | python3 -c 'import json,sys; assert any(any(t in x["metadata"]["name"] for t in ("canal","calico","cilium")) for x in json.load(sys.stdin)["items"]),"Wymagane CNI z NetworkPolicy (Canal/Calico/Cilium)"'
kubectl get apiservice v1beta1.metrics.k8s.io >/dev/null || die 'Brak Metrics API RKE2'
kubectl wait --for=condition=Available apiservice/v1beta1.metrics.k8s.io --timeout=120s
HASH=$({ sha256sum < "$CONF"; sha256sum "$CLUSTER_SCHEMA_FILE"; if [[ -n $APPARMOR_PROFILE_FILE ]]; then sha256sum "$APPARMOR_PROFILE_FILE"; fi; find manifests migrations -type f ! -name '*.pyc' -print0 | sort -z | xargs -0 sha256sum; sha256sum install.sh; } | sha256sum | cut -d' ' -f1)
CLUSTER_UID=$(kubectl get namespace kube-system -o jsonpath='{.metadata.uid}')
if [[ -f state/identity ]]; then
 [[ $(cat state/identity) == "$CLUSTER_UID $HASH" ]] || die 'Zmieniono klaster lub konfigurację. Nie używaj starego katalogu state.'
 [[ $(kubectl -n kube-system get configmap platform-installation -o jsonpath='{.data.configHash}') == "$HASH" ]] || die 'Brak zgodnego znacznika instalacji.'
else
 [[ -z $(kubectl -n kube-system get configmap platform-installation --ignore-not-found -o name) ]] || die 'Istnieje inna instalacja; nie nadpisuję.'
 for ns in admin-api metallb-system envoy-gateway-system cert-manager longhorn-system seaweedfs velero; do
  [[ -z $(kubectl get ns "$ns" --ignore-not-found -o name) ]] || die "Namespace $ns już istnieje. Instalator wyłącznie dla czystego klastra."
 done
 [[ $(kubectl get nodes -o json | python3 -c 'import sys,json; print(sum(not x.get("spec",{}).get("unschedulable",False) for x in json.load(sys.stdin)["items"]))') -ge $LONGHORN_REPLICAS ]] || die 'Za mało węzłów dla liczby replik.'
 python3 manifests/cpu-audit.py --fresh-preflight
 echo 'Upewnij się, że IP są wolne, poza DHCP, a hosty mają zapas dysku (zalecane >= 60 GiB), RAM i dostęp do rejestrów.'
 read -r -p 'Potwierdź instalację w tym klastrze [TAK]: ' answer
 [[ $answer == TAK ]] || die 'Anulowano.'
 kubectl -n kube-system create configmap platform-installation --from-literal=configHash="$HASH" --from-literal=state=installing
 printf '%s %s\n' "$CLUSTER_UID" "$HASH" > state/identity
fi
[[ ! -f state/finished.done ]] || { echo 'Instalacja już zakończona. Nie nadpisuję Gateway/listenerów ani ról.'; exit 0; }
# Preflight host preparation (Ubuntu), optional SSH automation, no restarts.
host_script(){
 if [[ $1 == local ]]; then bash -s; else ssh -o BatchMode=yes -o ConnectTimeout=10 "$1" 'if [ "$(id -u)" -eq 0 ]; then exec bash -s; else exec sudo -n bash -s; fi'; fi
}
prepare_hosts(){
 if [[ -z $NODE_SSH_TARGETS ]]; then
  [[ $HOSTS_ALREADY_PREPARED == true ]] || die 'Brak SSH do hostów.'
  if [[ -n $APPARMOR_PROFILE_FILE ]]; then echo "UWAGA: zakładam, że profil platform-containerd-fixed jest już załadowany na wszystkich węzłach."; fi
  echo 'Pominięto SSH: wymagane open-iscsi, cryptsetup, nfs-common, dm_crypt, iscsi_tcp na wszystkich hostach.'
  return
 fi
 local node target count=0 expected
 expected=$(kubectl get nodes -o json | python3 -c 'import json,sys; print(len(json.load(sys.stdin)["items"]))')
 local -a seen=()
 for target in $NODE_SSH_TARGETS; do
  node=$(host_script "$target" <<< 'hostname')
  kubectl get node "$node" >/dev/null || die "SSH $target nie odpowiada nazwie węzła: $node"
  [[ " ${seen[*]} " != *" $node "* ]] || die "Powtórzony węzeł $node"
  seen+=("$node"); count=$((count+1))
  host_script "$target" <<'HOST'
set -e
export DEBIAN_FRONTEND=noninteractive
apt-get update
apt-get install -y open-iscsi cryptsetup nfs-common
systemctl enable --now iscsid
modprobe dm_crypt
modprobe iscsi_tcp
printf '%s\n' dm_crypt iscsi_tcp > /etc/modules-load.d/platform-longhorn.conf
df -h /var/lib 2>/dev/null || df -h /
if systemctl is-active --quiet multipathd; then echo 'UWAGA: multipathd aktywny; zweryfikuj zgodność z Longhorn (nie wyłączam automatycznie).'; fi
HOST
  if [[ -n $APPARMOR_PROFILE_FILE ]]; then
   [[ -r $APPARMOR_PROFILE_FILE ]] || die 'Brak pliku profilu AppArmor'
   {
    cat <<'HOST'
set -e
umask 077
tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT
base64 -d > "$tmp" <<'PROFILE_B64'
HOST
    base64 -w 0 "$APPARMOR_PROFILE_FILE"; printf '\nPROFILE_B64\n'
    cat <<'HOST'
if [ -e /etc/apparmor.d/platform-containerd-fixed ] && ! cmp -s "$tmp" /etc/apparmor.d/platform-containerd-fixed; then
 echo 'Inny profil platform-containerd-fixed już istnieje; nie nadpisuję.' >&2; exit 1
fi
apparmor_parser -r -T "$tmp"
grep -Fx 'platform-containerd-fixed (enforce)' /sys/kernel/security/apparmor/profiles
install -m 0644 "$tmp" /etc/apparmor.d/platform-containerd-fixed
HOST
   } | host_script "$target"
  fi
 done
 [[ $count == "$expected" ]] || die 'NODE_SSH_TARGETS musi obejmować wszystkie węzły.'
}
arch(){ case $(uname -m) in x86_64) echo amd64;; aarch64|arm64) echo arm64;; *) die 'Nieobsługiwana architektura';; esac; }
install_tools(){
 local a; a=$(arch)
 if ! command -v helm >/dev/null; then
  local f="helm-$HELM_VERSION-linux-$a.tar.gz"
  curl -fLsS "https://get.helm.sh/$f" -o "state/$f"
  curl -fLsS "https://get.helm.sh/$f.sha256sum" -o "state/$f.sha256sum"
  (cd state; sha256sum -c "$f.sha256sum"; tar -xzf "$f")
  install -m 0755 "state/linux-$a/helm" /usr/local/bin/helm
 fi
 if ! command -v velero >/dev/null; then
  local f="velero-$VELERO_VERSION-linux-$a"
  curl -fLsS "https://github.com/velero-io/velero/releases/download/$VELERO_VERSION/$f.tar.gz" -o "state/$f.tar.gz"
  tar -xzf "state/$f.tar.gz" -C state
  install -m 0755 "state/$f/velero" /usr/local/bin/velero
 fi
 helm version --short; velero version --client-only
 [[ $(helm version --template '{{.Version}}') == "$HELM_VERSION" ]] || die "Istniejący Helm nie jest w wersji $HELM_VERSION; dostosuj konfigurację przed instalacją lub przygotuj właściwy CLI."
 velero version --client-only | grep -F "$VELERO_VERSION" >/dev/null || die "Istniejący Velero nie jest w wersji $VELERO_VERSION."
}
ns(){
 kubectl create namespace "$1" --dry-run=client -o yaml | kubectl apply -f -
 case "$1" in metallb-system|longhorn-system|velero) kubectl label ns "$1" pod-security.kubernetes.io/enforce=privileged --overwrite;; esac
}
chart(){ local release=$1 ref=$2 namespace=$3 version=$4; shift 4; PLATFORM_CPU_COMPONENT="$release" helm upgrade --install "$release" "$ref" -n "$namespace" --version "$version" --post-renderer "$ROOT/manifests/cpu-profile.py" --wait --timeout 20m "$@"; }
apply(){ kubectl apply -f "$1"; }
step hosts prepare_hosts
step tools install_tools
# ZIP extraction on Windows/SCP may discard executable bits.
chmod 0755 manifests/cpu-profile.py
python3 manifests/render.py state/rendered
install_network(){
 # Resource versions and conditions are checked before dependent stages.
 ns metallb-system; ns envoy-gateway-system; ns cert-manager
 helm repo add metallb https://metallb.github.io/metallb --force-update
 helm repo add jetstack https://charts.jetstack.io --force-update
 helm repo update
 chart metallb metallb/metallb metallb-system "$METALLB_VERSION" --set frrk8s.enabled=false --set speaker.frr.enabled=false
 kubectl rollout status deployment/metallb-controller -n metallb-system --timeout=300s
 kubectl rollout status daemonset/metallb-speaker -n metallb-system --timeout=300s
 kubectl wait --for=condition=Established crd/ipaddresspools.metallb.io crd/l2advertisements.metallb.io --timeout=120s
 for i in {1..30}; do if kubectl apply --dry-run=server -f state/rendered/metallb.yaml >/dev/null 2>&1; then break; fi; sleep 2; done
 apply state/rendered/metallb.yaml
 # Install only Envoy-owned CRDs; leave the provider-managed Gateway API untouched.
 helm template eg-crds oci://docker.io/envoyproxy/gateway-crds-helm \
   --version "$ENVOY_VERSION" --set crds.gatewayAPI.enabled=false \
   --set crds.envoyGateway.enabled=true | kubectl apply --server-side -f -
 kubectl wait --for=condition=Established crd/envoyproxies.gateway.envoyproxy.io \
   crd/backendtrafficpolicies.gateway.envoyproxy.io --timeout=120s
 chart eg oci://docker.io/envoyproxy/gateway-helm envoy-gateway-system "$ENVOY_VERSION" --skip-crds --set crds.enabled=false
 kubectl rollout status deployment/envoy-gateway -n envoy-gateway-system --timeout=300s
 chart cert-manager jetstack/cert-manager cert-manager "$CERT_MANAGER_VERSION" --set crds.enabled=true --set config.enableGatewayAPI=true
 kubectl rollout status deployment/cert-manager-webhook -n cert-manager --timeout=300s
 for i in {1..30}; do if kubectl apply --dry-run=server -f state/rendered/local-ca.yaml >/dev/null 2>&1; then break; fi; sleep 2; done
 apply state/rendered/local-ca.yaml
 kubectl wait --for=condition=Ready certificate/local-root-ca -n cert-manager --timeout=300s
 kubectl wait --for=condition=Ready clusterissuer/local-ca-issuer --timeout=300s
 apply state/rendered/admin-cert.yaml
 kubectl wait --for=condition=Ready certificate/admin-api-certificate -n envoy-gateway-system --timeout=300s
 apply state/rendered/gateways.yaml
 for gateway in platform-gateway admin-gateway; do kubectl wait --for=condition=Programmed gateway/$gateway -n envoy-gateway-system --timeout=300s; done
 [[ $(kubectl -n envoy-gateway-system get gateway platform-gateway -o jsonpath='{.status.addresses[0].value}') == "$PUBLIC_IP" ]] || die 'Nieprawidłowy publiczny adres Gateway'
 [[ $(kubectl -n envoy-gateway-system get gateway admin-gateway -o jsonpath='{.status.addresses[0].value}') == "$ADMIN_IP" ]] || die 'Nieprawidłowy administracyjny adres Gateway'
 if [[ -n $ACME_EMAIL ]]; then
  apply state/rendered/cert-issuer-prod.yaml; apply state/rendered/cert-issuer-staging.yaml
  kubectl wait --for=condition=Ready clusterissuer/letsencrypt-prod clusterissuer/letsencrypt-staging --timeout=300s
 fi
}
step network install_network
python3 manifests/cpu-audit.py
install_storage(){
 ns longhorn-system
 helm repo add longhorn https://charts.longhorn.io --force-update
 helm repo update longhorn
 chart longhorn longhorn/longhorn longhorn-system "$LONGHORN_VERSION" -f state/rendered/longhorn-values.yaml \
   --set defaultSettings.replicaAutoBalance=least-effort \
   --set persistence.defaultClassReplicaCount="$LONGHORN_REPLICAS" \
   --set defaultSettings.storageMinimalAvailablePercentage="$LONGHORN_MIN_FREE_PERCENT" \
   --set defaultSettings.storageReservedPercentageForDefaultDisk="$LONGHORN_RESERVED_PERCENT" \
   --set defaultSettings.storageOverProvisioningPercentage="$LONGHORN_OVERPROVISION_PERCENT"
 kubectl rollout status daemonset/longhorn-manager -n longhorn-system --timeout=600s
 kubectl rollout status deployment/longhorn-global-manager -n longhorn-system --timeout=600s
 kubectl rollout status deployment/longhorn-driver-deployer -n longhorn-system --timeout=600s
 for i in {1..60}; do if kubectl get csidriver driver.longhorn.io >/dev/null 2>&1; then break; fi; sleep 5; done
 kubectl get csidriver driver.longhorn.io >/dev/null
 for name in csi-attacher csi-provisioner csi-resizer csi-snapshotter; do
   kubectl -n longhorn-system rollout status deployment/"$name" --timeout=600s
 done
 kubectl -n longhorn-system rollout status daemonset/longhorn-csi-plugin --timeout=600s
 if [[ -z $(kubectl -n longhorn-system get secret longhorn-crypto --ignore-not-found -o name) ]]; then
  # Pipe secret manifest directly; never print key or put it in configuration.
  python3 - <<'PY' | kubectl create -f - >/dev/null
import secrets,json
print(json.dumps({'apiVersion':'v1','kind':'Secret','metadata':{'name':'longhorn-crypto','namespace':'longhorn-system'},'stringData':{'CRYPTO_KEY_VALUE':secrets.token_hex(32),'CRYPTO_KEY_PROVIDER':'secret','CRYPTO_KEY_CIPHER':'aes-xts-plain64','CRYPTO_KEY_HASH':'sha256','CRYPTO_KEY_SIZE':'256','CRYPTO_PBKDF':'argon2i'}}))
PY
 fi
 apply state/rendered/storage.yaml
 apply manifests/velero-snapshotclass.yaml
 kubectl get nodes.longhorn.io -n longhorn-system -o json | python3 -c 'import json,sys,os; o=json.load(sys.stdin); r=int(os.environ["LONGHORN_REPLICAS"]); need=(int(os.environ["POSTGRES_SIZE"][:-2])+int(os.environ["SEAWEEDFS_SIZE"][:-2])+8)*2**30; p=int(os.environ["LONGHORN_OVERPROVISION_PERCENT"])/100; good=[]; print("Longhorn disk budget (GiB):");
for n in o["items"]:
 for k,d in n.get("status",{}).get("diskStatus",{}).items():
  spec=n["spec"]["disks"][k]; cap=(d["storageMaximum"]-spec["storageReserved"])*p-d["storageScheduled"]; print(n["metadata"]["name"],round(cap/2**30,2));
  if n["spec"].get("allowScheduling") and spec.get("allowScheduling") and cap>=need and any(c["type"]=="Schedulable" and c["status"]=="True" for c in d.get("conditions",[])):good.append(n["metadata"]["name"])
assert len(set(good))>=r,"Za mało przestrzeni dla infrastruktury + 8GiB zapasu na węzeł. Rozszerz dyski."'
}
step storage install_storage
python3 manifests/cpu-audit.py
install_backup(){
 local velero_cpu=100m
 [[ $PLATFORM_CPU_PROFILE != single ]] || velero_cpu=50m
 ns seaweedfs; ns velero
 # Persist S3 credentials as a Kubernetes Secret, for safe resume without key rotation.
 if [[ -z $(kubectl -n seaweedfs get secret platform-s3-bootstrap --ignore-not-found -o name) ]]; then
  python3 - <<'PY' | kubectl create -f - >/dev/null
import secrets,json
print(json.dumps({'apiVersion':'v1','kind':'Secret','metadata':{'name':'platform-s3-bootstrap','namespace':'seaweedfs'},'stringData':{'secretKey':secrets.token_hex(32)}}))
PY
 fi
 local tmp; tmp=$(mktemp -d); SECRET_TMP=$tmp; chmod 700 "$tmp"
 kubectl -n seaweedfs get secret platform-s3-bootstrap -o jsonpath='{.data.secretKey}' | base64 -d > "$tmp/key"
 python3 - "$tmp" <<'PY'
import sys,pathlib,os,yaml
p=pathlib.Path(sys.argv[1]); key=(p/'key').read_text(); (p/'credentials').write_text('[default]\naws_access_key_id=velero\naws_secret_access_key='+key+'\n');(p/'values.yaml').write_text(yaml.safe_dump({'allInOne':{'enabled':True,'replicas':1,'data':{'type':'persistentVolumeClaim','size':os.environ['SEAWEEDFS_SIZE'],'storageClass':'platform-storageclass'},'s3':{'enabled':True,'enableAuth':True,'createBuckets':[{'name':os.environ['S3_BUCKET'],'anonymousRead':False}]},'service':{'type':'ClusterIP'},'updateStrategy':{'type':'Recreate'},'resources':{'requests':{'cpu':os.environ['SEAWEEDFS_CPU_REQUEST'],'memory':os.environ['SEAWEEDFS_MEMORY_REQUEST']},'limits':{'memory':os.environ['SEAWEEDFS_MEMORY_LIMIT']}}},'master':{'enabled':False},'volume':{'enabled':False},'filer':{'enabled':False},'s3':{'enabled':False,'credentials':{'admin':{'accessKey':'velero','secretKey':key}}}}))
PY
 helm repo add seaweedfs https://seaweedfs.github.io/seaweedfs/helm --force-update
 helm repo update seaweedfs
 if ! chart seaweedfs seaweedfs/seaweedfs seaweedfs "$SEAWEEDFS_VERSION" -f "$tmp/values.yaml" --wait-for-jobs; then rm -rf "$tmp"; return 1; fi
 velero install --crds-only --dry-run -o yaml | kubectl apply -f -
 kubectl wait --for=condition=Established crd/backupstoragelocations.velero.io --timeout=120s
 apply manifests/velero-node-agent-config.yaml
 kubectl -n velero create configmap platform-repo-maintenance --from-literal=config.json='{"global":{"podResources":{"cpuRequest":"100m","memoryRequest":"128Mi"}}}' --dry-run=client -o yaml | kubectl apply -f -
 if ! velero install --namespace velero --image "velero/velero:$VELERO_VERSION" --provider aws --plugins "velero/velero-plugin-for-aws:$VELERO_AWS_VERSION" --bucket "$S3_BUCKET" --secret-file "$tmp/credentials" --backup-location-config "region=$S3_REGION,s3ForcePathStyle=true,s3Url=http://seaweedfs-all-in-one.seaweedfs.svc.$CLUSTER_DOMAIN:8333,checksumAlgorithm=" --features=EnableCSI --use-node-agent --node-agent-disable-host-path --node-agent-configmap=node-agent-config --repo-maintenance-job-configmap=platform-repo-maintenance --use-volume-snapshots=false --velero-pod-cpu-request="$velero_cpu" --node-agent-pod-cpu-request="$velero_cpu" --dry-run -o yaml | PLATFORM_CPU_COMPONENT=velero python3 manifests/cpu-profile.py | kubectl apply -f -; then rm -rf "$tmp"; return 1; fi
 rm -rf "$tmp"; SECRET_TMP=''
 kubectl -n velero patch deployment velero --type=merge -p '{"spec":{"strategy":{"type":"Recreate","rollingUpdate":null}}}'
 kubectl rollout status deployment/velero -n velero --timeout=300s
 kubectl rollout status daemonset/node-agent -n velero --timeout=300s
 kubectl wait --for=jsonpath='{.status.phase}'=Available backupstoragelocation/default -n velero --timeout=300s
}
step backups install_backup
python3 manifests/cpu-audit.py
install_vpa(){
 command -v git >/dev/null || { apt-get update; apt-get install -y git; }
 [[ -d state/autoscaler ]] || git clone --depth 1 --branch "vertical-pod-autoscaler-$VPA_VERSION" https://github.com/kubernetes/autoscaler.git state/autoscaler
 # Patch the upstream Deployment templates BEFORE starting their pods.
 local -a vpa_files=(state/autoscaler/vertical-pod-autoscaler/deploy/*deployment.yaml)
 [[ ${#vpa_files[@]} -ge 3 && -f ${vpa_files[0]} ]] || die 'Brak oczekiwanych manifestów VPA.'
 PLATFORM_CPU_COMPONENT=vpa python3 manifests/cpu-profile.py "${vpa_files[@]}"
 (cd state/autoscaler/vertical-pod-autoscaler; TAG="$VPA_VERSION" bash hack/vpa-up.sh)
 for d in vpa-admission-controller vpa-recommender vpa-updater; do kubectl rollout status deployment/$d -n kube-system --timeout=300s; done
 kubectl get crd verticalpodautoscalers.autoscaling.k8s.io
}
step vpa install_vpa
python3 manifests/cpu-audit.py
install_postgres(){
 ns admin-api
 if [[ -z $(kubectl -n admin-api get secret admin-postgres-secret --ignore-not-found -o name) ]]; then
  python3 - <<'PY' | kubectl create -f - >/dev/null
import secrets,json
print(json.dumps({'apiVersion':'v1','kind':'Secret','metadata':{'name':'admin-postgres-secret','namespace':'admin-api'},'stringData':{k:secrets.token_hex(32) for k in ('POSTGRES_PASSWORD','CLIENTS_DB_PASSWORD','CLUSTER_DB_PASSWORD')}}))
PY
 fi
 apply state/rendered/postgres.yaml
 kubectl rollout status statefulset/admin-postgres -n admin-api --timeout=1200s
 kubectl exec -n admin-api admin-postgres-0 -- psql -X -v ON_ERROR_STOP=1 -U admin_clients_user -d admin_clients -c 'SELECT 1' >/dev/null
 kubectl exec -n admin-api admin-postgres-0 -- psql -X -v ON_ERROR_STOP=1 -U admin_cluster_user -d admin_cluster -c 'SELECT 1' >/dev/null
}
step postgres install_postgres
# Ledger + each original migration committed atomically. No replay if checksum matches.
migrate(){
 local db=$1 user=$2; shift 2
 local -a pg=(kubectl exec -i -n admin-api admin-postgres-0 -- psql -X -v ON_ERROR_STOP=1 -U "$user" -d "$db")
 "${pg[@]}" -c 'CREATE TABLE IF NOT EXISTS public.platform_schema_migrations(name text PRIMARY KEY, sha256 text NOT NULL, applied_at timestamptz NOT NULL DEFAULT now())'
 local f n sha existing
 for f in "$@"; do
  n=$(basename "$f"); [[ $n =~ ^[a-zA-Z0-9_.-]+[.]sql$ ]] || die "Niepoprawna nazwa migracji: $n"; sha=$(sha256sum "$f"|cut -d' ' -f1)
  existing=$("${pg[@]}" -At -c "SELECT sha256 FROM public.platform_schema_migrations WHERE name='$n'")
  if [[ -n $existing ]]; then [[ $existing == "$sha" ]] || die "Zmieniona migracja: $n"; continue; fi
  { sed -E '/^[[:space:]]*(BEGIN|COMMIT);[[:space:]]*\r?$/Id' "$f"; printf "\nINSERT INTO public.platform_schema_migrations(name,sha256) VALUES ('%s','%s');\n" "$n" "$sha"; } | "${pg[@]}" --single-transaction -f -
 done
}
install_databases(){
 migrate admin_clients admin_clients_user migrations/00*.sql
 migrate admin_cluster admin_cluster_user "$CLUSTER_SCHEMA_FILE"
}
step databases install_databases
install_rbac(){
 # Base policies before stage71; preserve original Deny expressions and install extensions once.
 apply state/rendered/base-rbac.yaml
 for f in provisioner.yaml helm-identity-rbac.yaml admin-api-client-rbac.yaml manual-resource-rbac.yaml manual-cluster-resource-rbac.yaml client-admission-policies.yaml helm-identity-policies.yaml client-workload-role-policy.yaml; do apply "manifests/$f"; done
 (cd state; python3 "$ROOT/manifests/install-stage71-rbac.py")
}
step rbac install_rbac
install_api(){
 if [[ -n $REGISTRY_CONFIG ]]; then
  [[ -r $REGISTRY_CONFIG ]] || die 'Brak pliku registry config'
  kubectl -n admin-api create secret generic dockerhub-secret --type=kubernetes.io/dockerconfigjson --from-file=.dockerconfigjson="$REGISTRY_CONFIG" --dry-run=client -o yaml | kubectl apply -f - >/dev/null
 fi
 apply state/rendered/api.yaml
 apply state/rendered/admin-route.yaml
 kubectl rollout status deployment/admin-api-deployment -n admin-api --timeout=600s
}
step api install_api
create_admin(){
 local count
 count=$(kubectl exec -n admin-api admin-postgres-0 -- psql -X -At -v ON_ERROR_STOP=1 -U admin_clients_user -d admin_clients -c "SELECT count(*) FROM app_users WHERE role='admin' AND is_active")
 if [[ $count == 0 ]]; then
  echo 'Utwórz pierwszego administratora. Hasło wpisujesz bezpośrednio w terminalu, nie zapisujemy go.'
  kubectl exec -it -n admin-api deployment/admin-api-deployment -- ./admin-api create-admin
 fi
 count=$(kubectl exec -n admin-api admin-postgres-0 -- psql -X -At -v ON_ERROR_STOP=1 -U admin_clients_user -d admin_clients -c "SELECT count(*) FROM app_users WHERE role='admin' AND is_active")
 [[ $count -gt 0 ]] || die 'Nie utworzono aktywnego administratora.'
}
step administrator create_admin
install_db_timer(){
 [[ $DB_BACKUP_ENABLED == true ]] || return 0
 command -v systemctl >/dev/null || die 'Brak systemd (wyłącz DB_BACKUP_ENABLED tylko jeśli masz inne kopie logiczne).'
 systemd-analyze calendar "$DB_BACKUP_ONCALENDAR" >/dev/null
 install -d -m 0700 /etc/platform "$DB_BACKUP_DIR"
 [[ ! -L $DB_BACKUP_DIR ]] || die 'Katalog backupu nie może być dowiązaniem symbolicznym.'
 {
  printf 'export KUBECONFIG=%q\n' "$KUBECONFIG"
  printf 'BACKUP_DIR=%q\nRETENTION_DAYS=%q\n' "$DB_BACKUP_DIR" "$DB_BACKUP_RETENTION_DAYS"
  printf 'KUBECTL=%q\n' "$(command -v kubectl)"
 } > /etc/platform/postgres-backup.conf
 chmod 600 /etc/platform/postgres-backup.conf
 cat > /usr/local/sbin/platform-postgres-backup <<'BACKUP_SCRIPT'
#!/usr/bin/env bash
set -Eeuo pipefail
umask 077
source /etc/platform/postgres-backup.conf
[[ -d $BACKUP_DIR && $BACKUP_DIR == /* && $BACKUP_DIR != / && ! -L $BACKUP_DIR ]]
exec 9>"$BACKUP_DIR/.lock"
flock -n 9 || exit 0
stamp=$(date -u +%Y%m%dT%H%M%SZ)
tmp=$(mktemp -d "$BACKUP_DIR/.partial.XXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
pg=("$KUBECTL" exec -n admin-api admin-postgres-0 --)
for db in admin_clients admin_cluster; do
 "${pg[@]}" pg_dump -U postgres -Fc "$db" > "$tmp/$db.dump"
 [[ -s $tmp/$db.dump ]]
 "$KUBECTL" exec -i -n admin-api admin-postgres-0 -- pg_restore -l < "$tmp/$db.dump" > "$tmp/$db.toc"
done
"${pg[@]}" pg_dumpall -U postgres --globals-only > "$tmp/globals.sql"
[[ -s $tmp/globals.sql ]]
(cd "$tmp"; sha256sum -- *.dump *.toc globals.sql > SHA256SUMS; sha256sum -c SHA256SUMS)
[[ ! -e $BACKUP_DIR/$stamp ]]
mv -T -- "$tmp" "$BACKUP_DIR/$stamp"
# Retention touches only complete backups named by this script.
while IFS= read -r -d '' dir; do
 [[ -f $dir/SHA256SUMS && ! -L $dir ]] && rm -rf -- "$dir"
done < <(find "$BACKUP_DIR" -regextype posix-extended -mindepth 1 -maxdepth 1 -type d -regex '.*/[0-9]{8}T[0-9]{6}Z' -mtime "+$RETENTION_DAYS" -print0)
BACKUP_SCRIPT
 chmod 700 /usr/local/sbin/platform-postgres-backup
 cat > /etc/systemd/system/platform-postgres-backup.service <<UNIT
[Unit]
Description=Platform PostgreSQL logical backup
After=network-online.target
[Service]
Type=oneshot
User=root
TimeoutStartSec=${DB_BACKUP_TIMEOUT_SEC}s
TimeoutStopSec=30s
ExecStart=/usr/local/sbin/platform-postgres-backup
UNIT
 cat > /etc/systemd/system/platform-postgres-backup.timer <<UNIT
[Unit]
Description=Periodic PostgreSQL logical backup
[Timer]
OnCalendar=$DB_BACKUP_ONCALENDAR
Persistent=true
[Install]
WantedBy=timers.target
UNIT
 systemctl daemon-reload
 systemctl enable platform-postgres-backup.timer
 systemctl start platform-postgres-backup.timer
 systemctl is-active --quiet platform-postgres-backup.timer
 echo 'Harmonogram backupu aktywny; instalator nie czeka na wykonanie kopii.' 
}
step db-timer install_db_timer
verify(){
 install -d -m 0755 desktop/site
 chmod 0755 desktop/site
 kubectl -n cert-manager get secret local-root-ca -o jsonpath='{.data.tls\.crt}' | base64 -d > desktop/site/ca.crt
 openssl x509 -in desktop/site/ca.crt -outform DER -out desktop/site/ca.cer
 chmod 0644 desktop/site/ca.crt desktop/site/ca.cer
 openssl x509 -in desktop/site/ca.crt -noout -subject -fingerprint -sha256
 # Verify the exported CA carries the endpoint and can verify the IP certificate.
 openssl x509 -in desktop/site/ca.crt -noout -checkip "$ADMIN_IP" | grep -q 'does match' || die 'CA nie zawiera IP administracyjnego w SAN.'
 curl --retry 8 --retry-connrefused --retry-all-errors --retry-delay 3 --connect-timeout 5 --max-time 20 --noproxy '*' --fail --show-error --silent --cacert desktop/site/ca.crt "https://$ADMIN_IP/api/v1/health" | python3 -c 'import json,sys; o=json.load(sys.stdin); assert o.get("status")=="ok",o; print(o)'
 # Legacy DNS clients also retain the original server DNS SAN.
 curl --retry 4 --retry-connrefused --connect-timeout 5 --max-time 20 --noproxy '*' --fail --show-error --silent --cacert desktop/site/ca.crt --resolve "$API_HOST:443:$ADMIN_IP" "https://$API_HOST/api/v1/health"
 echo
 local sa=system:serviceaccount:admin-api:admin-api-sa
 [[ $(kubectl auth can-i list clusterrolebindings --as="$sa") == yes ]]
 [[ $(kubectl auth can-i bind clusterroles/cluster-admin --as="$sa" 2>/dev/null || true) == no ]]
 [[ $(kubectl auth can-i list secrets -n kube-system --as="$sa" || true) == no ]]
 kubectl -n velero get backupstoragelocations
 kubectl -n envoy-gateway-system get gateway
 kubectl -n admin-api get pods,pvc
 # Prove cluster sync can write the reconstructed/exact schema, not just connect.
 local count=0 roles=0
 for i in {1..60}; do
  count=$(kubectl exec -n admin-api admin-postgres-0 -- psql -X -At -v ON_ERROR_STOP=1 -U admin_cluster_user -d admin_cluster -c 'SELECT count(*) FROM resource_inventory')
  roles=$(kubectl get clusterrole platform-client-management-resources -o json | python3 -c 'import json,sys; print(len(json.load(sys.stdin).get("rules") or []))')
  if [[ $count -gt 0 && $roles -gt 0 ]]; then break; fi
  sleep 5
 done
 kubectl logs -n admin-api deployment/admin-api-deployment --tail=40
 [[ $count -gt 0 && $roles -gt 0 ]] || die 'Synchronizacja zasobów lub RBAC nie zakończyła się poprawnie; zobacz logi API.'
 echo "Inventory: $count; dynamic RBAC rules: $roles"
 local cpu_ok=false
 for i in {1..12}; do if python3 manifests/cpu-audit.py --strict; then cpu_ok=true; break; fi; sleep 5; done
 [[ $cpu_ok == true ]] || die 'Brak wymaganego zapasu CPU lub istnieją Pody bez przydziału. Instalacja nie jest oznaczona jako zakończona.'
 kubectl -n kube-system patch configmap platform-installation --type=merge -p '{"data":{"state":"installed"}}'
}
step finished verify
log 'Instalacja platformy zakończona'
echo "API: https://$API_HOST/ ($ADMIN_IP); publiczny Gateway: $PUBLIC_IP"
echo 'Przenieś tylko desktop/site/ca.cer LUB ca.crt do Windows. Nowy desktop odczyta IP z certyfikatu. Nie kopiuj state, Secretów ani klucza prywatnego.'
