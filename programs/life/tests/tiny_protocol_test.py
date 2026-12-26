#!/usr/bin/env python3
"""Independent oracle for the 8x8 finite Conway's Life protocol."""
import random
import subprocess
import sys

def step(rows):
    out = [0] * 8
    for y in range(8):
        for x in range(8):
            neighbors = 0
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    yy, xx = y + dy, x + dx
                    if (dx or dy) and 0 <= yy < 8 and 0 <= xx < 8:
                        neighbors += (rows[yy] >> xx) & 1
            alive = (rows[y] >> x) & 1
            if (alive and neighbors in (2, 3)) or (not alive and neighbors == 3):
                out[y] |= 1 << x
    return bytes(out)

def oracle(packet):
    generations = packet[0]
    rows = bytes(packet[1:9])
    for _ in range(generations):
        rows = step(rows)
    return rows

def run(exe, packet):
    return subprocess.run([exe], input=packet, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False)

def main(exe):
    rng = random.Random(0x192)
    cases = [
        bytes([0] + [0] * 8),
        bytes([1] + [0] * 8),
        bytes([1, 0, 0, 0, 0x18, 0x18, 0, 0, 0]),
        bytes([1, 0, 0, 0, 0, 0x38, 0, 0, 0]),
        bytes([2, 0, 0, 0, 0, 0x38, 0, 0, 0]),
        bytes([1, 0x03, 0x01, 0, 0, 0, 0, 0, 0]),
    ]
    for _ in range(1200):
        generations = rng.randrange(0, 16)
        rows = bytes(rng.randrange(256) for _ in range(8))
        cases.append(bytes([generations]) + rows)
    for i, packet in enumerate(cases):
        result = run(exe, packet)
        expected = oracle(packet)
        if result.returncode != 0 or result.stdout != expected:
            raise AssertionError(
                f"case {i}: rc={result.returncode}, expected={expected.hex()}, "
                f"got={result.stdout.hex()}"
            )
    for malformed in (b"", b"\x01", b"\x01" + bytes(7)):
        result = run(exe, malformed)
        if result.returncode == 0 or result.stdout:
            raise AssertionError(f"short input accepted: {malformed!r}")
    extra = cases[5] + b"ignored trailing bytes"
    result = run(exe, extra)
    if result.returncode != 0 or result.stdout != oracle(extra[:9]):
        raise AssertionError("trailing input policy mismatch")
    print(f"Conway's Life tiny protocol: PASS ({len(cases)} valid cases, 3 short inputs)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
