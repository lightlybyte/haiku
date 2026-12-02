# `.lightly Haiku`
### A heterogeneous, software-defined gaming APU architecture

> **Project status:** Architecture / Research / Early Development  
> **Organisation:** `.lightly`  
> **Primary objective:** Design an extensible gaming-oriented APU platform with a native instruction set, integrated graphics architecture, and full-system compatibility for foreign processor architectures.

---

## 1. Overview

`.lightly Haiku` is a proposed family of heterogeneous accelerated processing units (APUs) designed around a tightly integrated CPU, GPU, memory subsystem, and programmable system infrastructure.

The project aims to explore an alternative to conventional PC processor architectures by combining:

- A native 64-bit RISC-based CPU architecture.
- An integrated SIMT graphics and compute processor.
- A shared memory architecture.
- Hardware-level acceleration and dedicated media processing.
- A firmware platform capable of initialising and managing the system.
- A full-system instruction translation environment for x86-64 and AArch64 guest operating systems.
- An extensible firmware and virtual-device ecosystem for hardware manufacturers.

The central design philosophy is to provide a cohesive hardware/software platform rather than designing an isolated processor.

Haiku is intended primarily for desktop gaming, general-purpose computing, graphics workloads, and software compatibility.

**Important:** Specifications and capabilities described in this document are engineering objectives, not claims of completed silicon or validated performance.

---

## 2. Product family

The Haiku product family uses a tier-generation-model identification system.

### Naming convention

```text
.lightly Haiku [TIER] [GENERATION][MODEL]
```

Example:

```text
.lightly Haiku 5 1000
```

| Field | Meaning |
|---|---|
| `5` | Product performance tier |
| `10` | Product generation |
| `00` | Individual model identifier |

### Planned product tiers

| Tier | Target market | Primary objective |
|---|---|---|
| Haiku 3 | Entry-level | Affordable integrated gaming |
| Haiku 5 | Mainstream | Balanced CPU/GPU performance |
| Haiku 7 | Enthusiast | Higher graphics and compute throughput |
| Haiku 9 | Flagship | Maximum platform capabilities |

The tier system describes the intended market position, not CPU core count.

---

## 3. Hardware architecture

### 3.1 Architectural overview

The proposed architecture uses a monolithic SoC design.

```text
                 .lightly Haiku APU
                         |
       +-----------------+-----------------+
       |                 |                 |
   CPU COMPLEX       GPU COMPLEX       SYSTEM IP
       |                 |                 |
   RV64 CPU           SIMT Units       Interrupt Ctrl
   Integer ALU        Rasterisation    DMA Engine
   Register File      Texture Units    I/O Controller
   Load / Store       Compute Units    Timers
   Branch Unit        Framebuffer      Media Engine
       |                 |                 |
       +-----------------+-----------------+
                         |
                  MEMORY FABRIC
                         |
                 Shared Memory Space
                         |
                    DDR5 IMC
                         |
                    System RAM
```

### 3.2 CPU complex

The CPU is intended to implement a 64-bit RISC-V-derived instruction set architecture.

Initial architectural targets:

- RV64 execution environment.
- 64-bit integer datapath.
- 32 general-purpose integer registers.
- 64-bit arithmetic and logical operations.
- Branch prediction.
- Load/store execution.
- Privileged execution modes.
- Control and status registers.
- Memory protection and virtual memory.
- Interrupt and exception handling.
- Atomic operations.
- Optional vector and floating-point extensions.

The initial CPU implementation should prioritise correctness and architectural completeness before aggressive microarchitectural optimisation.

#### CPU development milestones

- [ ] Implement RV64I instruction decoding.
- [ ] Implement register-file architecture.
- [ ] Implement 64-bit ALU.
- [ ] Implement arithmetic and logical operations.
- [ ] Implement immediate generation.
- [ ] Implement branch and jump execution.
- [ ] Implement load/store unit.
- [ ] Implement instruction and data memory interfaces.
- [ ] Implement exception handling.
- [ ] Implement CSR functionality.
- [ ] Implement privileged execution modes.
- [ ] Implement memory protection.
- [ ] Implement virtual memory.
- [ ] Implement atomic instructions.
- [ ] Evaluate RV64GC compatibility.
- [ ] Develop performance counters.
- [ ] Investigate out-of-order execution.
- [ ] Investigate simultaneous multithreading.

### 3.3 GPU complex

Haiku's integrated GPU is intended to use a SIMT (Single Instruction, Multiple Threads) execution model.

The objective is to provide programmable graphics and general-purpose compute capabilities without requiring a discrete graphics processor for the baseline system.

Proposed GPU subsystems:

- Command processor.
- Compute-unit scheduler.
- SIMT execution units.
- Register files.
- Wavefront/warp execution management.
- Scalar and vector execution.
- Texture sampling units.
- Rasterisation pipeline.
- Render-output operations.
- Framebuffer management.
- Display controller.
- DMA integration.

#### GPU development milestones

- [ ] Define GPU instruction set.
- [ ] Define execution model.
- [ ] Implement command processor.
- [ ] Implement compute-unit architecture.
- [ ] Implement thread and execution-group scheduling.
- [ ] Implement vector arithmetic.
- [ ] Implement shared/local memory.
- [ ] Implement global memory access.
- [ ] Implement synchronisation primitives.
- [ ] Implement compute dispatch.
- [ ] Implement framebuffer.
- [ ] Implement rasterisation.
- [ ] Implement texture sampling.
- [ ] Implement graphics command submission.
- [ ] Implement display output.
- [ ] Investigate Vulkan compatibility.
- [ ] Develop GPU debugging and profiling infrastructure.

### 3.4 Memory subsystem

The initial design direction is a shared-memory architecture.

The CPU and GPU should be able to access system memory through a common memory fabric.

Initial design targets:

| Component | Direction |
|---|---|
| Memory technology | DDR5 |
| Memory topology | Shared CPU/GPU memory |
| Physical integration | Monolithic |
| Memory controller | Integrated |
| Addressing | 64-bit architectural addressing |
| Coherency | Defined CPU/GPU coherency model |

A distinction must be maintained between architectural address width, implemented physical address width, and actual memory capacity.

#### Memory milestones

- [ ] Define physical memory map.
- [ ] Define virtual address architecture.
- [ ] Implement memory controller model.
- [ ] Implement memory arbitration.
- [ ] Define CPU/GPU coherency rules.
- [ ] Implement cache hierarchy.
- [ ] Define cache-coherency protocol.
- [ ] Implement DMA access.
- [ ] Implement memory protection.
- [ ] Investigate memory compression.
- [ ] Evaluate bandwidth and latency characteristics.

---

## 4. `.lightly BIOS`

### 4.1 Overview

`.lightly BIOS` is the proposed firmware platform for Haiku.

It is intended to provide hardware initialisation, system boot management, architecture translation initialisation, virtual machine creation, and manufacturer extensibility.

Unlike a conventional minimal boot ROM, the platform is designed around a small firmware bootstrap and a larger native runtime.

The physical firmware and translation environment are separate components.

### 4.2 Boot architecture

```text
                 SYSTEM RESET
                      |
                      v
               PHYSICAL BOOT ROM
                      |
                      v
             HARDWARE INITIALISATION
                      |
                      v
              LIGHTLY BIOS CORE
                      |
                      v
             RUNTIME LOADER
                      |
                      v
           NATIVE TRANSLATION RUNTIME
                      |
                      v
               VIRTUAL MACHINE
                      |
                      v
              VIRTUAL FIRMWARE
                      |
                      v
                GUEST BOOTLOADER
                      |
                      v
                GUEST OPERATING
                    SYSTEM
```

The physical boot ROM executes directly on the native processor.

The larger translation runtime is loaded from flash or storage and operates as native software.

Virtual firmware provides the boot environment expected by the guest operating system.

### 4.3 Firmware responsibilities

**Physical firmware:**

- CPU and platform initialisation.
- Memory initialisation.
- Hardware discovery.
- Boot device discovery.
- Firmware configuration.
- Security and integrity verification.
- Runtime loading.
- Firmware update mechanisms.

**Native runtime:**

- Virtual machine creation.
- Guest CPU state management.
- Architecture translation.
- Virtual memory management.
- Virtual interrupt management.
- Virtual device management.
- Guest firmware execution.
- Guest boot management.

### 4.4 Manufacturer extensibility

A primary objective is to make `.lightly BIOS` extensible by hardware manufacturers.

The firmware should provide a stable core with documented interfaces for vendor-specific modules.

Potential extension categories:

| Module | Responsibility |
|---|---|
| Board initialisation | Motherboard-specific initialisation |
| Power management | Platform power configuration |
| Memory configuration | Memory topology and training integration |
| Device initialisation | Platform-specific device support |
| Storage | Storage-controller initialisation |
| Security | Platform security configuration |
| Virtual hardware | Additional virtual-device implementations |

#### Firmware milestones

- [ ] Define firmware execution environment.
- [ ] Implement minimal physical bootstrap.
- [ ] Define firmware memory map.
- [ ] Implement hardware discovery.
- [ ] Implement boot-device selection.
- [ ] Implement runtime loader.
- [ ] Define firmware module format.
- [ ] Define extension ABI.
- [ ] Define module versioning.
- [ ] Implement module validation.
- [ ] Implement firmware configuration storage.
- [ ] Implement firmware update system.
- [ ] Implement manufacturer development documentation.
- [ ] Develop virtual UEFI implementation.
- [ ] Investigate Secure Boot compatibility.

---

## 5. Full-system architecture translation

### 5.1 Objective

One of Haiku's major software objectives is the ability to execute complete operating systems designed for foreign processor architectures.

The initial compatibility targets are:

- x86-64
- AArch64 / ARM64

This is not merely application-level instruction translation.

The objective is full-system emulation or dynamic binary translation, including guest kernel execution and privileged architectural behaviour.

A guest operating system should be able to boot without requiring its kernel to be recompiled for Haiku's native ISA.

### 5.2 Translation architecture

The proposed design uses a shared intermediate representation (IR).

```text
             GUEST OPERATING SYSTEM
                       |
             +---------+---------+
             |                   |
          x86-64              AArch64
          DECODER             DECODER
             |                   |
             +---------+---------+
                       |
                COMMON IR
                       |
              OPTIMISATION PASS
                       |
               CODE GENERATOR
                       |
                NATIVE ISA
                       |
                HAIKU CPU
```

A shared IR should allow architecture-specific decoders and translation backends to remain independent.

Potential translation components:

- Instruction decoding.
- Instruction semantic representation.
- Register-state management.
- Flag and condition-code emulation.
- Control-flow translation.
- Translation-block generation.
- Translation caching.
- Code invalidation.
- Memory-access translation.
- Exception propagation.
- Atomic-operation handling.
- SIMD translation.
- Privileged-instruction emulation.

### 5.3 Full-system requirements

A functional implementation must handle substantially more than ordinary arithmetic instructions.

Required architectural behaviour includes:

| Subsystem | Requirements |
|---|---|
| CPU state | Registers, flags, control registers |
| Privilege | Guest privilege levels and execution modes |
| Memory | Guest page tables and address translation |
| Interrupts | Interrupt controllers and delivery |
| Exceptions | Faults, traps and architectural exceptions |
| Timers | Virtual timer and clock behaviour |
| Atomics | Atomic operations and memory ordering |
| SIMD | SSE/AVX and ARM NEON compatibility |
| MMU | Guest memory-management semantics |
| Devices | Virtual PCI, storage, display and input |
| Firmware | Guest-compatible firmware environment |

### 5.4 Translation milestones

- [ ] Define common intermediate representation.
- [ ] Implement x86-64 decoder.
- [ ] Implement AArch64 decoder.
- [ ] Implement native instruction generator.
- [ ] Implement translation-block cache.
- [ ] Implement register-state mapping.
- [ ] Implement condition-code handling.
- [ ] Implement memory-access translation.
- [ ] Implement guest exception handling.
- [ ] Implement guest privilege emulation.
- [ ] Implement virtual MMU.
- [ ] Implement virtual interrupt controller.
- [ ] Implement guest timer infrastructure.
- [ ] Implement atomic instruction semantics.
- [ ] Implement SIMD translation.
- [ ] Implement self-modifying code invalidation.
- [ ] Implement multicore guest execution.
- [ ] Validate guest architectural correctness.
- [ ] Benchmark translation overhead.

**Correctness is the priority.** Translation must preserve guest-visible architectural behaviour, including exception ordering, memory ordering and privileged execution semantics.

---

## 6. Virtual hardware

### 6.1 Overview

Guest operating systems interact with virtual hardware rather than directly controlling the physical Haiku APU.

The virtual hardware layer should expose standard, well-documented interfaces.

This reduces guest-specific compatibility work and allows existing operating-system drivers to be reused.

### 6.2 Proposed virtual devices

| Device | Interface |
|---|---|
| Storage | NVMe |
| Storage compatibility | AHCI / SATA |
| Peripheral bus | PCI / PCIe |
| Display | Virtual display adapter |
| Networking | VirtIO-net or emulated network adapter |
| Block storage | VirtIO-blk |
| Input | USB HID |
| Audio | Virtual audio device |
| Timer | Virtual platform timer |
| Interrupts | Architecture-appropriate virtual interrupt controller |

Device selection should prioritise mature, documented standards.

### 6.3 Physical disk access

A key objective is allowing guest bootloaders such as GRUB to access storage through familiar device interfaces.

Two modes are proposed:

**Virtual disk backing**

A physical disk or disk image is presented through an emulated NVMe, SATA or VirtIO block device.

**Physical device passthrough**

A physical storage device is assigned to a guest, subject to hardware and IOMMU support.

Virtual disk backing should be implemented first because it offers greater isolation and portability.

#### Virtual hardware milestones

- [ ] Define virtual PCI configuration space.
- [ ] Implement virtual PCI enumeration.
- [ ] Implement virtual NVMe controller.
- [ ] Implement virtual AHCI controller.
- [ ] Implement virtual block-device interface.
- [ ] Implement virtual disk backing.
- [ ] Implement virtual network interface.
- [ ] Implement virtual display adapter.
- [ ] Implement virtual input devices.
- [ ] Implement virtual audio.
- [ ] Implement virtual interrupt routing.
- [ ] Investigate IOMMU-based passthrough.
- [ ] Validate GRUB disk discovery.
- [ ] Validate guest operating-system driver compatibility.

---

## 7. Operating-system compatibility

Haiku is intended to use a Bring Your Own OS (BYOOS) distribution model.

`.lightly` will not bundle or redistribute proprietary guest operating systems.

Users are responsible for supplying operating-system images and complying with their applicable licences.

### Intended workflow

1. User supplies an operating-system image.
2. `.lightly BIOS` identifies the guest architecture.
3. The appropriate virtual machine configuration is created.
4. Virtual firmware is initialised.
5. The guest bootloader executes.
6. The guest operating system boots.

Potential supported image formats:

- ISO
- IMG
- RAW disk images
- Virtual disk formats

Format support will depend on the implemented storage and image backends.

### Compatibility milestones

- [ ] Implement image selection.
- [ ] Implement image validation.
- [ ] Implement virtual boot-device configuration.
- [ ] Implement guest architecture detection.
- [ ] Implement guest firmware selection.
- [ ] Validate GRUB boot.
- [ ] Validate UEFI boot.
- [ ] Test Linux x86-64 guests.
- [ ] Test Linux AArch64 guests.
- [ ] Investigate Windows x86-64 compatibility.
- [ ] Document guest compatibility requirements.
- [ ] Document licensing responsibilities.

---

## 8. Development environment and prototyping

Initial digital-logic development is intended to use **Logisim Evolution**.

The prototype will be represented by a single project containing a top-level APU circuit and internal subcircuits.

Proposed hierarchy:

```text
APU_TOP
|
+-- CPU_CORE
|   +-- PROGRAM_COUNTER
|   +-- INSTRUCTION_DECODER
|   +-- REGISTER_FILE
|   +-- ALU
|   +-- BRANCH_UNIT
|   +-- LOAD_STORE_UNIT
|
+-- GPU_CORE
|   +-- COMMAND_PROCESSOR
|   +-- COMPUTE_UNIT
|   +-- FRAMEBUFFER
|   +-- DISPLAY_CONTROLLER
|
+-- MEMORY_SUBSYSTEM
|   +-- MEMORY_CONTROLLER
|   +-- MEMORY_ARBITER
|
+-- SYSTEM_FABRIC
|
+-- INTERRUPT_CONTROLLER
|
+-- DMA_CONTROLLER
```

Logisim Evolution is a functional-logic prototyping environment, not a replacement for transistor-level implementation, physical design, timing closure or silicon verification.

Large-scale translation software, firmware and operating-system infrastructure will require separate software implementations.

### Prototyping milestones

- [ ] Create APU_TOP.
- [ ] Define system address map.
- [ ] Define internal bus architecture.
- [ ] Implement CPU ALU.
- [ ] Verify arithmetic operations.
- [ ] Implement CPU register file.
- [ ] Implement instruction execution.
- [ ] Implement memory interfaces.
- [ ] Implement basic GPU execution model.
- [ ] Implement framebuffer.
- [ ] Implement display controller.
- [ ] Integrate subsystem interfaces.
- [ ] Create reproducible simulation tests.

---

## 9. Software and developer ecosystem

A successful hardware architecture requires a software ecosystem.

Potential future components:

| Component | Purpose |
|---|---|
| Haiku ISA specification | Native processor architecture |
| Haiku assembler | Native instruction assembly |
| Haiku compiler backend | Native code generation |
| Haiku linker support | Executable and object-file generation |
| Haiku debugger | Native debugging |
| Haiku profiler | CPU/GPU performance analysis |
| Haiku firmware SDK | Firmware development |
| BIOS module SDK | Manufacturer extensions |
| Virtual device SDK | Virtual hardware development |
| Translation SDK | Guest architecture support |
| GPU driver stack | Graphics and compute interfaces |

### Ecosystem milestones

- [ ] Publish ISA specification.
- [ ] Define executable format.
- [ ] Define application binary interface.
- [ ] Define calling convention.
- [ ] Develop assembler.
- [ ] Develop compiler backend.
- [ ] Implement linker support.
- [ ] Develop debugging tools.
- [ ] Develop firmware SDK.
- [ ] Develop virtual-device SDK.
- [ ] Investigate Vulkan driver architecture.
- [ ] Develop conformance test suite.

---

## 10. Security architecture

Security must be considered across physical hardware, firmware, translation and virtualisation.

Areas requiring investigation:

- Secure boot chain.
- Firmware integrity verification.
- Signed firmware modules.
- Module privilege separation.
- Guest memory isolation.
- Virtual machine isolation.
- IOMMU integration.
- DMA protection.
- Virtual device input validation.
- Translation-cache integrity.
- Guest-to-host privilege boundaries.
- Firmware update authentication.

A guest operating system must not be able to arbitrarily modify host memory or execute privileged native instructions through the translation interface.

---

## 11. Performance objectives

The project is gaming-oriented, so performance cannot be evaluated solely through CPU instruction throughput.

Important metrics include:

| Metric | Measurement objective |
|---|---|
| CPU IPC | Instructions retired per cycle |
| CPU latency | Instruction and memory latency |
| GPU throughput | Execution and graphics throughput |
| Memory bandwidth | Sustained memory transfer rate |
| Memory latency | CPU/GPU access latency |
| Frame time | Rendering latency and consistency |
| Translation overhead | Guest execution versus native execution |
| Boot time | Firmware-to-guest startup duration |
| Power efficiency | Performance per watt |
| Thermal behaviour | Sustained performance under load |

The native ISA should be benchmarked independently from translated guest workloads.

Translation performance should be measured separately for x86-64 and AArch64.

No performance claims should be made without reproducible measurements.

---

## 12. Development roadmap

### Phase 0 — Architecture definition

- [ ] Finalise native ISA direction.
- [ ] Define CPU architecture.
- [ ] Define GPU execution model.
- [ ] Define memory architecture.
- [ ] Define system interconnect.
- [ ] Define firmware architecture.
- [ ] Define translation architecture.

### Phase 1 — Digital prototype

- [ ] Build CPU datapath in Logisim Evolution.
- [ ] Verify ALU.
- [ ] Implement instruction execution.
- [ ] Implement memory access.
- [ ] Prototype GPU execution.
- [ ] Prototype framebuffer.
- [ ] Integrate APU subsystems.

### Phase 2 — Native software foundation

- [ ] Develop assembler.
- [ ] Develop compiler backend.
- [ ] Define ABI.
- [ ] Develop native runtime.
- [ ] Develop debugging infrastructure.
- [ ] Establish executable format.

### Phase 3 — Firmware

- [ ] Implement physical bootstrap.
- [ ] Implement hardware initialisation.
- [ ] Implement runtime loader.
- [ ] Implement firmware module system.
- [ ] Develop virtual firmware.
- [ ] Implement boot management.

### Phase 4 — Translation infrastructure

- [ ] Implement common IR.
- [ ] Implement x86-64 decoding.
- [ ] Implement AArch64 decoding.
- [ ] Implement native code generation.
- [ ] Implement virtual CPU.
- [ ] Implement virtual memory.
- [ ] Implement exception and interrupt handling.

### Phase 5 — Virtual hardware

- [ ] Implement virtual PCI.
- [ ] Implement virtual storage.
- [ ] Implement virtual display.
- [ ] Implement virtual networking.
- [ ] Implement virtual input.
- [ ] Validate GRUB.
- [ ] Validate guest boot.

### Phase 6 — Platform integration

- [ ] Integrate hardware and firmware.
- [ ] Integrate translation runtime.
- [ ] Validate guest isolation.
- [ ] Develop manufacturer SDK.
- [ ] Develop platform documentation.
- [ ] Establish compatibility testing.

### Phase 7 — Hardware implementation research

- [ ] Evaluate FPGA implementation.
- [ ] Develop RTL.
- [ ] Establish verification infrastructure.
- [ ] Perform synthesis.
- [ ] Evaluate physical-design constraints.
- [ ] Investigate fabrication requirements.

---

## 13. Engineering principles

The following principles guide development:

1. **Architectural correctness before optimisation.** A fast but incorrect processor is not a viable platform.
2. **Modularity.** Hardware, firmware, translation and virtual devices must have defined interfaces.
3. **Native-first execution.** Native Haiku software should not require architecture translation.
4. **Compatibility through emulation.** Foreign operating systems should interact with a documented virtual platform.
5. **Manufacturer extensibility.** Platform vendors should be able to extend firmware without forking its entire codebase.
6. **Reproducible verification.** Every architectural component should have testable behaviour.
7. **Open documentation.** Specifications and interfaces should be documented sufficiently for independent implementation.
8. **Performance transparency.** Benchmark claims must be backed by measurable results.

---

## 14. Long-term vision

The long-term objective is to establish `.lightly Haiku` as a complete APU platform rather than simply another processor design.

The platform aims to unite:

- A native 64-bit CPU architecture.
- An integrated programmable GPU.
- A shared memory subsystem.
- A manufacturer-extensible firmware environment.
- Full-system x86-64 and AArch64 translation.
- Virtualised hardware interfaces.
- An independently developed software ecosystem.

The ambition is to create a platform where the processor architecture, firmware, graphics architecture and compatibility infrastructure are designed together.

**`.lightly Haiku` — an APU designed as an entire computing platform.**

---

## 15. Project status

All checkboxes in this README represent planned engineering work unless explicitly marked otherwise in the repository.

No commercial silicon, production firmware, complete ISA translator, or operating-system compatibility should be assumed from the architectural proposal alone.

Specifications may change as prototyping, verification and implementation progress.