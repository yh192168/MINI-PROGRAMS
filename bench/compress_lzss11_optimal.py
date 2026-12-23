#!/usr/bin/env python3
"""Globally optimal LZSS11 parser for the i386 self-unpacking experiment.

Wire format matches compress_lzss11.py:
- 0xxxxxxx: literal run of 1..128 bytes.
- 1HHHLLLL + low byte: distance 1..2048 and match length 3..18.
The dynamic program minimizes encoded byte count, including literal-run headers.
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import sys

WINDOW = 2048
MAX_MATCH = 18
MIN_MATCH = 3
MAX_LITERAL = 128


def find_matches(data: bytes) -> tuple[list[int], list[int]]:
    positions: dict[bytes, list[int]] = collections.defaultdict(list)
    best_length = [0] * len(data)
    best_distance = [0] * len(data)

    for pos in range(len(data)):
        if pos + MIN_MATCH <= len(data):
            key = data[pos : pos + MIN_MATCH]
            best = 0
            distance_best = 0
            for previous in reversed(positions.get(key, ())):
                distance = pos - previous
                if distance > WINDOW:
                    break
                length = MIN_MATCH
                maximum = min(MAX_MATCH, len(data) - pos)
                while (
                    length < maximum
                    and data[previous + length] == data[pos + length]
                ):
                    length += 1
                if length > best:
                    best = length
                    distance_best = distance
                    if length == maximum:
                        break
            best_length[pos] = best
            best_distance[pos] = distance_best
        if pos + MIN_MATCH <= len(data):
            positions[data[pos : pos + MIN_MATCH]].append(pos)

    return best_length, best_distance


def optimal_parse(data: bytes) -> list[tuple[str, int, int]]:
    n = len(data)
    match_length, match_distance = find_matches(data)
    cost = [0] * (n + 1)
    choice: list[tuple[str, int] | None] = [None] * n

    for pos in range(n - 1, -1, -1):
        max_literal = min(MAX_LITERAL, n - pos)
        best_cost = 1 + max_literal + cost[pos + max_literal]
        best_choice: tuple[str, int] = ("literal", max_literal)

        for length in range(1, max_literal):
            candidate = 1 + length + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("literal", length)

        maximum = match_length[pos]
        for length in range(MIN_MATCH, maximum + 1):
            candidate = 2 + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("match", length)

        cost[pos] = best_cost
        choice[pos] = best_choice

    parse: list[tuple[str, int, int]] = []
    pos = 0
    while pos < n:
        selected = choice[pos]
        if selected is None:
            raise RuntimeError(f"no parse decision at offset {pos}")
        kind, length = selected
        if kind == "literal":
            parse.append((kind, length, 0))
        else:
            parse.append((kind, length, match_distance[pos]))
        pos += length
    return parse


def compress(data: bytes) -> bytes:
    output = bytearray()
    pos = 0
    for kind, length, distance in optimal_parse(data):
        if kind == "literal":
            output.append(length - 1)
            output.extend(data[pos : pos + length])
        else:
            offset = distance - 1
            token = (
                0x80
                | (((offset >> 8) & 0x07) << 4)
                | (length - MIN_MATCH)
            )
            output.append(token)
            output.append(offset & 0xFF)
        pos += length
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
            if pos + length > len(data):
                raise ValueError("truncated literal run")
            output.extend(data[pos : pos + length])
            pos += length
        else:
            if pos >= len(data):
                raise ValueError("truncated back-reference")
            distance = (((token & 0x70) << 4) | data[pos]) + 1
            pos += 1
            length = (token & 0x0F) + MIN_MATCH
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
        raise SystemExit("usage: compress_lzss11_optimal.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = compress(source)
    decoded = decompress(encoded, len(source))
    if decoded != source:
        raise SystemExit("internal LZSS11 optimal round-trip check failed")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded)}")
    print(f"compressed_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
