
# HA64
### Haiku Architecture 64

**HA64** is a 64-bit RISC instruction set architecture designed for general-purpose computing and parallel graphics processing.

It provides a shared architectural foundation for CPUs, integrated graphics processors, and dedicated graphics accelerators.

> One architecture. Multiple execution capabilities.

---

## Architecture

| Property                   | Specification                 |
| -------------------------- | ----------------------------- |
| Architecture               | HA64                          |
| Full name                  | Haiku Architecture 64         |
| Version                    | 0.2                           |
| Architecture class         | 64-bit RISC                   |
| Endianness                 | Little-endian                 |
| Base instruction width     | 32-bit                        |
| Extended instruction width | 64-bit                        |
| GPR count                  | 32                            |
| GPR width                  | 64-bit                        |
| FP registers               | 32                            |
| Vector registers           | 32 × 256-bit                  |
| Predicate registers        | 16                            |
| Graphics registers         | 16                            |
| Addressing                 | Unified virtual address space |
| Vector execution           | SIMD                          |
| Parallel execution         | SIMT                          |
| Privilege levels           | 3                             |

## Design objectives

HA64 aims to provide:

- A clean and extensible RISC instruction set.
- Native 64-bit integer computation.
- Efficient vector and floating-point operations.
- Native parallel execution semantics.
- CPU and graphics interoperability.
- Unified virtual addressing.
- Defined atomic and synchronization operations.
- A practical compiler and operating-system ecosystem.

## Instruction families

| Family  | Description                  |
| ------- | ---------------------------- |
| HA64-I  | Integer instructions         |
| HA64-C  | Control flow                 |
| HA64-M  | Memory operations            |
| HA64-FP | Floating-point operations    |
| HA64-V  | SIMD vector operations       |
| HA64-G  | Parallel graphics operations |
| HA64-A  | Atomic operations            |
| HA64-S  | Privileged system operations |

## Implementation profiles

### HA64-C
General-purpose CPU implementation.

### HA64-G
Parallel graphics and compute implementation.

### HA64-FULL
Complete CPU and graphics implementation.

Implementations advertise their supported capabilities through architectural identification registers.

## Repository structure

```text
ha64/
├── README.md
├── LICENSE
├── spec/
│   ├── HA64-v0.2.md
│   ├── encoding.md
│   ├── opcodes.csv
│   ├── registers.md
│   ├── memory-model.md
│   └── privilege.md
├── docs/
│   ├── design-decisions.md
│   └── roadmap.md
└── examples/
    ├── hello.ha
    ├── vector-add.ha
    └── compute-square.ha
```

## Specification status

HA64 v0.2 is an experimental architectural draft.

The opcode allocation and encoding conventions are proposed architectural definitions. Instruction semantics, exception behaviour, memory consistency, ABI details and implementation requirements remain subject to further formalisation and verification.

Do not assume that an HA64 v0.2 binary is compatible with future versions.

## Development principles

1. Architectural behaviour must be deterministic wherever specified.
2. Implementations must not silently change instruction semantics.
3. Reserved encodings must remain reserved.
4. Extensions must be explicitly advertised.
5. Hardware implementations must preserve architectural memory protection.
6. Compiler and emulator implementations must follow the same specification.

## Future development

See [`docs/roadmap.md`](docs/roadmap.md).

## License

See `LICENSE`.
