# H-BIOS

H-BIOS is the firmware layer for an HA64 machine.

Version: 1.0.0

## Responsibilities

H-BIOS is responsible for:

- Validating the HA64 boot image.
- Checking the physical memory map.
- Loading the kernel into physical memory.
- Initialising the kernel's zero-initialised memory.
- Discovering platform devices.
- Constructing the HA64 boot-information block.
- Transferring control to the kernel.

H-BIOS does not implement the HA64 CPU. That belongs to the
processor implementation or the HA64-AS virtual machine.

x86-64 and AArch64 guest emulators are separate subsystems.
They are not part of the firmware boot path.

## Boot image format

All fields are little-endian.

| Offset |     Size | Field                          |
| -----: | -------: | ------------------------------ |
|      0 |        8 | Magic: `HA64IMG\\0`            |
|      8 |        2 | Version: 1                     |
|     10 |        2 | Header size: 56                |
|     12 |        4 | Flags: 0                       |
|     16 |        8 | Physical load address          |
|     24 |        8 | Entry offset from load address |
|     32 |        8 | Payload file size              |
|     40 |        8 | Total memory allocation size   |
|     48 |        4 | Payload CRC-32                 |
|     52 |        4 | Reserved: 0                    |
|     56 | variable | Kernel payload                 |

The payload CRC uses the standard reflected CRC-32 polynomial
`0xEDB88320`.

The memory allocation size must be at least the payload size.
The entry offset must be inside the allocation and 4-byte aligned.
The load address must be 4-byte aligned.

The memory between the end of the file payload and the end of the
memory allocation is zeroed before entering the kernel.

## Kernel entry contract

At kernel entry:

- The kernel is loaded at the physical address in `kernel_load_address`.
- Execution begins at `kernel_entry`.
- The physical address of `BootInfo` is passed as the second
  platform-defined boot argument.
- `BootInfo` contains the physical memory map and discovered devices.
- The kernel must validate `magic`, `version`, and `structure_size`
  before consuming the structure.

The exact HA64 register-level calling convention must be frozen in
the HA64 privileged architecture specification before a real
hardware backend is considered ABI-complete.

## Build

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure