#!/usr/bin/env python3
"""12-bit-window LZSS block encoder for the i386 self-unpacker.

Token format:
- 0xxxxxxx: literal run of (token + 1) bytes follows (1..128 bytes).
- 1DDDLLLL: 12-bit back-reference distance; high 4 distance bits are DDDD,
  next byte contains low 8 bits; length = LLL + 3 (3..10 bytes).
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import sys

WINDOW = 4096
MAX_MATCH = 10
MIN_MATCH = 3


def find_match(data: bytes, pos: int, positions: dict[bytes, list[int]]) -> tuple[int, int]:
    if pos + MIN_MATCH > len(data):
        return 0, 0
    candidates = positions.get(data[pos : pos + MIN_MATCH], ())
    best_length = 0
    best_distance = 0
    maximum = min(MAX_MATCH, len(data) - pos)
    for previous in reversed(candidates):
        distance = pos - previous
        if distance > WINDOW:
            break
        length = MIN_MATCH
        while length < maximum and data[previous + length] == data[pos + length]:
            length += 1
        if length > best_length:
            best_length = length
            best_distance = distance
            if length == maximum:
                break
    return best_length, best_distance


def remember_positions(
    data: bytes, start: int, end: int, positions: dict[bytes, list[int]]
) -> None:
    for index in range(start, min(end, len(data) - MIN_MATCH + 1)):
        key = data[index : index + MIN_MATCH]
        positions.setdefault(key, []).append(index)


def compress(data: bytes) -> bytes:
    positions: dict[bytes, list[int]] = collections.defaultdict(list)
    output = bytearray()
    pos = 0
    while pos < len(data):
        match_length, distance = find_match(data, pos, positions)
        if match_length >= MIN_MATCH:
            offset = distance - 1
            token = 0x80 | (((offset >> 8) & 0x0F) << 3) | (match_length - 3)
            output.append(token)
            output.append(offset & 0xFF)
            remember_positions(data, pos, pos + match_length, positions)
            pos += match_length
            continue

        literal_start = pos
        remember_positions(data, pos, pos + 1, positions)
        pos += 1
        while pos < len(data) and pos - literal_start < 128:
            match_length, _ = find_match(data, pos, positions)
            if match_length >= MIN_MATCH:
                break
            remember_positions(data, pos, pos + 1, positions)
            pos += 1
        literal_length = pos - literal_start
        output.append(literal_length - 1)
        output.extend(data[literal_start:pos])
    return bytes(output)


def decompress(data: bytes, expected_size: int) -> bytes:
    output = bytearray()
    pos = 0
    while len(output) < expected_size:
        if pos >= len(data):
            raise ValueError("compressed data ended before output was complete")
        token = data[pos]
        pos += 1
        if token < 0x80:
            length = token + 1
            output.extend(data[pos : pos + length])
            pos += length
        else:
            if pos >= len(data):
                raise ValueError("truncated back-reference")
            distance = (((token & 0x78) << 5) | data[pos]) + 1
            pos += 1
            length = (token & 0x07) + 3
            if distance > len(output):
                raise ValueError("back-reference before start of output")
            for _ in range(length):
                output.append(output[-distance])
        if len(output) > expected_size:
            raise ValueError("decompressor produced too many bytes")
    if pos != len(data):
        raise ValueError("unused bytes remain after decompression")
    return bytes(output)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss12.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = compress(source)
    if decompress(encoded, len(source)) != source:
        raise SystemExit("internal LZSS12 round-trip check failed")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded)}")
    print(f"compressed_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
