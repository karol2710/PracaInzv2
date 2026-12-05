#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CERT_DIR="$ROOT/desktop/site"

for cert in ca.cer ca.crt; do
    if [[ -f "$CERT_DIR/$cert" ]]; then
        chmod 644 "$CERT_DIR/$cert"
        echo "[OK] Nadano uprawnienia: $cert"
    else
        echo "[WARN] Brak pliku: $cert"
    fi
done

chmod 755 "$CERT_DIR"

echo "Publiczne certyfikaty CA są dostępne do odczytu."
