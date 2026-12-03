
# H-BIOS tests

H-BIOS tests must run against the HA64 emulator or a hardware
test platform.

The test suite should cover the following.

## Image validation

- Valid image header.
- Invalid magic.
- Unsupported image version.
- Incorrect header size.
- Nonzero reserved field.
- Unsupported flags.
- Zero-length payload.
- Payload length exceeding available input.
- Memory size smaller than file size.
- Entry point outside the payload.
- Misaligned load address.
- Misaligned entry point.
- Load-address arithmetic overflow.
- Valid CRC-32.
- Corrupted payload.

## Memory

- Valid RAM range.
- Address below RAM.
- Range extending beyond RAM.
- Address arithmetic overflow.
- Zero-length memory range.
- BSS zeroing.
- Kernel/boot-information overlap.

## Devices

- UART present.
- UART absent.
- Timer present.
- Timer absent.
- Interrupt controller present.
- Interrupt controller absent.

## Boot flow

- Valid kernel loads.
- Invalid image does not transfer control.
- Invalid CRC does not transfer control.
- Invalid memory map does not transfer control.
- Invalid boot information does not transfer control.
- Kernel entry and boot-information address are correct.

## Hardware tests

The emulator must verify:

- Reset PC points to `_start`.
- Firmware executes from FLASH.
- RAM is writable.
- UART output works.
- Timer interrupts are delivered.
- Interrupt acknowledgement works.
- Kernel handoff uses the specified HA64 ABI.

A passing hosted test does not establish that physical FLASH
hardware or a physical HA64 processor boots successfully.
