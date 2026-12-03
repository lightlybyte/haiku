
# HA64 Privilege Architecture
## Version 0.2

## 1. Privilege levels

HA64 defines three privilege levels.

| Level | Name       | Intended use                     |
| ----- | ---------- | -------------------------------- |
| PL0   | User       | Applications                     |
| PL1   | Supervisor | Operating system                 |
| PL2   | Machine    | Firmware and hardware management |

Higher privilege levels may access operations unavailable to lower privilege levels.

## 2. Reset state

After reset, the processor enters PL2.

The initial program counter is implementation-defined through the reset architecture.

Firmware configures the system before transferring control to a lower privilege level.

## 3. Control and status registers

The following architectural CSR names are proposed.

| Register | Purpose                            |
| -------- | ---------------------------------- |
| HSTATUS  | Current processor status           |
| HIE      | Interrupt enable                   |
| HIP      | Interrupt pending                  |
| HCAUSE   | Exception cause                    |
| HEPC     | Exception program counter          |
| HTVAL    | Trap value                         |
| HPTBR    | Page-table base                    |
| HISA     | ISA identification                 |
| HFEATURE | Feature identification             |
| HCOREID  | Core identifier                    |
| HWID     | Hardware execution-unit identifier |

Numeric CSR addresses are not allocated in v0.2.

## 4. Exceptions

Exception categories include:

| Exception             | Description                      |
| --------------------- | -------------------------------- |
| Illegal instruction   | Unsupported or reserved encoding |
| Privilege violation   | Forbidden privileged operation   |
| Instruction alignment | Invalid instruction address      |
| Instruction access    | Instruction fetch failure        |
| Load access           | Invalid load                     |
| Store access          | Invalid store                    |
| Page fault            | Translation failure              |
| Arithmetic            | Arithmetic exception             |
| Breakpoint            | Debug breakpoint                 |
| External interrupt    | External event                   |
| Timer interrupt       | Timer event                      |
| Software interrupt    | Software-generated event         |

## 5. Exception entry

Exception entry must preserve sufficient architectural state to resume execution or terminate the faulting context.

At minimum, the architecture must define:

- Previous privilege level.
- Exception program counter.
- Exception cause.
- Faulting address where applicable.
- Interrupt enable state.

The exact status-register layout remains to be frozen.

## 6. Exception return

The proposed instructions are:

MRET:
Machine-level exception return.

SRET:
Supervisor-level exception return.

Both instructions are privileged.

## 7. System instructions

| Instruction | Purpose                          |
| ----------- | -------------------------------- |
| ECALL       | Request environment service      |
| EBREAK      | Trigger breakpoint               |
| WFI         | Wait for interrupt               |
| MRET        | Return from machine exception    |
| SRET        | Return from supervisor exception |
| CSRREAD     | Read CSR                         |
| CSRWRITE    | Write CSR                        |
| CSRSET      | Set CSR bits                     |
| CSRCLR      | Clear CSR bits                   |

## 8. Virtual memory

The architecture supports paged virtual memory.

Proposed page sizes:

- 4 KiB.
- 2 MiB.
- 1 GiB.

The translation hierarchy and page-table entry format are not yet finalised.

## 9. Interrupts

HA64 recognises:

- Software interrupts.
- Timer interrupts.
- External interrupts.

Implementations may expose additional interrupt sources through advertised extensions.

## 10. Security requirements

Implementations must enforce privilege restrictions.

User-mode applications must not be able to modify privileged control state.

Graphics execution must respect memory protection.

Illegal privileged operations must raise the appropriate exception.
