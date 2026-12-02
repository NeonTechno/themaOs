#!/usr/bin/env bash
# Fetch pinned Limine binaries and the C protocol header.
# Populates:
#   tools/limine-bin/            bootloader binaries + host tool (built locally)
#   src/boot/limine-c-protocol/  limine.h (C protocol header)
# Both paths are gitignored; run this once per fresh checkout.
set -euo pipefail
cd "$(dirname "$0")/.."

LIMINE_VERSION=12.11.3
LIMINE_BIN=tools/limine-bin
LIMINE_PROTO=src/boot/limine-c-protocol
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

if [ ! -f "$LIMINE_BIN/limine-bios.sys" ]; then
    echo ">> Downloading Limine $LIMINE_VERSION binary release"
    python3 - "$TMP/limine-bin.tar.gz" <<'PY'
import sys, urllib.request
url = "https://github.com/Limine-Bootloader/Limine/releases/download/v12.11.3/limine-binary.tar.gz"
urllib.request.urlretrieve(url, sys.argv[1])
PY
    mkdir -p "$LIMINE_BIN"
    tar -xzf "$TMP/limine-bin.tar.gz" -C "$LIMINE_BIN" --strip-components=1
fi

if [ ! -x "$LIMINE_BIN/limine" ]; then
    echo ">> Building the limine host tool"
    make -C "$LIMINE_BIN" limine
fi

if [ ! -f "$LIMINE_PROTO/limine.h" ]; then
    echo ">> Fetching the Limine C protocol header"
    python3 - "$TMP/limine-src.tar.gz" <<'PY'
import sys, urllib.request
url = "https://github.com/Limine-Bootloader/Limine/releases/download/v12.11.3/limine-12.11.3.tar.gz"
urllib.request.urlretrieve(url, sys.argv[1])
PY
    mkdir -p "$LIMINE_PROTO"
    tar -xzf "$TMP/limine-src.tar.gz" -C "$TMP" \
        "limine-$LIMINE_VERSION/limine-protocol/include/limine.h"
    cp "$TMP/limine-$LIMINE_VERSION/limine-protocol/include/limine.h" "$LIMINE_PROTO/"
fi

echo ">> Limine $LIMINE_VERSION ready"
