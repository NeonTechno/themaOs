# Thema OS — Development Guide

## Toolchain
On Debian/Ubuntu:
```bash
sudo apt-get update
sudo apt-get install -y build-essential nasm make python3 qemu-system-x86 xorriso
```
The build uses freestanding host GCC/LD flags by default. A compatible
x86_64-elf cross toolchain may be selected with `make CC=... LD=...`.

## Limine
Run `./tools/fetch_limine.sh` to fetch the pinned Limine v12.11.3 binaries and
matching C protocol header. These generated dependencies are gitignored.

## Build and test
```bash
make clean
make
make iso
make test
```
The compiler uses `-Wall -Wextra -Werror`. The QEMU integration test checks
the serial boot banner, Limine memory map, physical allocator self-checks,
heap self-checks and clean completion marker.

## Phase 2A memory design
The physical allocator manages at most 32 GiB using two static bitmaps:
allocation state and eligibility. Only complete pages from
`LIMINE_MEMMAP_USABLE` are eligible. Low memory, kernel/module memory,
bootloader-reclaimable memory, framebuffer/MMIO and other reserved types
remain unavailable. The allocator does not yet provide paging or map frames.

The 256 KiB heap is a bootstrap arena in the kernel image's BSS. It is
single-core/single-thread only; do not call it concurrently or from interrupt
context. It is not a substitute for a virtual-memory-backed general heap.

## Debug
```bash
qemu-system-x86_64 -M q35 -m 512M -cdrom build/thema.iso \
  -serial stdio -display none -no-reboot -no-shutdown -s -S
gdb build/kernel.elf
(gdb) target remote :1234
(gdb) b kernel_main
(gdb) c
```

## Safety rules
- Do not enable interrupts before a complete IDT and controller setup exists.
- Do not replace CR3 until the current Limine mappings and all live objects
  have been accounted for.
- Do not use the bootstrap heap in interrupt context or concurrently.
- Do not free memory merely because it is reclaimable; add explicit lifecycle
  handling before releasing bootloader-owned regions.
