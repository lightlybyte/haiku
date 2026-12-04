# HA64 Architecture Specification v1.0.0

## Overview

HA64 is a 64-bit RISC architecture designed for embedded systems and
firmware applications such as H-BIOS. This specification defines the
stable instruction set, register model, addressing modes, and calling
conventions used by the HA64-AS assembler toolchain.

## Registers

HA64 provides 32 general-purpose 64-bit integer registers (X0-X31).

| Register | ABI Name | Purpose                      |
|----------|----------|------------------------------|
| X0       | zero     | Hardwired to zero            |
| X1       | ra       | Return address               |
| X2       | sp       | Stack pointer                |
| X3       | tp       | Thread pointer               |
| X4       | gp       | Global pointer               |
| X5-X7    | t0-t2    | Temporary registers          |
| X8       | fp       | Frame pointer                |
| X9       | s1       | Saved register               |
| X10-X17  | a0-a7    | Argument/return registers    |
| X18-X27  | s2-s11   | Saved registers              |
| X28-X31  | t3-t6    | Temporary registers          |

X0 is hardwired to zero and cannot be written.

## Instruction Formats

All instructions are 32 bits wide.

### R-type (Register-Register)
```
31..25  | 24..20 | 19..15 | 14..10 | 9..0
opcode  | rd     | rs1    | rs2    | reserved (0)
```

### I-type (Immediate)
```
31..25  | 24..20 | 19..15 | 14..10 | 9..0
opcode  | rd     | rs1    | imm15  |        |
```

### S-type (Store)
```
31..25  | 24..20 | 19..15 | 14..10 | 9..0
opcode  | rs1    | rs2    | imm15  |        |
```

### B-type (Branch)
```
31..25  | 24..20 | 19..15 | 14..10 | 9..0
opcode  | rs1    | rs2    | imm15  |        |
```

### J-type (Jump and Link)
```
31..25  | 24..20 | 19..0
opcode  | rd     | imm20  |
```

### Z-type (Zero-operand)
```
31..25  | 24..0
opcode  | reserved (0)
```

## Opcodes

| Mnemonic | Opcode (hex) | Format |
|----------|--------------|--------|
| ADD      | 0x00         | R      |
| SUB      | 0x01         | R      |
| AND      | 0x02         | R      |
| OR       | 0x03         | R      |
| XOR      | 0x04         | R      |
| NOT      | 0x05         | R      |
| SLL      | 0x06         | R      |
| SRL      | 0x07         | R      |
| SRA      | 0x08         | R      |
| SLT      | 0x09         | R      |
| SLTU     | 0x0A         | R      |
| ADDI     | 0x10         | I      |
| ANDI     | 0x11         | I      |
| ORI      | 0x12         | I      |
| XORI     | 0x13         | I      |
| SLLI     | 0x14         | I      |
| SRLI     | 0x15         | I      |
| SRAI     | 0x16         | I      |
| LD8      | 0x20         | I      |
| LD16     | 0x21         | I      |
| LD32     | 0x22         | I      |
| LD64     | 0x23         | I      |
| LDS8     | 0x24         | I      |
| LDS16    | 0x25         | I      |
| LDS32    | 0x26         | I      |
| ST8      | 0x28         | S      |
| ST16     | 0x29         | S      |
| ST32     | 0x2A         | S      |
| ST64     | 0x2B         | S      |
| BEQ      | 0x30         | B      |
| BNE      | 0x31         | B      |
| BLT      | 0x32         | B      |
| BGE      | 0x33         | B      |
| BLTU     | 0x34         | B      |
| BGEU     | 0x35         | B      |
| JAL      | 0x38         | J      |
| JALR     | 0x39         | I      |
| ECALL    | 0x3A         | Z      |
| EBREAK   | 0x3B         | Z      |
| FENCE    | 0x3C         | Z      |
| WFI      | 0x3D         | Z      |
| MRET     | 0x3E         | Z      |
| SRET     | 0x3F         | Z      |

## Memory Addressing

Memory operands use the `offset(base_register)` syntax:

```
LD64 X5, 0(X2)       ; Load 64-bit value from stack pointer offset 0
ST32 X6, 4(X11)      ; Store 32-bit value at X11 + 4
LD8 X7, 1(X10)       ; Load 8-bit value at X10 + 1
```

The following syntax is NOT supported:
```
LD64 X5, [X2 + 0]    ; INVALID - brackets not supported
```

### Memory Alignment Requirements

| Instruction | Width | Alignment |
|-------------|-------|-----------|
| LD8/ST8     | 8-bit | None      |
| LD16/ST16   | 16-bit| 2 bytes   |
| LD32/ST32   | 32-bit| 4 bytes   |
| LD64/ST64   | 64-bit| 8 bytes   |

## Immediate Ranges

| Instruction Type | Immediate Field | Range              |
|------------------|-----------------|--------------------|
| ADDI             | signed 15-bit   | -16384 .. +16383   |
| ANDI, ORI, XORI  | unsigned 15-bit | 0 .. +32767        |
| SLLI, SRLI, SRAI | shift amount    | 0 .. 63            |
| Branches (B-type)| signed 15-bit   | -16384 .. +16383   |
| JAL              | signed 20-bit   | -524288 .. +524287 |

Branch and JAL displacements must be 4-byte aligned.

## Branch Offsets

Branch offsets are signed 15-bit byte offsets relative to the current
instruction PC. The target address must be 4-byte aligned.

## JAL

JAL uses signed 20-bit byte offsets relative to the current instruction
PC. JAL writes PC+4 to rd (typically X1 for return address). JAL X0 is
used for unconditional jumps without saving a return address.

## JALR

JALR rd, offset(rs1) jumps to rs1 + offset and writes PC+4 to rd.
The target address has its lowest 2 bits cleared for alignment.
JALR X0, 0(X1) is used for function return.

## Unavailable Instructions

The following common instructions are NOT supported:
- SHR → use SRL
- SHL → use SLL
- JMP label → use JAL X0, label
- RET → use JALR X0, 0(X1)
- CALL label → use JAL X1, label

## Directives

HA64-AS supports `.equ name, value` for defining constants:
```
.equ HB_IMG_VERSION, 8
```

Supported directives:
- `.section`, `.text`, `.data`, `.rodata`, `.bss`
- `.global`, `.globl`
- `.align`, `.balign`
- `.zero`, `.space`
- `.byte`, `.half`, `.hword`, `.word`, `.dword`, `.quad`
- `.ascii`, `.asciz`

## Object Format

HA64-AS produces HAO1 object files (text-based relocatable object format).
HA64-LD produces HAE1 executable images (binary format with header).

## Memory Model

HA64 uses a flat 64-bit byte-addressable address space. Arithmetic wraps
modulo 2^64. Shift amounts are masked to six bits.

## Privileged Architecture

The HA64 privileged architecture specification (including CSRs, trap
handling, and exception vectors) is NOT yet finalized. H-BIOS contains
placeholder interrupt/exception handling code that must be updated when
the privileged architecture is defined.