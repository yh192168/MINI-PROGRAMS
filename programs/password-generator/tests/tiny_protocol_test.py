#!/usr/bin/env python3
"""Protocol checks for kernel-random alphanumeric password generation."""
import subprocess
import sys

ALPHABET = set(b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789")

def run(exe, packet):
    return subprocess.run([exe], input=packet, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False, timeout=5)

def main(exe):
    for length in (1, 2, 8, 16, 32, 64, 128, 255):
        result = run(exe, bytes([length]))
        if result.returncode != 0:
            raise AssertionError(f"length {length}: exit {result.returncode}")
        if len(result.stdout) != length:
            raise AssertionError(f"length {length}: got {len(result.stdout)} bytes")
        if any(ch not in ALPHABET for ch in result.stdout):
            raise AssertionError(f"length {length}: invalid alphabet")
    invalid = run(exe, b"\0")
    if invalid.returncode == 0 or invalid.stdout:
        raise AssertionError("zero length accepted")
    for short in (b"",):
        result = run(exe, short)
        if result.returncode == 0 or result.stdout:
            raise AssertionError("short input accepted")
    trailing = run(exe, b"\x10ignored")
    if trailing.returncode != 0 or len(trailing.stdout) != 16:
        raise AssertionError("trailing-input policy mismatch")
    print("Password generator tiny protocol: PASS (8 lengths, invalid/short/trailing cases)")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
