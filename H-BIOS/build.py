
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

    try:
        result = subprocess.run(command, check=False)
    except OSError as error:
        fail(f"Could not execute command: {error}")

    if result.returncode != 0:
        fail(
            f"{description} failed "
            f"with exit code {result.returncode}"
        )


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Native HA64 H-BIOS firmware builder"
    )

    parser.add_argument(
        "--assembler",
        default="ha64-as",
        help="HA64 assembler executable"
    )

    parser.add_argument(
        "--linker",
        default="ha64-ld",
        help="HA64 linker executable"
    )

    parser.add_argument(
        "--objcopy",
        default="ha64-objcopy",
        help="HA64 object/image conversion executable"
    )

    parser.add_argument(
        "--output",
        type=Path,
        default=ROOT / "build",
        help="Output directory"
    )

    args = parser.parse_args()

    # Resolve toolchain executables.
    assembler = find_tool(args.assembler)
    linker = find_tool(args.linker)
    objcopy = find_tool(args.objcopy)

    # Resolve project paths.
    firmware_dir = ROOT / "firmware"
    linker_script = ROOT / "linker" / "hbios.ld"

    if not firmware_dir.is_dir():
        fail("Missing firmware directory")

    if not linker_script.is_file():
        fail("Missing linker script: linker/hbios.ld")

    # Validate all source files before starting compilation.
    for source_name in SOURCES:
        source = firmware_dir / source_name

        if not source.is_file():
            fail(f"Missing firmware source: {source_name}")

    # Prepare output directories.
    output_dir = args.output.resolve()
    object_dir = output_dir / "objects"

    output_dir.mkdir(parents=True, exist_ok=True)
    object_dir.mkdir(parents=True, exist_ok=True)

    objects = []

    # Assembly stage.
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
            fail(
                f"Assembler did not produce object file: {output}"
            )

        objects.append(output)

    # Linking stage.
    hae_output = output_dir / "hbios.hae"

    run(
        [
            linker,
            "-T",
            str(linker_script),
            "-o",
            str(hae_output),
            *map(str, objects),
        ],
        "Linking H-BIOS",
    )

    if not hae_output.is_file():
        fail("Linker did not produce hbios.hae")

    # Binary conversion stage.
    binary_output = output_dir / "hbios.bin"

    run(
        [
            objcopy,
            "-O",
            "binary",
            str(hae_output),
            str(binary_output),
        ],
        "Generating FLASH binary",
    )

    if not binary_output.is_file():
        fail("Object conversion did not produce hbios.bin")

    if binary_output.stat().st_size == 0:
        fail("Generated FLASH binary is empty")

    # Build summary.
    print()
    print("[H-BIOS] Build completed")
    print(f"[H-BIOS] HAE:   {hae_output}")
    print(f"[H-BIOS] FLASH: {binary_output}")
    print(
        f"[H-BIOS] Size:  "
        f"{binary_output.stat().st_size:,} bytes"
    )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
