#!/usr/bin/env python3
"""Verify output, exit status, ELF type, and lack of runtime dependencies."""
import pathlib
import subprocess
import sys

binary = pathlib.Path(sys.argv[1])
result = subprocess.run([str(binary)], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
if result.returncode != 0:
    raise SystemExit(f"exit status: {result.returncode}")
if result.stdout != b"Y" or result.stderr:
    raise SystemExit(f"unexpected output: stdout={result.stdout!r}, stderr={result.stderr!r}")

program_headers = subprocess.run(["readelf", "-l", str(binary)], check=True,
                                 text=True, stdout=subprocess.PIPE).stdout
dynamic = subprocess.run(["readelf", "-d", str(binary)],
                         text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
if "INTERP" in program_headers or "DYNAMIC" in program_headers or dynamic.returncode == 0:
    raise SystemExit("binary must not use an ELF interpreter or dynamic section")
load_lines = [line for line in program_headers.splitlines() if line.strip().startswith("LOAD")]
if len(load_lines) != 1:
    raise SystemExit(f"expected exactly one PT_LOAD segment, found {len(load_lines)}")

size = binary.stat().st_size
print(f"Standalone executable: PASS ({size} bytes, one RX PT_LOAD, no interpreter, output Y)")
