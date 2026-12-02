#!/usr/bin/env bash

set -Eeuo pipefail

umask 077

export GPG_TTY="$(tty)"

ROOT="/var/backups/platform"
API_DIR="/home/mainnode/PracaInzv2/API"
STAMP="$(date -u +%Y%m%dT%H%M%SZ)"

OUTPUT_DIR="$ROOT/disaster-recovery"

mkdir -p "$OUTPUT_DIR"
chmod 700 "$OUTPUT_DIR"

# Prevent concurrent DR exports.
exec 9>/run/lock/platform-disaster-recovery.lock
flock -n 9 || exit 1

WORK_DIR="$(mktemp -d /dev/shm/platform-dr.XXXXXX)"

OUTPUT="$OUTPUT_DIR/platform-disaster-recovery-$STAMP.tar.gz.gpg"

cleanup() {
    rm -rf -- "$WORK_DIR"
    rm -f -- "$OUTPUT.part"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

echo "===== PLATFORM DISASTER RECOVERY ====="

latest_completed() {
    find "$1" \
        -mindepth 2 \
        -maxdepth 2 \
        -type f \
        -name COMPLETED \
        -printf '%h\n' \
        | sort | tail -1
}

PG_BACKUP="$(latest_completed "$ROOT/postgresql")"
VELERO_BACKUP="$(latest_completed "$ROOT/velero-s3")"

RKE2_BACKUP="$ROOT/rke2/20261129T212612Z"

SECRETS_BACKUP="$(find "$ROOT/secrets" \
    -maxdepth 1 -type f \
    -name '*.tar.gz.gpg' \
    | sort | tail -1)"

test -n "$PG_BACKUP"
test -n "$VELERO_BACKUP"
test -n "$SECRETS_BACKUP"

test -d "$RKE2_BACKUP"
test -f "$SECRETS_BACKUP.sha256"

echo "Selected backups:"
echo "PostgreSQL: $PG_BACKUP"
echo "Velero:     $VELERO_BACKUP"
echo "RKE2:       $RKE2_BACKUP"
echo "Secrets:    $SECRETS_BACKUP"

verify_backup() {
    (
        cd "$1"
        sha256sum --quiet -c SHA256SUMS
    )
}

echo "Verifying PostgreSQL backup"
verify_backup "$PG_BACKUP"

echo "Verifying Velero backup"
verify_backup "$VELERO_BACKUP"

echo "Verifying RKE2 backup"
verify_backup "$RKE2_BACKUP"

echo "Verifying encrypted secrets"

(
    cd "$ROOT/secrets"
    sha256sum -c "$(basename "$SECRETS_BACKUP").sha256"
)

echo "Preparing archive contents"

mkdir -p "$WORK_DIR"/{postgresql,rke2,velero-s3,secrets,integrity-tests,scripts}

cp -a "$PG_BACKUP" "$WORK_DIR/postgresql/"
cp -a "$RKE2_BACKUP" "$WORK_DIR/rke2/"
cp -a "$VELERO_BACKUP" "$WORK_DIR/velero-s3/"

cp -a "$SECRETS_BACKUP" \
    "$SECRETS_BACKUP.sha256" \
    "$WORK_DIR/secrets/"

cp -a "$ROOT/integrity-tests/." \
    "$WORK_DIR/integrity-tests/"

for SCRIPT in \
    postgres-backup.sh \
    platform-secrets-export.sh \
    platform-velero-export.sh \
    platform-disaster-recovery.sh
do
    install -m 700 \
        "$API_DIR/$SCRIPT" \
        "$WORK_DIR/scripts/$SCRIPT"
done

install -m 600 \
    /etc/systemd/system/platform-postgres-backup.service \
    "$WORK_DIR/scripts/"

install -m 600 \
    /etc/systemd/system/platform-postgres-backup.timer \
    "$WORK_DIR/scripts/"

cat > "$WORK_DIR/RECOVERY.md" <<EOF
# Platform Disaster Recovery

Archive created: $STAMP
API version: 0.9

## Platform components

- RKE2: v1.36.5+rke2r1
- PostgreSQL: 17
- Velero: 1.19.0
- Velero AWS Plugin: 1.15.0
- SeaweedFS: 4.54
- Longhorn encrypted StorageClass: platform-storageclass
- S3 bucket: velero

## Selected backups

PostgreSQL: $(basename "$PG_BACKUP")
RKE2: $(basename "$RKE2_BACKUP")
Velero: $(basename "$VELERO_BACKUP")
Secrets: $(basename "$SECRETS_BACKUP")

## Recovery information

1. Decrypt the archive in a protected environment.
2. Verify SHA256SUMS before using any backup.
3. Recover RKE2 using the matching etcd snapshot
   and original RKE2 server token.
4. Recover required encryption keys and credentials.
5. Restore the complete Velero S3 bucket, preserving
   all original object paths.
6. Restore PostgreSQL global roles and databases
   into a clean, compatible PostgreSQL instance.
7. Recover client workloads and persistent data.
8. Verify database integrity, PVC checksums,
   network isolation, RBAC and TLS.

Do not restore over a running production cluster
without a separate recovery plan.

The backup components were captured independently.
This archive is not an atomic cluster-wide snapshot.

The nested secrets archive requires its own passphrase.

Full bare-metal recovery from this archive has
not yet been tested.

PostgreSQL currently uses a temporary AppArmor
Unconfined workaround.
EOF

echo "Generating archive checksums"

(
    cd "$WORK_DIR"

    find . -type f ! -path './SHA256SUMS' \
        -exec sha256sum {} + > SHA256SUMS

    sha256sum --quiet -c SHA256SUMS
)

echo "Archive contents:"
du -sh "$WORK_DIR"/*

echo "Encrypting archive with AES-256"

tar -czf - -C "$WORK_DIR" . \
    | gpg \
        --symmetric \
        --cipher-algo AES256 \
        --output "$OUTPUT.part"

test -s "$OUTPUT.part"

mv "$OUTPUT.part" "$OUTPUT"

(
    cd "$OUTPUT_DIR"

    sha256sum "$(basename "$OUTPUT")" \
        > "$(basename "$OUTPUT").sha256"
)

echo "Encrypted archive:"
ls -lh "$OUTPUT" "$OUTPUT.sha256"

echo "===== DISASTER RECOVERY ARCHIVE COMPLETED ====="
