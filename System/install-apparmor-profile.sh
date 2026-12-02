
#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

PROFILE="platform-containerd-fixed"
SOURCE="$SCRIPT_DIR/$PROFILE"
TARGET="/etc/apparmor.d/$PROFILE"

EXPECTED_SHA="501b4c585ddd74000e3f4fbc393e2d17abcfbd71b9b7068d5022b8940e8f897f"

if [[ "$EUID" -ne 0 ]]; then
    echo "Run this script as root."
    exit 1
fi

if [[ ! -f "$SOURCE" ]]; then
    echo "Profile file not found."
    exit 1
fi

echo "$EXPECTED_SHA  $SOURCE" | sha256sum -c -

aa-status --enabled

echo "Checking AppArmor profile syntax..."
apparmor_parser -Q -K "$SOURCE"

echo "Installing AppArmor profile..."
install -o root -g root -m 0644 "$SOURCE" "$TARGET"

echo "Loading AppArmor profile..."
apparmor_parser -r -K "$TARGET"

grep -Fx "$PROFILE (enforce)" \
    /sys/kernel/security/apparmor/profiles

echo "$EXPECTED_SHA  $TARGET" | sha256sum -c -

echo "APPARMOR PROFILE INSTALLATION COMPLETED"
