# Thema OS — Roadmap

Order is deliberate: each milestone depends on the previous one. Do not skip
ahead; harden and test before widening scope. Status: **[done] / [active] /
[planned]**.

## Milestone 0 — Architecture and repository **[done]**

- [x] Inspect environment and toolchain (Debian 13, gcc/nasm/ld/qemu/xorriso)
- [x] Inspect existing repository state (boot + serial console from earlier work)
- [x] Document architecture (docs/ARCHITECTURE.md)
- [x] Threat model (docs/THREAT_MODEL.md)
- [x] Build system: make / iso / run / debug / test / clean
- [x] Pinned, reproducible Limine fetch (tools/fetch_limine.sh)

## Milestone 1 — First boot **[done]**

- [x] Kernel entry via Limine boot protocol (64-bit long mode entry stub)
- [x] Serial console (COM1, 8N1, bounded waits)
- [x] Boot banner on serial
- [x] Panic mechanism (panic_at with file/line)
- [x] Memory map report from bootloader
- [x] Bootable ISO (BIOS + UEFI El Torito, limine bios-install)
- [x] Headless QEMU boot verified; automated boot test (make test)

## Milestone 2 — Kernel foundations **[planned]**

- [ ] CPU init: CPUID report, CPU feature flags, SSE enablement
- [ ] GDT (TSS reserved), IDT, exception handlers with register dump
- [ ] Timer: PIT calibration or ACPI PM timer, monotonic uptime
- [ ] Physical page allocator over the Limine memory map
- [ ] Higher-half page tables, explicit W^X kernel mapping (closes T4)
- [ ] Kernel heap (free-list or slab) — prerequisite for kernel objects

## Milestone 3 — Process and security foundations **[planned]**

- [ ] Kernel object model (typed, refcounted kernel objects)
- [ ] Threads/processes, per-task kernel stacks, context switch
- [ ] Round-robin scheduler on the timer interrupt
- [ ] Isolated user address spaces, ring-3 transition
- [ ] Syscall entry (syscall/sysret) and minimal dispatch table
- [ ] Identity types (user, device, application, process, service, AI agent)
- [ ] Capability representation in kernel memory; opaque handles to user space

## Milestone 4 — Capability engine **[planned]**

- [ ] Capability minting (kernel-only), resource + operation scoping
- [ ] Expiration against the monotonic clock
- [ ] Revocation bitmap, O(1) check at point of use
- [ ] Restricted delegation (attenuation only; no rights amplification)
- [ ] Authorization audit log
- [ ] Negative tests: forged handles, expired caps, revoked caps,
      delegation attempts, unauthorized syscalls (must all fail closed)

## Milestone 5 — Protected services **[planned]**

- [ ] IPC primitives between isolated services
- [ ] Credential broker (sign/verify/mac without exporting keys)
- [ ] Identity service (key handles, rotation policy, recovery)
- [ ] Secure storage interface (per-namespace isolation)
- [ ] Application sandbox baseline (namespaces + capability grants)

## Milestone 6 — Networking **[planned]**

- [ ] Network device abstraction (virtio-net first)
- [ ] Network stack as user-space service with capability-gated sockets
- [ ] TCP/IP subset sufficient for the DRP client
- [ ] Cryptographic device identity (hardware-backed where available)

## Milestone 7 — DRP integration **[planned]**

- [ ] Inspect real DRP repos/spec before writing any adapter code
- [ ] DRP client as isolated user-space service (never in the kernel)
- [ ] Attestation verification (local signature verification, caching, TTL)
- [ ] PoST/PoAT handling strictly as the protocol defines
- [ ] Revocation feed handling
- [ ] Failure policy: boot and login never depend on DRP availability
- [ ] Mock DRP service for tests; multi-node emulation later

## Milestone 8 — AI agent environment **[planned]**

- [ ] Agent identity distinct from user identity (no inheritance)
- [ ] Sandboxed execution with resource limits
- [ ] Task-scoped, expiring capability grants
- [ ] Restricted tool surface; human approval gate for sensitive operations
- [ ] Full audit trail of agent actions

## Milestone 9 — Graphical environment **[planned]**

- [ ] Display driver abstraction (Limine framebuffer is already available)
- [ ] Graphics/compositor as untrusted user-space service
- [ ] Windowing with capability-mediated input and display access

## Milestone 10 — Hardening and release **[planned]**

- [ ] Security review against docs/THREAT_MODEL.md
- [ ] Reproducible builds
- [ ] Regression suite: unit + integration + emulator boot tests
- [ ] ISO validation on QEMU and real hardware
- [ ] Release process and documentation freeze
