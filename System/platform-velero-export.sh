
#!/usr/bin/env bash

set -Eeuo pipefail

umask 077

export KUBECONFIG=/etc/rancher/rke2/rke2.yaml
export PATH="$PATH:/var/lib/rancher/rke2/bin"

BACKUP_ROOT="/var/backups/platform/velero-s3"
STAMP="$(date -u +%Y%m%dT%H%M%SZ)"

mkdir -p "$BACKUP_ROOT"
chmod 700 "$BACKUP_ROOT"

OUTPUT="$BACKUP_ROOT/$STAMP"
PARTIAL="$OUTPUT.partial"

WORK_DIR="$(mktemp -d /dev/shm/platform-s3.XXXXXX)"

PF_PID=""
MODE_CHANGED=0

ORIGINAL_MODE="$(kubectl get backupstoragelocation default \
    -n velero -o jsonpath='{.spec.accessMode}')"

restore_mode() {
    kubectl patch backupstoragelocation default \
        -n velero --type=merge \
        -p "{\"spec\":{\"accessMode\":\"${ORIGINAL_MODE:-ReadWrite}\"}}"
}

cleanup() {
    if [ "$MODE_CHANGED" -eq 1 ]; then
        echo "Restoring Velero access mode"

        restore_mode || {
            echo "WARNING: Restore access mode manually!" >&2
        }
    fi

    if [ -n "$PF_PID" ]; then
        kill "$PF_PID" 2>/dev/null || true
    fi

    rm -rf -- "$WORK_DIR"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

check_operations() {
    local active

    active="$(kubectl get \
        backups.velero.io,restores.velero.io,datauploads.velero.io,datadownloads.velero.io \
        -n velero -o json \
        | jq -r '
            .items[]
            | select(
                (.status.phase // "") as $phase
                | (
                    ["Completed", "Failed", "PartiallyFailed",
                     "FailedValidation", "Canceled"]
                    | index($phase)
                  ) == null
              )
            | .metadata.name
        ')"

    if [ -n "$active" ]; then
        echo "Active Velero operations:"
        echo "$active"
        return 1
    fi

    active="$(kubectl get jobs -n velero -o json \
        | jq -r '
            .items[]
            | select(
                ([.status.conditions[]?
                  | select(
                      .status == "True"
                      and (.type == "Complete" or .type == "Failed")
                  )] | length) == 0
              )
            | .metadata.name
        ')"

    if [ -n "$active" ]; then
        echo "Unfinished Velero jobs:"
        echo "$active"
        return 1
    fi
}

echo "Checking Velero operations"
check_operations

kubectl get secret cloud-credentials \
    -n velero -o jsonpath='{.data.cloud}' \
    | base64 -d > "$WORK_DIR/credentials"

export AWS_SHARED_CREDENTIALS_FILE="$WORK_DIR/credentials"
export AWS_SDK_LOAD_CONFIG=1

export RCLONE_CONFIG_PLATFORM_TYPE=s3
export RCLONE_CONFIG_PLATFORM_PROVIDER=Other
export RCLONE_CONFIG_PLATFORM_ENV_AUTH=true
export RCLONE_CONFIG_PLATFORM_REGION=us-east-1
export RCLONE_CONFIG_PLATFORM_ENDPOINT=http://127.0.0.1:18333
export RCLONE_CONFIG_PLATFORM_FORCE_PATH_STYLE=true

kubectl port-forward -n seaweedfs \
    svc/seaweedfs-all-in-one 18333:8333 \
    > "$WORK_DIR/portforward.log" 2>&1 &

PF_PID=$!

sleep 3
kill -0 "$PF_PID"

echo "Checking S3 connectivity"

rclone lsd platform:velero

echo "Switching Velero storage to ReadOnly"

MODE_CHANGED=1

kubectl patch backupstoragelocation default \
    -n velero --type=merge \
    -p '{"spec":{"accessMode":"ReadOnly"}}'

# Allow controllers to observe the new access mode.
sleep 70

check_operations

mkdir -p "$PARTIAL/bucket"

echo "Listing source objects"

rclone lsf -R --files-only platform:velero \
    | LC_ALL=C sort > "$PARTIAL/source-objects.txt"

rclone size platform:velero \
    --json > "$PARTIAL/source-size.json"

echo "Exporting complete Velero bucket"

rclone copy platform:velero "$PARTIAL/bucket" \
    --transfers 4 \
    --checkers 4 \
    --retries 3 \
    --stats 5s \
    --progress

echo "Verifying object contents"

rclone check platform:velero "$PARTIAL/bucket" \
    --download \
    --checkers 4

echo "Verifying source object list"

rclone lsf -R --files-only platform:velero \
    | LC_ALL=C sort > "$PARTIAL/source-objects-after.txt"

cmp "$PARTIAL/source-objects.txt" \
    "$PARTIAL/source-objects-after.txt"

check_operations

echo "Restoring Velero access mode"

restore_mode
MODE_CHANGED=0

echo "Generating local checksums"

(
    cd "$PARTIAL"

    find . -type f ! -name SHA256SUMS \
        -exec sha256sum {} + > SHA256SUMS

    sha256sum -c SHA256SUMS
)

touch "$PARTIAL/COMPLETED"

mv -T "$PARTIAL" "$OUTPUT"

echo "Backup directory: $OUTPUT"

du -sh "$OUTPUT"

echo "===== VELERO S3 EXPORT COMPLETED ====="
