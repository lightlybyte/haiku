
#!/usr/bin/env python3

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent

SOURCES = [
    "crc32.hai",
    "console.hai",
    "panic.hai",
    "memory.hai",
    "devices.hai",
    "interrupts.hai",
    "image.hai",
    "boot.hai",
    "startup.hai",
]


def fail(message: str) -> None:
    print(f"H-BIOS build error: {message}", file=sys.stderr)
    raise SystemExit(1)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Build native HA64 H-BIOS firmware"
    )

    parser.add_argument(
        "--assembler",
        default="ha64-as",
        help="HA64-AS executable",
    )

    parser.add_argument(
        "--source",
        type=Path,
        default=ROOT / "firmware",
    )

    parser.add_argument(
        "--output",
        type=Path,
        default=ROOT / "build",
    )

    parser.add_argument(
        "--linker",
        type=Path,
        default=ROOT / "linker" / "hbios.ld",
    )

    args = parser.parse_args()

    assembler = shutil.which(args.assembler)

    if assembler is None:
        fail(
            f"assembler '{args.assembler}' was not found. "
            "Add HA64-AS to PATH or provide --assembler."
        )

    if not args.linker.is_file():
        fail(f"linker script not found: {args.linker}")

    args.output.mkdir(parents=True, exist_ok=True)

    missing = []

    for name in SOURCES:
        source = args.source / name

        if not source.is_file():
            missing.append(str(source))

    if missing:
        fail("missing source files:\n" + "\n".join(missing))

    objects = []

    for name in SOURCES:
        source = args.source / name
        output = args.output / (source.stem + ".o")

        command = [
            assembler,
            "-c",
            str(source),
            "-o",
            str(output),
        ]

        print("[AS]", source.name)

        result = subprocess.run(command, check=False)

        if result.returncode != 0:
            fail(f"assembler failed on {source.name}")

        if not output.exists():
            fail(f"assembler did not create {output}")

        objects.append(output)

    linker = shutil.which("ha64-ld")

    if linker is None:
        fail(
            "ha64-ld was not found. "
            "The firmware objects were assembled, but cannot be linked."
        )

    elf_output = args.output / "hbios.elf"
    binary_output = args.output / "hbios.bin"

    link_command = [
        linker,
        "-T",
        str(args.linker),
        "-o",
        str(elf_output),
        *map(str, objects),
    ]

    print("[LD] Linking H-BIOS")

    result = subprocess.run(link_command, check=False)

    if result.returncode != 0:
        fail("HA64 linker failed")

    if not elf_output.exists():
        fail("linker did not create hbios.elf")

    objcopy = shutil.which("ha64-objcopy")

    if objcopy is None:
        fail(
            "ha64-objcopy was not found. "
            "The ELF exists, but the FLASH binary cannot be generated."
        )

    print("[BIN] Generating FLASH image")

    result = subprocess.run(
        [
            objcopy,
            "-O",
            "binary",
            str(elf_output),
            str(binary_output),
        ],
        check=False,
    )

    if result.returncode != 0:
        fail("binary conversion failed")

    if not binary_output.exists():
        fail("objcopy did not create hbios.bin")

    print()
    print("H-BIOS build completed.")
    print(f"ELF:   {elf_output}")
    print(f"FLASH: {binary_output}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
