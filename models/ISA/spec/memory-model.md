
# HA64 Memory Model
## Version 0.2

## 1. Overview

HA64 implements a unified virtual address space for CPU and graphics execution.

The architecture separates:

- Virtual addressing.
- Physical memory placement.
- Cache coherence.
- Memory ordering.
- Access permissions.

Unified virtual addressing does not imply that all physical memory is identical or directly accessible with equal latency.

## 2. Addressing

Architectural virtual addresses are 64 bits wide.

Implementations may support fewer effective virtual address bits.

Unsupported address bits must be handled according to the implementation's address-canonicality rules.

Memory is byte-addressable.

Memory byte order is little-endian.

## 3. Physical memory domains

HA64 permits multiple physical memory domains.

Examples:

- System RAM.
- Dedicated graphics memory.
- Device memory.
- Non-coherent memory.
- Persistent memory.

The operating system manages virtual-to-physical mappings.

## 4. Access permissions

Memory mappings must define:

- Read permission.
- Write permission.
- Execute permission.
- Privilege accessibility.

Graphics execution must respect the same architectural protection requirements.

An invalid memory access raises an appropriate exception.

## 5. Memory alignment

Natural alignment is recommended.

The following are naturally aligned:

| Access         | Alignment |
| -------------- | --------: |
| 8-bit          |    1 byte |
| 16-bit         |   2 bytes |
| 32-bit         |   4 bytes |
| 64-bit         |   8 bytes |
| 256-bit vector |  32 bytes |

Misaligned access behaviour is profile-dependent in v0.2 and must be advertised by the implementation.

## 6. Memory ordering

HA64 defines five ordering modes:

| Mode       | Behaviour                                      |
| ---------- | ---------------------------------------------- |
| Relaxed    | Atomicity without additional ordering          |
| Acquire    | Orders subsequent accesses after the operation |
| Release    | Orders preceding accesses before the operation |
| AcqRel     | Both acquire and release                       |
| Sequential | Sequentially consistent ordering               |

The exact formal memory consistency model is not yet frozen.

## 7. CPU/graphics sharing

CPU and graphics execution may reference the same virtual memory allocation.

Applications may share buffers without requiring separate virtual addresses.

However, data visibility depends on the coherence capabilities of the implementation and the required synchronization operations.

## 8. Barriers

HA64 defines synchronization scopes:

- Lane.
- Wave.
- Workgroup.
- Device.

A barrier must specify both execution scope and memory visibility guarantees.

Workgroup barriers are convergent operations.

All participating work-items must satisfy the barrier's convergence requirements.

## 9. Atomic operations

Atomic operations must be indivisible with respect to other observers in their specified atomicity domain.

Atomic operations support ordering modes defined in this document.

The implementation must advertise supported atomic widths and memory domains.

## 10. Cache architecture

HA64 does not prescribe a specific cache hierarchy.

Implementations may use:

- Private CPU caches.
- Shared CPU caches.
- Graphics caches.
- Shared last-level caches.
- Dedicated texture caches.
- Non-coherent device caches.

The ISA defines observable memory behaviour, not cache topology.

## 11. Future specification work

The following remain open:

- Formal memory consistency model.
- Cache-coherence protocol requirements.
- Cache maintenance instructions.
- Memory domain identifiers.
- Virtual memory translation format.
- Page-table invalidation.
- Device memory ordering.
- Cross-agent atomicity guarantees.
