#!/usr/bin/env python3
"""Optimal LZSS16 parser: 16-bit distance, 7-bit match length.

Format:
- 0xxxxxxx: literal run of 1..128 bytes.
- 1LLLLLLL + two distance bytes: length 3..130, distance 1..65536.
All references are little-endian distance-minus-one values.
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import struct
import sys

WINDOW = 65536
MAX_MATCH = 130
MIN_MATCH = 3
MAX_LITERAL = 128
MATCH_COST = 3


def find_matches(data: bytes) -> tuple[list[int], list[int]]:
    positions: dict[bytes, list[int]] = collections.defaultdict(list)
    best_length = [0] * len(data)
    best_distance = [0] * len(data)
    for pos in range(len(data)):
        if pos + MIN_MATCH <= len(data):
            key = data[pos : pos + MIN_MATCH]
            maximum = min(MAX_MATCH, len(data) - pos)
            best = 0
            best_distance_at_pos = 0
            for previous in reversed(positions.get(key, ())):
                distance = pos - previous
                if distance > WINDOW:
                    break
                length = MIN_MATCH
                while (
                    length < maximum
                    and data[previous + length] == data[pos + length]
                ):
                    length += 1
                if length > best:
                    best = length
                    best_distance_at_pos = distance
                    if length == maximum:
                        break
            best_length[pos] = best
            best_distance[pos] = best_distance_at_pos
            positions[key].append(pos)
    return best_length, best_distance


def optimal_parse(data: bytes) -> list[tuple[str, int, int]]:
    n = len(data)
    match_length, match_distance = find_matches(data)
    cost = [0] * (n + 1)
    choice: list[tuple[str, int] | None] = [None] * n
    for pos in range(n - 1, -1, -1):
        max_literal = min(MAX_LITERAL, n - pos)
        best_cost = 1 + max_literal + cost[pos + max_literal]
        best_choice = ("literal", max_literal)

        for length in range(1, max_literal):
            candidate = 1 + length + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("literal", length)

        for length in range(MIN_MATCH, match_length[pos] + 1):
            candidate = MATCH_COST + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("match", length)

        cost[pos] = best_cost
        choice[pos] = best_choice

    result: list[tuple[str, int, int]] = []
    pos = 0
    while pos < n:
        selected = choice[pos]
        if selected is None:
            raise RuntimeError(f"missing parse choice at {pos}")
        kind, length = selected
        result.append((kind, length, 0 if kind == "literal" else match_distance[pos]))
        pos += length
    return result


def compress(data: bytes) -> bytes:
    out = bytearray()
    pos = 0
    for kind, length, distance in optimal_parse(data):
        if kind == "literal":
            out.append(length - 1)
            out.extend(data[pos : pos + length])
        else:
            offset = distance - 1
            out.append(0x80 | (length - MIN_MATCH))
            out.extend(struct.pack("<H", offset))
        pos += length
    return bytes(out)


def decompress(data: bytes, expected_size: int) -> bytes:
    out = bytearray()
    pos = 0
    while len(out) < expected_size:
        if pos >= len(data):
            raise ValueError("truncated stream")
        token = data[pos]
        pos += 1
        if token < 0x80:
            length = token + 1
            if pos + length > len(data):
                raise ValueError("truncated literal")
            out.extend(data[pos : pos + length])
            pos += length
        else:
            if pos + 2 > len(data):
                raise ValueError("truncated match")
            length = (token & 0x7F) + MIN_MATCH
            distance = struct.unpack_from("<H", data, pos)[0] + 1
            pos += 2
            if distance > len(out):
                raise ValueError("match points before output start")
            for _ in range(length):
                out.append(out[-distance])
        if len(out) > expected_size:
            raise ValueError("decoded output exceeds expected size")
    if pos != len(data):
        raise ValueError("trailing compressed data")
    return bytes(out)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss16_optimal.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = compress(source)
    if decompress(encoded, len(source)) != source:
        raise SystemExit("LZSS16 round-trip failed")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded)}")
    print(f"compressed_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
