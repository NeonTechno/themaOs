#!/usr/bin/env bash
# Run Thema OS in QEMU with serial output on stdout.
# Headless (no X/Wayland display) by default; set THEMA_WINDOW=1 to get a
# graphical window instead.
set -euo pipefail
cd "$(dirname "$0")/.."

QEMU=${QEMU:-qemu-system-x86_64}

DISPLAY_FLAGS=(-display none)
if [ "${THEMA_WINDOW:-0}" = "1" ] && [ -n "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ]; then
    DISPLAY_FLAGS=()
fi

EXTRA=()
# Local user-prefix toolchains (see docs/DEVELOPMENT.md) keep QEMU firmware
# outside the default search paths; add them when present.
for d in "$HOME/opt/usr/share/qemu" "$HOME/opt/usr/share/seabios" \
         "$HOME/opt/usr/lib/ipxe/qemu"; do
    [ -d "$d" ] && EXTRA+=("-L" "$d")
done

exec "$QEMU" -M q35 -m 512M -cdrom build/thema.iso \
    -serial stdio -no-reboot -no-shutdown \
    "${DISPLAY_FLAGS[@]}" "${EXTRA[@]}"
