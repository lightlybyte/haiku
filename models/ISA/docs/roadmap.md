
# HA64 Development Roadmap

## Phase 0 — Architecture foundation

Status: Completed as initial draft

- [x] Establish 64-bit RISC architecture.
- [x] Select mixed instruction encoding.
- [x] Define unified virtual addressing direction.
- [x] Select SIMD and SIMT execution.
- [x] Establish register-bank direction.
- [x] Establish implementation profiles.

## Phase 1 — Encoding specification

Target: v0.2

- [x] Define instruction lengths.
- [x] Reserve extended instruction prefix.
- [x] Define base instruction formats.
- [x] Establish provisional opcode allocation.
- [ ] Validate every opcode and function combination.
- [ ] Define complete operand formats.
- [ ] Define encoding test vectors.

## Phase 2 — Architectural semantics

Target: v0.3

- [ ] Define every instruction's exact semantics.
- [ ] Define integer overflow behaviour.
- [ ] Define shift behaviour.
- [ ] Define division edge cases.
- [ ] Define floating-point rounding.
- [ ] Define floating-point exceptions.
- [ ] Define vector masking.
- [ ] Define SIMT divergence.
- [ ] Define graphics synchronization.
- [ ] Define atomic ordering.

## Phase 3 — System architecture

Target: v0.4

- [ ] Define CSR addresses.
- [ ] Define reset architecture.
- [ ] Define page-table hierarchy.
- [ ] Define exception entry.
- [ ] Define interrupt handling.
- [ ] Define memory protection.
- [ ] Define hardware capability discovery.

## Phase 4 — ABI

Target: v0.5

- [ ] Define calling convention.
- [ ] Define stack layout.
- [ ] Define register preservation.
- [ ] Define ELF machine identifier.
- [ ] Define relocation types.
- [ ] Define executable loading.
- [ ] Define graphics dispatch ABI.

## Phase 5 — Reference emulator

Target: v0.6

- [ ] Implement instruction decoder.
- [ ] Implement integer execution.
- [ ] Implement memory model.
- [ ] Implement floating-point operations.
- [ ] Implement SIMD.
- [ ] Implement SIMT.
- [ ] Implement exceptions.
- [ ] Implement test suite.
- [ ] Validate against architectural tests.

## Phase 6 — Compiler ecosystem

Target: v0.7

- [ ] LLVM target.
- [ ] C compiler support.
- [ ] C++ compiler support.
- [ ] Assembler.
- [ ] Linker.
- [ ] Debugger integration.

## Phase 7 — Hardware research

Target: v0.8+

- [ ] Scalar pipeline.
- [ ] Register file design.
- [ ] Branch prediction.
- [ ] Vector execution unit.
- [ ] SIMT scheduler.
- [ ] Memory subsystem.
- [ ] Cache architecture.
- [ ] RTL prototype.
- [ ] FPGA experimentation.

## Phase 8 — Stable specification

Target: v1.0

- [ ] Independent emulator implementations agree.
- [ ] Conformance tests pass.
- [ ] ABI is frozen.
- [ ] Instruction semantics are complete.
- [ ] Privilege model is complete.
- [ ] Memory model is complete.
- [ ] Specification review completed.
