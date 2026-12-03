
# HA64 v1.0 Encoding

All words are little-endian.

## R-type

31:25 opcode
24:20 RD
19:15 RS1
14:10 RS2
9:0 reserved

Reserved bits must be zero.

## I-type

31:25 opcode
24:20 RD
19:15 RS1
14:0 immediate

## S-type

31:25 opcode
24:20 RS1
19:15 RS2
14:0 immediate

## B-type

31:25 opcode
24:20 RS1
19:15 RS2
14:0 signed byte offset

## J-type

31:25 opcode
24:20 RD
19:0 signed byte offset

## Extended

31:25 = 0x7F
24:20 RD
19:15 RS1
14:10 RS2
9:0 extended function

The following 32-bit word is the payload.

The extended function identifies the instruction.

Unknown extended functions raise IllegalInstruction.

## Base opcode table

0x00 ADD
0x01 SUB
0x02 AND
0x03 OR
0x04 XOR
0x05 NOT
0x06 SLL
0x07 SRL
0x08 SRA
0x09 SLT
0x0A SLTU

0x10 ADDI
0x11 ANDI
0x12 ORI
0x13 XORI
0x14 SLLI
0x15 SRLI
0x16 SRAI

0x20 LD8
0x21 LD16
0x22 LD32
0x23 LD64
0x24 LDS8
0x25 LDS16
0x26 LDS32

0x28 ST8
0x29 ST16
0x2A ST32
0x2B ST64

0x30 BEQ
0x31 BNE
0x32 BLT
0x33 BGE
0x34 BLTU
0x35 BGEU

0x38 JAL
0x39 JALR

0x3A ECALL
0x3B EBREAK
0x3C FENCE
0x3D WFI
0x3E MRET
0x3F SRET
