#!/usr/bin/env python3
"""Minimal raw LZ4 block compressor for the MINI-SHOGI SFX experiment."""

from __future__ import annotations

import argparse
from pathlib import Path


def emit_length(out: bytearray, length: int) -> None:
    while length >= 255:
        out.append(255)
        length -= 255
    out.append(length)


def compress(data: bytes) -> bytes:
    table: dict[bytes, int] = {}
    out = bytearray()
    anchor = 0
    cursor = 0
    size = len(data)

    while cursor + 4 <= size:
        key = data[cursor:cursor + 4]
        candidate = table.get(key, -1)
        table[key] = cursor

        if candidate < 0 or cursor - candidate > 65535:
            cursor += 1
            continue

        match_length = 4
        while (cursor + match_length < size and
               data[candidate + match_length] == data[cursor + match_length]):
            match_length += 1

        literal_length = cursor - anchor
        match_code = match_length - 4
        token_index = len(out)
        out.append((min(literal_length, 15) << 4) | min(match_code, 15))

        if literal_length >= 15:
            emit_length(out, literal_length - 15)
        out.extend(data[anchor:cursor])
        offset = cursor - candidate
        out.append(offset & 0xFF)
        out.append((offset >> 8) & 0xFF)

        if match_code >= 15:
            emit_length(out, match_code - 15)

        old_cursor = cursor
        cursor += match_length
        anchor = cursor

        # Populate hashes for positions inside the accepted match. This
        # improves later matches while retaining the greedy parser.
        for pos in range(old_cursor + 1, min(cursor, size - 3)):
            table[data[pos:pos + 4]] = pos

    literal_length = size - anchor
    out.append(min(literal_length, 15) << 4)
    if literal_length >= 15:
        emit_length(out, literal_length - 15)
    out.extend(data[anchor:])
    return bytes(out)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("input", type=Path)
    parser.add_argument("compressed", type=Path)
    parser.add_argument("assembly", type=Path)
    args = parser.parse_args()

    raw = args.input.read_bytes()
    packed = compress(raw)
    args.compressed.write_bytes(packed)
    quoted = str(args.compressed.resolve()).replace("\\", "\\\\").replace('"', '\\"')
    asm = (
        ".section .rodata\n"
        ".balign 1\n"
        ".globl packed_payload_start\n"
        "packed_payload_start:\n"
        f'.incbin "{quoted}"\n'
        ".globl packed_payload_end\n"
        "packed_payload_end:\n"
        ".globl packed_payload_size\n"
        "packed_payload_size:\n"
        f".quad {len(raw)}\n"
        ".section .note.GNU-stack,\"\",@progbits\n"
    )
    args.assembly.write_text(asm, encoding="utf-8")
    print(f"input_bytes={len(raw)}")
    print(f"compressed_bytes={len(packed)}")
    print(f"ratio={len(packed) / len(raw):.4f}")


if __name__ == "__main__":
    main()
