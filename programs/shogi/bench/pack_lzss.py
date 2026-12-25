#!/usr/bin/env python3
"""Greedy LZSS packer for the MINI-SHOGI freestanding self-extractor."""

from __future__ import annotations

import argparse
from collections import defaultdict
from pathlib import Path


def compress(data: bytes) -> bytes:
    positions: dict[bytes, list[int]] = defaultdict(list)
    output = bytearray()
    cursor = 0

    while cursor < len(data):
        flag_index = len(output)
        output.append(0)
        flags = 0

        for bit in range(8):
            if cursor >= len(data):
                break

            best_length = 0
            best_offset = 0

            if cursor + 3 <= len(data):
                key = data[cursor:cursor + 3]
                candidates = positions.get(key, ())
                for candidate in reversed(candidates):
                    offset = cursor - candidate
                    if offset > 4095:
                        break
                    limit = min(18, len(data) - cursor)
                    length = 3
                    while length < limit and data[candidate + length] == data[cursor + length]:
                        length += 1
                    if length > best_length:
                        best_length = length
                        best_offset = offset
                        if length == limit:
                            break

            start = cursor
            if best_length >= 3:
                output.append(best_offset & 0xFF)
                output.append(((best_offset >> 8) << 4) | (best_length - 3))
                cursor += best_length
            else:
                flags |= 1 << bit
                output.append(data[cursor])
                cursor += 1

            # Add all consumed source positions to the dictionary. The
            # decoder supports overlapping back-references.
            for position in range(start, cursor):
                if position + 3 <= len(data):
                    k = data[position:position + 3]
                    bucket = positions[k]
                    bucket.append(position)
                    while bucket and position - bucket[0] > 4095:
                        bucket.pop(0)

        output[flag_index] = flags

    return bytes(output)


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
