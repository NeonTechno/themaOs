# Thema OS — Development Guide

## 1. Toolchain

Tested on Debian 13 (trixie), x86_64 host.

### Native install (Ubuntu/Debian with root)

```bash
sudo apt install -y build-essential nasm make python3 \
    qemu-system-x86 xorriso
```

Notes:
- Debian 13 no longer ships a `gcc-x86_64-elf` cross-compiler. The build
  defaults to the host `gcc`/`ld` with freestanding flags (`-ffreestanding
  -m64 -mno-red-zone -mcmodel=kernel -fno-pie`). If you have a real cross
  prefix, use it: `make CC=x86_64-elf-gcc LD=x86_64-elf-ld`.
- `gdb` is optional (`sudo apt install -y gdb`); use a `x86_64` gdb variant
  when available for kernel debugging.

### Rootless install (containers, restricted CI)

The build only needs unprivileged tools; everything can live in a user
prefix (`$HOME/opt`):

1. Fetch the .deb files (e.g. via `apt-get --print-uris install
   qemu-system-x86 nasm xorriso` against a user-local apt state, download
   them, then `dpkg-deb -x <deb> $HOME/opt`).
2. Export:
   ```bash
   export PATH="$HOME/opt/usr/bin:$PATH"
   export LD_LIBRARY_PATH="$HOME/opt/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
   ```
3. QEMU firmware lives outside the default search path in this setup;
   `tools/run_qemu.sh` and `tools/test_boot.sh` add `-L` flags for
   `$HOME/opt/usr/share/{qemu,seabios}` and `$HOME/opt/usr/lib/ipxe/qemu`
   automatically when present.

## 2. Limine

The bootloader is pinned and fetched into gitignored paths:

```bash
./tools/fetch_limine.sh
```

This populates `tools/limine-bin/` (bootloader binaries + host tool) and
`src/boot/limine-c-protocol/limine.h` (C boot protocol header). Version is
pinned in the script; bump it deliberately and re-test both BIOS and UEFI
boot paths.

The boot configuration is `src/boot/limine.conf` — Limine 9+ dropped the
legacy `limine.cfg` format; use the `key: value` syntax only.

## 3. Build

```bash
make            # or: make kernel   -> build/kernel.elf
make iso        # -> build/thema.iso (BIOS + UEFI bootable)
make clean
```

Warnings are errors by policy; the build must stay warning-free.

## 4. Run

```bash
make run        # headless QEMU, serial on stdout
THEMA_WINDOW=1 make run   # graphical window (needs a display)
```

Exit QEMU with `Ctrl+C` from the host.

## 5. Test

```bash
make test       # builds the ISO, boots headless, verifies serial markers
```

`tools/test_boot.sh` fails if the banner, memory-map report, or the clean
halt marker are missing. Boot tests are the integration tier; add unit tests
(host-compiled, no emulation) as kernel subsystems with portable logic
appear (capability engine, parsers, allocators).

## 6. Debug

```bash
qemu-system-x86_64 -M q35 -m 512M -cdrom build/thema.iso \
    -serial stdio -display none -no-reboot -no-shutdown -s -S &
gdb build/kernel.elf
(gdb) target remote :1234
(gdb) b kernel_main
(gdb) c
```

A triple fault usually shows as an immediate reboot loop (remove
`-no-reboot` to see it); use `-d int -D qemu.log` to trace faults.

## 7. Kernel layout

```
src/boot/             entry stub (NASM), linker script, limine.conf
src/kernel/core/      freestanding C kernel: console, panic, kernel_main
src/kernel/include/   kernel headers
```

Conventions:
- Fixed-width types only (`u64`, `i32`, ...) from `kernel/types.h`.
- No libc; no dynamic allocation before the heap exists (Milestone 2).
- Every bootloader-provided pointer is validated before use.
- Bounded loops on all hardware waits; a wedged device must not hang the
  kernel.
- Panics are fatal and print file/line (`PANIC("...")`).

## 8. Commit checklist

1. `make clean && make test` (fresh full build + boot test)
2. Warning-free compile
3. `git diff --check`; review the full diff
4. No secrets, no binary blobs in-tree (`tools/limine-bin/` and
   `src/boot/limine-c-protocol/` stay gitignored)
5. Update docs when behaviour or architecture changes
