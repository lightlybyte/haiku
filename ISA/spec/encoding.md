
# HA64 Instruction Encoding
## Version 0.2

## 1. Overview

HA64 uses mixed-length instructions.

| Instruction class |  Length |
| ----------------- | ------: |
| Base              | 32 bits |
| Extended          | 64 bits |

All instructions are aligned to 32-bit boundaries.

Instruction byte order is little-endian.

## 2. Opcode field

Bits 31–25 contain the 7-bit major opcode.

The value 0x7F is reserved for extended instructions.

All other major opcode values are allocated according to `opcodes.csv`.

## 3. R-type format

Used for register-to-register operations.

| Bits  | Field    | Width |
| ----- | -------- | ----: |
| 31–25 | Opcode   |     7 |
| 24–20 | RD       |     5 |
| 19–15 | RS1      |     5 |
| 14–10 | RS2      |     5 |
| 9–0   | Function |    10 |

Total: 32 bits.

Example:

    ADD X1, X2, X3

RD = X1  
RS1 = X2  
RS2 = X3

## 4. I-type format

Used for immediate operations and loads.

| Bits  | Field     | Width |
| ----- | --------- | ----: |
| 31–25 | Opcode    |     7 |
| 24–20 | RD        |     5 |
| 19–15 | RS1       |     5 |
| 14–0  | Immediate |    15 |

Immediate values are sign-extended unless the instruction specifies zero extension.

## 5. S-type format

Used for stores.

| Bits  | Field     | Width |
| ----- | --------- | ----: |
| 31–25 | Opcode    |     7 |
| 24–20 | RS1       |     5 |
| 19–15 | RS2       |     5 |
| 14–0  | Immediate |    15 |

Effective address:

    EA = RS1 + sign_extend(immediate)

## 6. B-type format

Used for conditional branches.

| Bits  | Field  | Width |
| ----- | ------ | ----: |
| 31–25 | Opcode |     7 |
| 24–20 | RS1    |     5 |
| 19–15 | RS2    |     5 |
| 14–0  | Offset |    15 |

The offset is signed and PC-relative.

The branch target is:

    target = PC + sign_extend(offset)

The offset is measured in bytes.

The resulting target must be 4-byte aligned.

## 7. J-type format

Used for unconditional jumps.

| Bits  | Field  | Width |
| ----- | ------ | ----: |
| 31–25 | Opcode |     7 |
| 24–20 | RD     |     5 |
| 19–0  | Offset |    20 |

The offset is signed and PC-relative.

The offset is measured in bytes.

For instructions without a destination register, RD is set to X0.

## 8. Extended format

Extended instructions occupy 64 bits.

The first 32-bit word uses the reserved major opcode 0x7F.

### First word

| Bits  | Field             | Width |
| ----- | ----------------- | ----: |
| 31–25 | Prefix            |     7 |
| 24–20 | RD                |     5 |
| 19–15 | RS1               |     5 |
| 14–10 | RS2               |     5 |
| 9–0   | Extended function |    10 |

### Second word

| Bits | Field            | Width |
| ---- | ---------------- | ----: |
| 31–0 | Extended payload |    32 |

The extended function identifies the operation and interpretation of the payload.

## 9. Instruction decoding

The decoder performs the following steps:

1. Fetch the first 32-bit word.
2. Extract bits 31–25.
3. If the opcode is not 0x7F, decode as a base instruction.
4. If the opcode is 0x7F, fetch the second 32-bit word.
5. Decode the extended function and payload.
6. Validate privilege and supported capabilities.
7. Execute or raise an architectural exception.

## 10. Reserved encodings

Reserved encodings must raise an illegal-instruction exception.

Implementations must not silently interpret unknown instructions as NOPs.

## 11. Alignment

The program counter must be 4-byte aligned.

An invalid instruction alignment raises an instruction-address alignment exception.

## 12. Instruction stream boundaries

A 64-bit instruction consists of two consecutive 32-bit words.

The processor must not execute the second word independently as an instruction.

Control transfers must target valid instruction boundaries.
