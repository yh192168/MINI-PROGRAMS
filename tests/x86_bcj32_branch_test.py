#!/usr/bin/env python3
"""Check that the Python x86 BCJ filter and i386 decoder scan identically."""
from __future__ import annotations

from pathlib import Path
import random
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "bench"))

import x86_bcj32_branch as bcj  # noqa: E402


def decoder_scan_offsets(data: bytes) -> list[int]:
    """Mirror the byte scan in i386_lzss_bcj_branch_repmovsb_sentinel_start.S."""
    offsets: list[int] = []
    index = 0
    limit = len(data) - 4
    while index < limit:
        opcode = data[index]
        index += 1
        if opcode in (0xE8, 0xE9):
            offsets.append(index)
            index += 4
            continue
        if opcode == 0x0F:
            if index >= limit:
                continue
            second = data[index]
            index += 1
            if 0x80 <= second <= 0x8F:
                offsets.append(index)
                index += 4
            continue
    return offsets


def verify(data: bytes) -> None:
    python_offsets = list(bcj.operand_offsets(data))
    decoder_offsets = decoder_scan_offsets(data)
    if python_offsets != decoder_offsets:
        raise AssertionError(
            f"scan mismatch: Python={python_offsets}, decoder={decoder_offsets}, "
            f"length={len(data)}"
        )
    if bcj.inverse(bcj.forward(data)) != data:
        raise AssertionError(f"BCJ round-trip failed for {len(data)} bytes")


def main() -> None:
    boundary_patterns = (
        b"\xE8\x00\x00\x00\x00",
        b"\xE9\xFF\xFF\xFF\x7F",
        b"\x0F\x80\x00\x00\x00\x00",
        b"\x0F\x8F\xFF\xFF\xFF\xFF",
        b"\x0F\x00\xE8\x00\x00\x00",
        b"\x0F\xE8\x00\x00\x00\x00",
    )
    for pattern in boundary_patterns:
        for prefix in range(8):
            for suffix in range(8):
                verify(bytes((0x90,)) * prefix + pattern + bytes((0x90,)) * suffix)

    rng = random.Random(0xBC132)
    for length in range(160):
        for _ in range(80):
            data = bytearray(rng.randbytes(length))
            for _ in range(4):
                if length >= 5:
                    pos = rng.randrange(length - 4)
                    opcode = rng.choice((0xE8, 0xE9, 0x0F))
                    data[pos] = opcode
                    if opcode == 0x0F and pos + 1 < length:
                        data[pos + 1] = rng.randrange(256)
            verify(bytes(data))

    print("x86 BCJ branch scan and round-trip tests passed.")


if __name__ == "__main__":
    main()
