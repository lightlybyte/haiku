
# HA64 Register Reference
## Version 0.2

## 1. Integer registers

32 × 64-bit registers.

| Register | ABI name | Role                  |
| -------- | -------- | --------------------- |
| X0       | ZERO     | Constant zero         |
| X1       | RA       | Return address        |
| X2       | SP       | Stack pointer         |
| X3       | TP       | Thread pointer        |
| X4       | GP       | Global pointer        |
| X5       | T0       | Temporary             |
| X6       | T1       | Temporary             |
| X7       | T2       | Temporary             |
| X8       | FP       | Frame pointer / saved |
| X9       | S1       | Saved                 |
| X10      | A0       | Argument / return     |
| X11      | A1       | Argument / return     |
| X12      | A2       | Argument              |
| X13      | A3       | Argument              |
| X14      | A4       | Argument              |
| X15      | A5       | Argument              |
| X16      | A6       | Argument              |
| X17      | A7       | Argument              |
| X18      | S2       | Saved                 |
| X19      | S3       | Saved                 |
| X20      | S4       | Saved                 |
| X21      | S5       | Saved                 |
| X22      | S6       | Saved                 |
| X23      | S7       | Saved                 |
| X24      | S8       | Saved                 |
| X25      | S9       | Saved                 |
| X26      | S10      | Saved                 |
| X27      | S11      | Saved                 |
| X28      | T3       | Temporary             |
| X29      | T4       | Temporary             |
| X30      | T5       | Temporary             |
| X31      | T6       | Temporary             |

X0 always reads as zero.

Writes to X0 are discarded.

## 2. Floating-point registers

F0–F31.

Each register has 64 bits of architectural storage.

Supported formats:

- FP16
- BF16
- FP32
- FP64

The bit representation of a value is determined by the instruction's format suffix.

## 3. Vector registers

V0–V31.

Each register is 256 bits.

| Element type | Elements |
| ------------ | -------: |
| U8/I8        |       32 |
| U16/I16      |       16 |
| U32/I32      |        8 |
| U64/I64      |        4 |
| FP16         |       16 |
| BF16         |       16 |
| FP32         |        8 |
| FP64         |        4 |

Vector operations specify element type and width.

## 4. Predicate registers

P0–P15.

P0 is hardwired to all ones for the active vector width.

P1–P15 are writable.

Predicate registers provide element-level masking for vector operations.

The relationship between predicate width and SIMT active-lane width is implementation-defined and must be explicitly described by the implementation.

## 5. Graphics registers

G0–G15.

| Register | Name          | Description          |
| -------- | ------------- | -------------------- |
| G0       | GLOBAL_ID     | Global work-item ID  |
| G1       | GROUP_ID      | Workgroup ID         |
| G2       | LOCAL_ID      | Local work-item ID   |
| G3       | GROUP_SIZE    | Workgroup dimensions |
| G4       | DISPATCH_SIZE | Dispatch dimensions  |
| G5       | WAVE_ID       | Wave identifier      |
| G6       | LANE_ID       | Lane identifier      |
| G7       | ACTIVE_MASK   | Active lane mask     |
| G8       | RESERVED      | Reserved             |
| G9       | RESERVED      | Reserved             |
| G10      | RESERVED      | Reserved             |
| G11      | RESERVED      | Reserved             |
| G12      | RESERVED      | Reserved             |
| G13      | RESERVED      | Reserved             |
| G14      | RESERVED      | Reserved             |
| G15      | RESERVED      | Reserved             |

Graphics execution-state registers are read-only unless a future extension explicitly specifies otherwise.

The initial 0.2 draft does not yet define the exact width or dimensional packing of every identifier.

## 6. Register preservation

The ABI must define preservation rules for every register bank.

Initial integer convention:

Caller-saved:
- X5–X7
- X10–X17
- X28–X31

Callee-saved:
- X8–X9
- X18–X27

Special:
- X0 is constant zero.
- X1 is return address.
- X2 is stack pointer.
- X3 is thread pointer.
- X4 is global pointer.

The preservation rules for floating-point, vector and predicate registers remain to be finalised.
