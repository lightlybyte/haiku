
import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE_DIR = ROOT / "src"
INCLUDE_DIR = ROOT / "include"
BUILD_DIR = ROOT / "build"


def find_compiler(name):
    compiler = shutil.which(name)

    if compiler:
        return Path(compiler)

    candidate = Path(name)
    if candidate.is_file():
        return candidate.resolve()

    raise SystemExit(f"Compiler not found: {name}")


def run(command):
    print("+", subprocess.list2cmdline([str(x) for x in command]))
    subprocess.run(command, cwd=ROOT, check=True)


def build_gnu(compiler, sources, output, config):
    flags = [
        "-std=c++17",
        "-I", str(INCLUDE_DIR),
        "-Wall",
        "-Wextra",
        "-Wpedantic",
    ]

    if config == "Release":
        flags += ["-O2", "-DNDEBUG"]
    else:
        flags += ["-O0", "-g"]

    command = [
        str(compiler),
        *flags,
        *map(str, sources),
        "-o", str(output),
    ]

    run(command)


def build_msvc(compiler, sources, output, config):
    flags = [
        "/nologo",
        "/std:c++17",
        "/EHsc",
        "/W4",
        "/I", str(INCLUDE_DIR),
        "/Fe:" + str(output),
    ]

    if config == "Release":
        flags += ["/O2", "/DNDEBUG"]
    else:
        flags += ["/Od", "/Zi", "/D_DEBUG"]

    run([
        str(compiler),
        *flags,
        *map(str, sources),
    ])


def run_reference_tests():
    test_file = ROOT / "reference" / "test_ha64.py"

    if not test_file.is_file():
        raise SystemExit("Reference tests not found")

    run([
        sys.executable,
        "-m",
        "unittest",
        "discover",
        "-s", str(ROOT / "reference"),
        "-p", "test_*.py",
        "-v",
    ])


def main():
    parser = argparse.ArgumentParser(
        description="Build the HA64 assembler and disassembler"
    )

    parser.add_argument(
        "--compiler",
        default="clang++",
        help="C++ compiler: clang++, g++, or cl",
    )

    parser.add_argument(
        "--config",
        choices=["Debug", "Release"],
        default="Release",
    )

    parser.add_argument(
        "--test",
        action="store_true",
        help="Run the Python reference tests",
    )

    parser.add_argument(
        "--clean",
        action="store_true",
        help="Remove previous build output",
    )

    args = parser.parse_args()

    if args.clean and BUILD_DIR.exists():
        shutil.rmtree(BUILD_DIR)

    BUILD_DIR.mkdir(parents=True, exist_ok=True)

    sources = sorted(SOURCE_DIR.glob("*.cpp"))

    if not sources:
        raise SystemExit(f"No C++ source files found in {SOURCE_DIR}")

    compiler = find_compiler(args.compiler)
    compiler_name = compiler.name.lower()

    if compiler_name in ("cl", "cl.exe", "clang-cl", "clang-cl.exe"):
        output = BUILD_DIR / "ha64-as.exe"
        build_msvc(compiler, sources, output, args.config)
    else:
        output = BUILD_DIR / (
            "ha64-as.exe" if sys.platform == "win32" else "ha64-as"
        )
        build_gnu(compiler, sources, output, args.config)

    print()
    print(f"Build successful: {output}")

    if args.test:
        print("\nRunning reference tests...")
        run_reference_tests()


if __name__ == "__main__":
    main()
