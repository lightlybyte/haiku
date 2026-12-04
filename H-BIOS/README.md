
# H-BIOS

**H-BIOS — HA64 Basic Input/Output System**

Version: 1.0 development baseline

H-BIOS is the native firmware for HA64 machines. It is designed
to reside in non-volatile FLASH memory and execute directly from
the HA64 processor's reset entry point.

It is not a hosted application.

## Architecture

H-BIOS targets the HA64 64-bit RISC architecture as defined in
`ISA.md`. The firmware is assembled with HA64-AS and linked with
HA64-LD into HAE1 executable images, then converted to raw binary
for FLASH deployment.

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

- Magic (8 bytes, offsets 0-7)
- Version (2 bytes, offsets 8-9)
- Header size (2 bytes, offsets 10-11)
- Flags (4 bytes, offsets 12-15)
- Physical load address (8 bytes, offsets 16-23)
- Entry offset (8 bytes, offsets 24-31)
- Payload file size (8 bytes, offsets 32-39)
- Memory allocation size (8 bytes, offsets 40-47)
- CRC-32 (4 bytes, offsets 48-51)
- Reserved field (4 bytes, offsets 52-55)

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

The following platform-specific constants are referenced in the
firmware source and must be defined in `include/hbios.h` or the
linker script before building:

- `HB_UART_BASE`, `HB_UART_SIZE`, `HB_UART_STATUS`, `HB_UART_DATA`, `HB_UART_TX_READY`
- `HB_TIMER_BASE`, `HB_TIMER_SIZE`
- `HB_INTC_BASE`, `HB_INTC_SIZE`
- `HB_RAM_BASE`, `HB_RAM_SIZE`
- `HB_IMAGE_MAGIC_0` through `HB_IMAGE_MAGIC_6`
- `HB_IMAGE_VERSION`, `HB_IMAGE_HEADER_SIZE`, `HB_IMAGE_HEADER_BYTES`
- `HB_IMG_VERSION`, `HB_IMG_HEADER_SIZE`, `HB_IMG_FLAGS`, `HB_IMG_RESERVED`
- `HB_IMG_LOAD_ADDRESS`, `HB_IMG_ENTRY_OFFSET`, `HB_IMG_FILE_SIZE`
- `HB_IMG_MEMORY_SIZE`, `HB_IMG_CRC32`
- `HB_OK`, `HB_ERR_IMAGE`, `HB_ERR_CRC`, `HB_ERR_PLATFORM`, `HB_ERR_MEMORY`
- `HB_ERR_DEVICE`, `HB_ERR_INTERRUPT`, `HB_ERR_BOOTINFO`, `HB_ERR_TRANSFER`
- `HB_BOOTINFO_VERSION`, `HB_BI_TOTAL_SIZE`, `HB_BI_MAGIC`, `HB_BI_VERSION`
- `HB_BI_SIZE`, `HB_BI_KERNEL_ENTRY`, `HB_BI_KERNEL_LOAD`, `HB_BI_KERNEL_SIZE`
- `hb_boot_image_address`, `hb_boot_image_length`
- `hb_boot_info_magic`, `__hb_boot_info`, `__hb_stack_top`

## Build

The build pipeline requires:

- HA64-AS assembler (`HA64-AS/build/ha64-as.exe`)
- HA64 linker (`HA64-AS/build/ha64-ld.exe`)
- HA64 object-to-binary utility (`HA64-AS/build/ha64-objcopy.exe`)
- Python 3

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

See `ISA.md` for the HA64 architecture specification.
