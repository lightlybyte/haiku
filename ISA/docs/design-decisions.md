
# HA64 Design Decisions
## Version 0.2

This document records the foundational decisions behind HA64.

## D001 — 64-bit architecture

Status: Accepted

HA64 uses a 64-bit architectural word.

Rationale:
- General-purpose computing.
- Large virtual address space.
- Modern operating-system compatibility.
- Large integer arithmetic.

## D002 — RISC instruction philosophy

Status: Accepted

HA64 uses a load/store RISC architecture.

Rationale:
- Predictable instruction decoding.
- Compiler-friendly semantics.
- Simpler hardware implementation.
- Regular register-based operations.

## D003 — Mixed instruction lengths

Status: Accepted

HA64 supports 32-bit base instructions and 64-bit extended instructions.

Rationale:
- Compact common instructions.
- Larger immediate values when necessary.
- Room for specialised operations.

## D004 — Unified virtual addressing

Status: Accepted

CPU and graphics execution share a unified virtual address space.

Rationale:
- Easier data sharing.
- Reduced address-space management complexity.
- More flexible heterogeneous computing.

This does not mandate unified physical memory or cache coherence.

## D005 — SIMD and SIMT

Status: Accepted

HA64 supports both explicit SIMD vector instructions and parallel SIMT execution.

Rationale:
- SIMD is useful for predictable data-parallel computation.
- SIMT is useful for large numbers of independent work-items.
- Both are relevant to graphics and compute.

## D006 — Implementation profiles

Status: Accepted

HA64 defines CPU, graphics and full implementation profiles.

Rationale:
- Avoid requiring graphics hardware in every CPU.
- Allow dedicated graphics implementations.
- Preserve a common architectural foundation.

## D007 — Little-endian memory

Status: Proposed

HA64 uses little-endian byte ordering.

Rationale:
- Simplifies interoperability with common software ecosystems.
- Consistent interpretation of multi-byte values.

## D008 — Fixed-width vector registers

Status: Proposed

The v0.2 baseline uses 256-bit vector registers.

Rationale:
- A manageable initial hardware target.
- Useful SIMD capacity.
- Simpler compiler and emulator implementation.

## D009 — Three privilege levels

Status: Proposed

HA64 uses user, supervisor and machine privilege levels.

Rationale:
- Supports protected operating systems.
- Provides firmware execution.
- Separates application and kernel privileges.

## D010 — Architectural independence

Status: Accepted

HA64 does not mandate a particular microarchitecture.

Implementations may use different pipelines, execution widths, scheduling mechanisms and cache designs, provided they preserve architectural semantics.
