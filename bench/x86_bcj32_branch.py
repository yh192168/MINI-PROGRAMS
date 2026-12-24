#!/usr/bin/env python3
"""Reversible x86 BCJ filter for CALL/JMP and near conditional branches.

Absolute virtual targets replace rel32 operands before LZSS compression.
The inverse pass restores them after decompression. Both passes scan the
original opcode stream and skip the four operand bytes, so false-positive
opcode patterns are transformed and inverted at the same positions.
"""
from __future__ import annotations

import hashlib
import pathlib
import struct
import sys

IMAGE_BASE = 0x00204000
CALL_JMP = (0xE8, 0xE9)


def operand_offsets(data: bytes):
    i = 0
    while i + 5 <= len(data):
        if data[i] in CALL_JMP:
            yield i + 1
            i += 5
        elif i + 6 <= len(data) and data[i] == 0x0F:
            # The decoder consumes the second opcode byte even when it is not
            # a near Jcc; mirror that scan step so both passes stay aligned.
            if 0x80 <= data[i + 1] <= 0x8F:
                yield i + 2
                i += 6
            else:
                i += 2
        else:
            i += 1


def forward(data: bytes) -> bytes:
    output = bytearray(data)
    for offset in operand_offsets(data):
        relative = struct.unpack_from("<i", data, offset)[0]
        target = (IMAGE_BASE + offset + 4 + relative) & 0xFFFFFFFF
        struct.pack_into("<I", output, offset, target)
    return bytes(output)


def inverse(data: bytes) -> bytes:
    output = bytearray(data)
    for offset in operand_offsets(data):
        target = struct.unpack_from("<I", data, offset)[0]
        relative = (target - (IMAGE_BASE + offset + 4)) & 0xFFFFFFFF
        struct.pack_into("<I", output, offset, relative)
    return bytes(output)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: x86_bcj32_branch.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = forward(source)
    if inverse(encoded) != source:
        raise SystemExit("x86 BCJ branch-filter round-trip mismatch")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"bcj_branch_raw_bytes: {len(source)}")
    print(f"bcj_branch_operands: {sum(1 for _ in operand_offsets(source))}")
    print(f"bcj_branch_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
