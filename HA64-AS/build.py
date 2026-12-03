
import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / "build"

def run(command):
    print("+", " ".join(map(str, command)))
    subprocess.run(command, cwd=ROOT, check=True)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--config", default="Release")
    parser.add_argument("--test", action="store_true")
    parser.add_argument("--clean", action="store_true")
    args = parser.parse_args()

    if args.clean and BUILD.exists():
        shutil.rmtree(BUILD)

    cmake = shutil.which("cmake")
    if not cmake:
        raise SystemExit("CMake is required")

    compiler = shutil.which(args.compiler)
    if not compiler:
        raise SystemExit(f"Compiler not found: {args.compiler}")

    BUILD.mkdir(exist_ok=True)

    run([
        cmake,
        "-S", str(ROOT),
        "-B", str(BUILD),
        "-DCMAKE_CXX_COMPILER=" + compiler,
        "-DCMAKE_BUILD_TYPE=" + args.config
    ])

    run([
        cmake,
        "--build", str(BUILD),
        "--config", args.config,
        "--parallel"
    ])

    if args.test:
        run([
            "ctest",
            "--test-dir", str(BUILD),
            "--output-on-failure"
        ])

if __name__ == "__main__":
    main()
