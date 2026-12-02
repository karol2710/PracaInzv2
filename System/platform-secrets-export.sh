
#!/usr/bin/env bash

set -Eeuo pipefail

export KUBECONFIG=/etc/rancher/rke2/rke2.yaml
export PATH="$PATH:/var/lib/rancher/rke2/bin"

export GPG_TTY="$(tty)"

umask 077

BACKUP_ROOT="/var/backups/platform/secrets"
STAMP="$(date -u +%Y%m%dT%H%M%SZ)"

mkdir -p "$BACKUP_ROOT"
chmod 700 "$BACKUP_ROOT"

# Tymczasowy katalog w pamięci RAM.
WORK_DIR="$(mktemp -d /dev/shm/platform-secrets.XXXXXX)"

OUTPUT="$BACKUP_ROOT/platform-secrets-$STAMP.tar.gz.gpg"

cleanup() {
    rm -rf -- "$WORK_DIR"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

backup_secret() {
    local namespace="$1"
    local secret="$2"

    mkdir -p "$WORK_DIR/$namespace"

    echo "Exporting: $namespace/$secret"

    kubectl get secret "$secret" \
        -n "$namespace" -o json \
        | jq '
            del(
                .metadata.uid,
                .metadata.resourceVersion,
                .metadata.creationTimestamp,
                .metadata.managedFields,
                .metadata.ownerReferences,
                .metadata.annotations[
                    "kubectl.kubernetes.io/last-applied-configuration"
                ]
            )
        ' > "$WORK_DIR/$namespace/$secret.json"

    test -s "$WORK_DIR/$namespace/$secret.json"
}

backup_secret longhorn-system longhorn-crypto
backup_secret cert-manager local-root-ca
backup_secret velero cloud-credentials
backup_secret velero velero-repo-credentials
backup_secret seaweedfs seaweedfs-s3-secret
backup_secret admin-api admin-postgres-secret
backup_secret admin-api dockerhub-secret
backup_secret envoy-gateway-system admin-api-tls

echo "Backing up RKE2 server token"

install -m 600 \
    /var/lib/rancher/rke2/server/token \
    "$WORK_DIR/rke2-server-token"

(
    cd "$WORK_DIR"

    find . -type f ! -name SHA256SUMS \
        -exec sha256sum {} + > SHA256SUMS
)

echo "Encrypting archive with AES-256"

tar -czf - -C "$WORK_DIR" . \
    | gpg \
        --symmetric \
        --cipher-algo AES256 \
        --output "$OUTPUT.part"

test -s "$OUTPUT.part"

mv "$OUTPUT.part" "$OUTPUT"

(
    cd "$BACKUP_ROOT"
    sha256sum "$(basename "$OUTPUT")" \
        > "$(basename "$OUTPUT").sha256"
)

echo "Encrypted backup:"
ls -lh "$OUTPUT" "$OUTPUT.sha256"

echo "PLATFORM SECRETS BACKUP COMPLETED"
    