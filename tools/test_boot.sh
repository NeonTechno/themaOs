#!/usr/bin/env bash
# Headless QEMU integration test for boot and Phase 2A memory foundations.
set -euo pipefail
cd "$(dirname "$0")/.."

QEMU=${QEMU:-qemu-system-x86_64}
TIMEOUT=${TIMEOUT:-60}
ISO=${ISO:-build/thema.iso}
EXTRA=()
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
    if grep -q "$1" "$LOG"; then echo "PASS: $2"
    else echo "FAIL: $2 (marker '$1' not found)" >&2; fail=1; fi
}
check "THEMA OS \\[DRP-capable kernel\\]" "boot banner"
check "\\[memmap\\] usable memory" "Limine memory map"
check "\\[pmm\\].*PASS" "physical allocator self-checks"
check "\\[heap\\].*PASS" "kernel heap self-checks"
check "Phase 2A memory foundations complete" "safe completion marker"

if [ "$fail" -ne 0 ]; then
    echo "--- captured QEMU output ---"
    tail -60 "$LOG"
    exit 1
fi
echo "QEMU boot and memory tests OK"
