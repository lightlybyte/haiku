
#!/usr/bin/env python3

from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "src"
INCLUDE = ROOT / "include"
BUILD = ROOT / "build"
OBJ = BUILD / "obj"
CACHE = BUILD / "cache.json"
OUTPUT = BUILD / ("ha64.exe" if os.name == "nt" else "ha64")

SOURCES = sorted(SRC.glob("*.cpp"))
HEADERS = sorted(INCLUDE.rglob("*.hpp"))


def run(command, **kwargs):
    print("+", " ".join(map(str, command)))
    subprocess.run(command, check=True, **kwargs)


def require_tool(name):
    path = shutil.which(name)

    if not path:
        raise RuntimeError(f"Required tool not found: {name}")

    return path


def file_hash(path):
    digest = hashlib.sha256()

    with path.open("rb") as file:
        for chunk in iter(lambda: file.read(1024 * 1024), b""):
            digest.update(chunk)

    return digest.hexdigest()


def load_cache():
    if not CACHE.exists():
        return {}

    try:
        return json.loads(CACHE.read_text())
    except (OSError, json.JSONDecodeError):
        return {}


def save_cache(cache):
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(cache, indent=2))


def source_signature(source, header_hashes):
    data = {
        "source": file_hash(source),
        "headers": header_hashes,
    }

    encoded = json.dumps(data, sort_keys=True).encode()
    return hashlib.sha256(encoded).hexdigest()


def compile_one(source, clangxx, header_hashes, old_cache):
    object_path = OBJ / (source.stem + ".o")
    signature = source_signature(source, header_hashes)

    key = str(source.relative_to(ROOT))

    if (
        object_path.exists()
        and old_cache.get(key) == signature
    ):
        print(f"[cached] {source.name}")
        return key, signature, object_path, False

    command = [
        clangxx,
        "-std=c++20",
        "-O2",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-pthread",
        "-I", str(INCLUDE),
        "-c", str(source),
        "-o", str(object_path),
    ]

    run(command)

    print(f"[built]  {source.name}")

    return key, signature, object_path, True


def main():
    parser = argparse.ArgumentParser(
        description="HA64 incremental C++20 build system"
    )

    parser.add_argument(
        "--clean",
        action="store_true",
        help="Remove build outputs and cache"
    )

    parser.add_argument(
        "--jobs",
        type=int,
        default=os.cpu_count() or 1,
        help="Number of parallel compiler jobs"
    )

    args = parser.parse_args()

    if args.clean and BUILD.exists():
        shutil.rmtree(BUILD)

    if args.jobs < 1:
        raise RuntimeError("--jobs must be at least 1")

    clang = require_tool("clang")
    clangxx = require_tool("clang++")

    # Verify both compiler installations.
    run([clang, "--version"])
    run([clangxx, "--version"])

    BUILD.mkdir(parents=True, exist_ok=True)
    OBJ.mkdir(parents=True, exist_ok=True)

    if not SOURCES:
        raise RuntimeError("No C++ source files found")

    old_cache = load_cache()

    header_hashes = {
        str(header.relative_to(ROOT)): file_hash(header)
        for header in HEADERS
    }

    new_cache = {}
    objects = []

    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        futures = [
            executor.submit(
                compile_one,
                source,
                clangxx,
                header_hashes,
                old_cache
            )
            for source in SOURCES
        ]

        for future in as_completed(futures):
            key, signature, object_path, _ = future.result()

            new_cache[key] = signature
            objects.append(object_path)

    objects.sort()

    run([
        clangxx,
        "-std=c++20",
        "-pthread",
        *map(str, objects),
        "-o", str(OUTPUT),
    ])

    save_cache(new_cache)

    print(f"\nBuild successful: {OUTPUT}")

    # ldd is a Linux runtime dependency inspection tool.
    if sys.platform.startswith("linux"):
        ldd = shutil.which("ldd")

        if ldd:
            run([ldd, str(OUTPUT)])
        else:
            print("Warning: ldd not found; skipped dependency inspection.")

    elif os.name == "nt":
        print("Windows detected: ldd is unavailable.")
        print("Use WSL or Linux to inspect ELF runtime dependencies.")

    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except subprocess.CalledProcessError as error:
        print(f"\nBuild failed: {error}", file=sys.stderr)
        raise SystemExit(error.returncode)
    except Exception as error:
        print(f"\nError: {error}", file=sys.stderr)
        raise SystemExit(1)
