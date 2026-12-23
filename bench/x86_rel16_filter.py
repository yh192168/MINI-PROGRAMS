#!/usr/bin/env python3
"""Normalize x86 E8/E9 rel32 operands to sign-extended 16-bit values.

Every scanned relative operand must fit signed 16 bits. The upper two bytes
are set to zero in the compressed representation; the unpacker sign-extends
the low 16 bits back to the original 32-bit displacement. The same bytewise
scan/skip rules are used on both sides, making false-positive opcode bytes
reversible too.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys

OPCODES = (0xE8, 0xE9)
MARKER = 0x5AA5


def forward(data: bytes) -> tuple[bytes, int]:
    output = bytearray(data)
    i = 0
    count = 0
    while i + 5 <= len(output):
        if output[i] in OPCODES:
            relative = struct.unpack_from("<i", output, i + 1)[0]
            upper = struct.unpack_from("<H", output, i + 3)[0]
            if upper == MARKER:
                raise ValueError(
                    f"rel32 at offset {i} collides with the rel16 marker"
                )
            if -32768 <= relative <= 32767:
                struct.pack_into("<hH", output, i + 1, relative, MARKER)
                count += 1
            i += 5
        else:
            i += 1
    return bytes(output), count


def inverse(data: bytes) -> bytes:
    output = bytearray(data)
    i = 0
    while i + 5 <= len(output):
        if output[i] in OPCODES:
            marker = struct.unpack_from("<H", output, i + 3)[0]
            if marker == MARKER:
                relative = struct.unpack_from("<h", output, i + 1)[0]
                struct.pack_into("<i", output, i + 1, relative)
            i += 5
        else:
            i += 1
    return bytes(output)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: x86_rel16_filter.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded, count = forward(source)
    if inverse(encoded) != source:
        raise SystemExit("x86 rel16 filter round-trip mismatch")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"rel16_raw_bytes: {len(source)}")
    print(f"rel16_operands: {count}")
    print(f"rel16_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
