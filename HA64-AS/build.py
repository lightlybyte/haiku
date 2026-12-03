
import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "src" / "toolchain.cpp"
BUILD = ROOT / "build"

TOOLS = (
    "ha64-as",
    "ha64-ld",
    "ha64-objcopy",
    "ha64-disas",
)


def run(command):
    print("+", subprocess.list2cmdline([str(x) for x in command]))
    subprocess.run(command, cwd=ROOT, check=True)


def main():
    parser = argparse.ArgumentParser(
        description="Build the HA64 toolchain without CMake"
    )
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument(
        "--config",
        choices=("Debug", "Release"),
        default="Release",
    )
    parser.add_argument("--clean", action="store_true")
    args = parser.parse_args()

    if args.clean and BUILD.exists():
        shutil.rmtree(BUILD)

    BUILD.mkdir(parents=True, exist_ok=True)

    compiler = shutil.which(args.compiler)
    if not compiler:
        raise SystemExit(f"Compiler not found: {args.compiler}")

    compiler_name = Path(compiler).name.lower()
    msvc = compiler_name in {
        "cl", "cl.exe", "clang-cl", "clang-cl.exe"
    }

    if msvc:
        output = BUILD / "ha64-tool.exe"
        command = [
            compiler,
            "/nologo",
            "/std:c++17",
            "/EHsc",
            "/W4",
            "/D_CRT_SECURE_NO_WARNINGS",
            "/I", str(ROOT / "include"),
            "/Fe:" + str(output),
            str(SRC),
        ]
        command += (
            ["/Od", "/Zi"]
            if args.config == "Debug"
            else ["/O2", "/DNDEBUG"]
        )
    else:
        output = BUILD / (
            "ha64-tool.exe" if sys.platform == "win32"
            else "ha64-tool"
        )
        command = [
            compiler,
            "-std=c++17",
            "-Wall",
            "-Wextra",
            "-Wpedantic",
            "-I", str(ROOT / "include"),
            str(SRC),
            "-o", str(output),
        ]
        command += (
            ["-O0", "-g"]
            if args.config == "Debug"
            else ["-O2", "-DNDEBUG"]
        )

    run(command)

    suffix = ".exe" if sys.platform == "win32" else ""

    for name in TOOLS:
        target = BUILD / (name + suffix)
        if target.exists():
            target.unlink()
        shutil.copy2(output, target)

    output.unlink()

    print("\nHA64 toolchain built:")
    for name in TOOLS:
        print(" ", BUILD / (name + suffix))


if __name__ == "__main__":
    main()
