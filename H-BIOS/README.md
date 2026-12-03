
# H-BIOS

**H-BIOS — HA64 Basic Input/Output System**

Version: 1.0 development baseline

H-BIOS is the native firmware for HA64 machines. It is designed
to reside in non-volatile FLASH memory and execute directly from
the HA64 processor's reset entry point.

It is not a hosted application.

## Responsibilities

- Processor reset entry.
- Early platform validation.
- Physical memory validation.
- Device discovery and initialisation.
- UART diagnostics.
- Interrupt-controller initialisation.
- Boot-image validation.
- CRC-32 verification.
- Kernel loading.
- BSS initialisation.
- Boot-information construction.
- Kernel handoff.
- Fatal error handling.

## Language

Firmware is written in Haiku assembly (`.hai`).

The firmware is assembled into HA64 object files and linked into
a FLASH-layout image.

C++ is not used for the firmware payload.

## Boot image

H-BIOS uses the HA64 boot image format v1.

The header is 56 bytes and contains:

- Magic
- Version
- Header size
- Flags
- Physical load address
- Entry offset
- Payload file size
- Memory allocation size
- CRC-32
- Reserved field

All fields are little-endian.

## Boot sequence

1. HA64 processor enters the reset vector.
2. `_start` establishes the firmware execution context.
3. H-BIOS initialises early console output.
4. Platform configuration is validated.
5. Physical RAM is validated.
6. Interrupt infrastructure is initialised.
7. Devices are discovered and initialised.
8. The boot image is validated.
9. The kernel is copied into RAM.
10. BSS memory is zeroed.
11. The boot-information block is constructed.
12. Control transfers to the kernel.

## Hardware requirements

A platform implementation must define:

- Reset vector.
- FLASH base and capacity.
- RAM base and capacity.
- UART register layout.
- Timer register layout.
- Interrupt-controller register layout.
- Interrupt vector and trap ABI.
- Kernel entry ABI.
- Physical memory access semantics.

These values must match the actual HA64 machine.

## Build

The build pipeline requires:

- HA64-AS assembler.
- HA64 linker.
- HA64 object-to-binary utility.
- Python 3.

Run:

```bat
python build.py
```

The output is placed in `build/`.

## Status

This repository defines the firmware source layout and boot
protocol baseline. The physical platform backend and the final
HA64 instruction, relocation, privileged-register and linker
contracts must be implemented and tested before this firmware
can be considered FLASH-ready.
