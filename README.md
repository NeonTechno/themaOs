# Thema OS

Security-first independently developed x86_64 operating system. Identity,
capabilities, authorization and revocation are intended to become kernel-level
security primitives. See [architecture](docs/ARCHITECTURE.md).

- Kernel: freestanding C17 + x86_64 assembly
- Boot: Limine protocol (pinned v12)
- Initial target: QEMU; physical hardware validation later

## Current state

Milestone 1 provides Limine boot, COM1 serial output and panic diagnostics.

Phase 2A adds:
- A physical frame allocator over Limine's usable memory ranges, with a 32 GiB
  management ceiling. Non-usable ranges and the first MiB remain reserved.
- A fixed 256 KiB bootstrap heap with 16-byte alignment, block splitting and
  adjacent-free-block coalescing.
- Boot-time checks for allocation/free accounting, alignment, double frees and
  heap coalescing.

This is not yet a complete Phase 2. IDT/exception handling, interrupt
controllers, timer, and controlled page-table management remain future work.
The bootstrap heap is a static early-kernel arena, not a demand-mapped heap.

## Build

```bash
./tools/fetch_limine.sh
make clean
make
make iso
make test
```

Dependencies and debugging instructions: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).
