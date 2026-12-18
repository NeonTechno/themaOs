# Thema OS — Roadmap

Milestones are incremental. A checkbox is marked done only after its acceptance
checks have been run and their results recorded.

## Milestone 0 — Architecture and repository [done]
- [x] Architecture, threat model, build system and pinned Limine setup.

## Milestone 1 — First boot [done]
- [x] Limine entry, serial console, panic path, memory-map reporting and QEMU boot test.

## Milestone 2 — Kernel foundations [active]
### Phase 2A — Memory bootstrap [implemented; CI/QEMU verification pending]
- [x] Physical frame allocator over Limine usable ranges (32 GiB managed ceiling).
- [x] Reserve low memory and all non-usable map classes.
- [x] Reject unaligned, reserved, out-of-range and double-free page releases.
- [x] Fixed 256 KiB bootstrap heap with 16-byte alignment, splitting and coalescing.
- [x] Boot-time self-checks for allocator and heap invariants.
- [ ] Execute clean build and QEMU integration checks in CI.
### Phase 2B — CPU and interrupt foundation [planned]
- [ ] CPUID feature discovery and safe CPU feature initialization.
- [ ] IDT, exception stubs, diagnostic register frame and fatal exception path.
- [ ] PIC/APIC interrupt-controller abstraction and bounded handlers.
- [ ] PIT/APIC timer and monotonic tick counter.
### Phase 2C — Virtual memory [planned]
- [ ] Inspect and document Limine-provided mappings before modifying CR3.
- [ ] Page-table management, page-fault diagnostics, permission enforcement.
- [ ] W^X policy and explicit kernel/user address-space design.

## Milestone 3 — Processes and security foundations [planned]
- [ ] Kernel objects, threads, scheduler, IPC, user address spaces and syscalls.
- [ ] Identity types and opaque capability handles.

## Milestone 4 — Capability engine [planned]
- [ ] Kernel-only minting, scoped rights, expiry, revocation and attenuation.
- [ ] Negative tests for forged, expired, revoked and unauthorized capabilities.

## Milestone 5 — Protected services [planned]
- [ ] IPC, credential broker, identity service, secure storage and sandbox baseline.

## Milestone 6 — Networking [planned]
- [ ] Virtio networking and capability-gated user-space network stack.

## Milestone 7 — DRP integration [planned]
- [ ] Inspect real DRP repositories/specification before implementing adapters.
- [ ] Isolated user-space client, local signature verification, TTL cache and offline policy.

## Milestone 8 — AI agent environment [planned]
- [ ] Distinct agent identities, isolation, task-scoped capabilities, audit and approval gates.

## Milestone 9 — Graphical environment [planned]
- [ ] Framebuffer abstraction and untrusted user-space compositor.

## Milestone 10 — Hardening and release [planned]
- [ ] Security review, reproducible builds, emulator regression and real-hardware validation.
