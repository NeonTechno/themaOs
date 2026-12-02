#!/usr/bin/env bash
# Headless QEMU boot test: build, boot, verify banner and halt message
# on the serial console. Exits non-zero on any missing marker.
set -euo pipefail
cd "$(dirname "$0")/.."

QEMU=${QEMU:-qemu-system-x86_64}
TIMEOUT=${TIMEOUT:-60}
ISO=${ISO:-build/thema.iso}

EXTRA=()
# Local user-prefix toolchains (see docs/DEVELOPMENT.md) keep QEMU firmware
# outside the default search paths; add them when present.
for d in "$HOME/opt/usr/share/qemu" "$HOME/opt/usr/share/seabios" \
         "$HOME/opt/usr/lib/ipxe/qemu"; do
    [ -d "$d" ] && EXTRA+=("-L" "$d")
done

[ -f "$ISO" ] || { echo "test_boot: $ISO missing; run 'make iso'" >&2; exit 1; }

LOG=$(mktemp)
trap 'rm -f "$LOG"' EXIT

timeout "$TIMEOUT" "$QEMU" -M q35 -m 512M -cdrom "$ISO" \
    -serial stdio -display none -no-reboot -no-shutdown \
    "${EXTRA[@]}" >"$LOG" 2>&1 || true

fail=0
check() {
    if grep -q "$1" "$LOG"; then
        echo "PASS: $2"
    else
        echo "FAIL: $2 (marker '$1' not found on serial)" >&2
        fail=1
    fi
}

check "THEMA OS \[DRP-capable kernel\]"  "boot banner on serial"
check "\[memmap\] usable memory"         "memory map report on serial"
check "Milestone 1 complete"             "clean kernel halt marker"

if [ "$fail" -ne 0 ]; then
    echo "--- captured serial output ---"
    sed -e 's/\x1b\[[0-9;]*[A-Za-z]//g' -e 's/\x1b\[[0-9;]*[A-Za-z]//g' "$LOG" | tail -40
    exit 1
fi
echo "Boot test OK"
