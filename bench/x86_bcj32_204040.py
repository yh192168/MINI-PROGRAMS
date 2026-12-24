#!/usr/bin/env python3
"""Reversible x86 E8/E9 relative-branch filter for a fixed i386 image base.

The encoder replaces the 32-bit rel32 operand following each E8/E9 byte with
the absolute virtual address of its target. The unpacker scans for the same
opcode bytes, subtracts the following-instruction address, and restores rel32.
Both sides skip the four operand bytes, so even false-positive E8/E9 byte
patterns are transformed and inverted at identical positions.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys

IMAGE_BASE = 0x00204040
OPCODES = (0xE8, 0xE9)


def forward(data: bytes) -> bytes:
    output = bytearray(data)
    i = 0
    while i + 5 <= len(output):
        if output[i] in OPCODES:
            relative = struct.unpack_from("<i", output, i + 1)[0]
            target = (IMAGE_BASE + i + 5 + relative) & 0xFFFFFFFF
            struct.pack_into("<I", output, i + 1, target)
            i += 5
        else:
            i += 1
    return bytes(output)


def inverse(data: bytes) -> bytes:
    output = bytearray(data)
    i = 0
    while i + 5 <= len(output):
        if output[i] in OPCODES:
            target = struct.unpack_from("<I", output, i + 1)[0]
            relative = (target - (IMAGE_BASE + i + 5)) & 0xFFFFFFFF
            struct.pack_into("<I", output, i + 1, relative)
            i += 5
        else:
            i += 1
    return bytes(output)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: x86_bcj32.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = forward(source)
    if inverse(encoded) != source:
        raise SystemExit("x86 BCJ round-trip mismatch")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"bcj_raw_bytes: {len(source)}")
    print(f"bcj_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
