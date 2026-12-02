# Thema OS

Security-first operating system for x86_64. Identity, capabilities,
authorization, and revocation are treated as system-level security
primitives, enforced at the point of resource access — never by the code
being authorized. See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

- Kernel: independently developed freestanding C17 + x86_64 assembly
- Boot: Limine boot protocol (pinned v12; fetched by script, not vendored)
- Target: QEMU first, real hardware later
- Docs: [Architecture](docs/ARCHITECTURE.md) ·
  [Threat model](docs/THREAT_MODEL.md) · [Roadmap](docs/ROADMAP.md) ·
  [Development](docs/DEVELOPMENT.md)

## Milestone 1 — boot + serial console

The kernel boots via Limine in 64-bit long mode, initializes COM1 serial,
prints the boot banner, reports the bootloader memory map, and halts
cleanly.

### Build and run

```bash
./tools/fetch_limine.sh   # one-time: pinned Limine binaries + protocol header
make                      # build/kernel.elf
make iso                  # build/thema.iso (BIOS + UEFI bootable)
make run                  # boot headless in QEMU, serial on stdout
make test                 # boot test: verifies serial markers, exits non-zero on failure
```

Toolchain prerequisites and a rootless install path are documented in
[docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

Expected serial output (abridged):

```
THEMA OS [DRP-capable kernel] v0.0.1
Milestone 1: boot + serial console
[memmap] base=0x0000000000100000 len=0x1FE37000 type=0
...
[memmap] usable memory: 510 MiB
[kernel] Milestone 1 complete. Halting.
```

### Verification checklist

- [x] `make kernel` builds `build/kernel.elf` warning-free (`-Wall -Wextra`)
- [x] `make iso` produces `build/thema.iso`; `limine bios-install` succeeds
- [x] Headless QEMU boot: banner, memory map, clean halt on serial
- [x] `make test` (automated boot test) passes
- [x] No triple fault; kernel halts with interrupts masked

## Milestone 1 results (Debian 13 / QEMU 10.0.13)

- Toolchain: host gcc 14.2 with freestanding flags (no x86_64-elf cross
  compiler in Debian 13), GNU ld 2.44, nasm 2.16.03, xorriso 1.5.6
- Boot test: PASS — banner, memory map, halt marker all present
- Known limitations: no interrupts, no memory allocator, no paging changes
  beyond the Limine mapping, serial only, BIOS+UEFI untested on real
  hardware

## Roadmap

See [docs/ROADMAP.md](docs/ROADMAP.md). Next: Milestone 2 — physical page
allocator, kernel heap, IDT/exceptions, timer.
