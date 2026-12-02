# Thema OS — Threat Model

Milestone 1 scope. This document is a living input to design decisions; every
milestone must revisit it.

## Assets

| ID | Asset | Value |
|----|-------|-------|
| A1 | Kernel code and data integrity | Total — compromise means loss of all guarantees |
| A2 | Memory isolation between principals | Total — foundation of all sandboxing |
| A3 | Capability state (future) | Total — capability table is the authority store |
| A4 | Credential material (future) | High — private keys, tokens, secrets |
| A5 | Boot chain integrity | High — a subverted boot invalidates everything downstream |
| A6 | Identity records (future) | High — identity is the root of the authorization chain |
| A7 | DRP attestation data (future) | Medium — spoofable attestations must not grant rights |

## Actors

| Actor | Trust level | Motivation |
|-------|-------------|------------|
| Legitimate user | Trusted for policy decisions, not for enforcement | Owns the machine |
| Local unprivileged process | Untrusted | Bugs or malice; escapes its namespace |
| Compromised application | Untrusted | Wants capabilities, credentials, or identity of others |
| Malicious/compromised AI agent | Untrusted | Prompt injection; confused-deputy behaviour; wants tool escalation |
| Compromised driver/service (future) | Untrusted outside its granted caps | Memory-corruption pivot into the kernel |
| Remote network attacker | Untrusted | Attacks listeners; forges DRP attestations |
| Malicious DRP node (future) | Untrusted | Forges status/attestation/revocation data |
| Physical attacker | Out of scope for Milestone 1 | Cold boot, DMA, hardware implants — revisit with storage/IO hardening |

## Trust boundaries

1. **Boot → kernel**: Limine hands over a memory map, hhdm, and framebuffer. The
   kernel must validate every pointer and structure it consumes (T2).
2. **Kernel → user space** (from Milestone 3): the syscall boundary. Default-deny;
   every capability checked at the point of use by the kernel, never by the caller.
3. **Process → process** (from Milestone 3): no shared writable memory without an
   explicit capability.
4. **OS → network** (from Milestone 6/7): untrusted bytes in; DRP attestations are
   evidence only, never authorization.

## Threat register

| ID | Threat | Severity | Status / Mitigation |
|----|--------|----------|---------------------|
| T1 | Stack overflow in boot path | Critical | Mitigated — fixed 64 KiB stack, no recursion, no dynamic allocation |
| T2 | Invalid/adversarial memory map from bootloader | Critical | Mitigated — bounds-checked iteration, all Limine responses NULL-checked |
| T3 | Serial output wedge or overflow | High | Mitigated — bounded transmit wait, no buffering, silent give-up |
| T4 | Kernel code execution from data pages | Critical | Partial — Limine maps the kernel read-only/executable as appropriate; explicit W^X in the Milestone 2 paging work |
| T5 | Physical memory exhaustion in early boot | Medium | Mitigated — Milestone 1 performs no allocations |
| T6 | Interrupt storm / unhandled exceptions | Medium | Open — interrupts stay masked until handlers exist (Milestone 2) |
| T7 | Information leak via serial | Low | Accepted for prototype; serial is a debug channel, revisit before any release |
| T8 | Capability forging or replay | Critical | Planned — capabilities live in kernel memory only; user space holds opaque 64-bit handles; forged IDs must fail closed |
| T9 | Privilege escalation via confused deputy | Critical | Planned — no ambient authority; every service acts only on caller-presented capabilities |
| T10 | Credential exfiltration by applications | Critical | Planned — credential broker performs operations, never exports keys |
| T11 | Malicious document hijacking an AI agent (prompt injection) | High | Planned — agents are untrusted principals: separate identity, task-scoped expiring capabilities, no ambient filesystem/network rights |
| T12 | Forged DRP attestation grants local rights | High | Planned — local policy evaluation is authoritative; DRP is a verification oracle, failure-closed, never boot-critical |
| T13 | Boot chain subversion (ISO/disk tampering) | High | Open — Limine chosen for maturity; measured boot / signed kernels deferred to Milestone 10 |

## Assumptions

- QEMU is a faithful emulation target for development; real-hardware quirks are
  handled as they appear, not assumed.
- The compiler toolchain is trusted. Reproducible builds (Milestone 10) address
  build-chain tampering.
- No secret material exists on the system yet; every credential-handling design
  (broker, storage, DRP) must be threat-modeled before it is implemented.

## Non-goals (Milestone 1)

- Side-channel resistance (Spectre-class).
- Physical/DMA attacks.
- Confidentiality of serial output.
