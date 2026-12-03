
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
    print(f"[H-BIOS ERROR] {message}", file=sys.stderr)
    raise SystemExit(1)


def find_tool(name: str) -> str:
    result = shutil.which(name)
    if result is None:
        fail(f"Required tool not found: {name}")
    return result # type: ignore


def run(command: list[str], description: str) -> None:
    print(f"[H-BIOS] {description}")

    result = subprocess.run(command, check=False)

    if result.returncode != 0:
        fail(f"{description} failed with exit code {result.returncode}")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Native HA64 H-BIOS firmware builder"
    )

    parser.add_argument("--assembler", default="ha64-as")
    parser.add_argument("--linker", default="ha64-ld")
    parser.add_argument("--objcopy", default="ha64-objcopy")
    parser.add_argument("--output", type=Path, default=ROOT / "build")

    args = parser.parse_args()

    assembler = find_tool(args.assembler)
    linker = find_tool(args.linker)
    objcopy = find_tool(args.objcopy)

    firmware_dir = ROOT / "firmware"
    linker_script = ROOT / "linker" / "hbios.ld"

    if not linker_script.is_file():
        fail("Missing linker script: linker/hbios.ld")

    for source in SOURCES:
        if not (firmware_dir / source).is_file():
            fail(f"Missing firmware source: {source}")

    object_dir = args.output / "objects"
    object_dir.mkdir(parents=True, exist_ok=True)

    objects = []

    for source_name in SOURCES:
        source = firmware_dir / source_name
        output = object_dir / f"{source.stem}.o"

        run(
            [
                assembler,
                "-c",
                str(source),
                "-o",
                str(output),
            ],
            f"Assembling {source_name}",
        )

        if not output.is_file():
            fail(f"Assembler did not produce {output}")

        objects.append(output)

    elf_output = args.output / "hbios.elf"
    binary_output = args.output / "hbios.bin"

    args.output.mkdir(parents=True, exist_ok=True)

    run(
        [
            linker,
            "-T",
            str(linker_script),
            "-o",
            str(elf_output),
            *map(str, objects),
        ],
        "Linking firmware",
    )

    if not elf_output.is_file():
        fail("Linker did not produce the ELF image")

    run(
        [
            objcopy,
            "-O",
            "binary",
            str(elf_output),
            str(binary_output),
        ],
        "Generating FLASH binary",
    )

    if not binary_output.is_file():
        fail("Binary conversion did not produce hbios.bin")

    print()
    print("[H-BIOS] Build completed")
    print(f"[H-BIOS] ELF:   {elf_output}")
    print(f"[H-BIOS] FLASH: {binary_output}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
