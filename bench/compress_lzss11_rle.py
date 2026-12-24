#!/usr/bin/env python3
"""LZSS11 with one-byte RLE tokens and an explicit 0xff terminator.

Tokens:
  00xxxxxx / 0xxxxxxx: literal run of 1..128 bytes (one header + bytes)
  10xxxxxx: back-reference (two bytes), direct distance 1..1791, length 3..18
  1111xxxx except 0xff: repeat previous output byte 3..17 times (one byte)
  0xff: end of stream

The 1791-byte maximum long-reference distance leaves 0xf0..0xff free for
single-byte repeat tokens and the end marker.
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import random
import sys

WINDOW = 1791
MIN_MATCH = 3
MAX_MATCH = 18
MAX_LITERAL = 128
RLE_BASE = 0xF0
EOS = 0xFF


def find_matches(data: bytes):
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
                while length < maximum and data[previous + length] == data[pos + length]:
                    length += 1
                if length > best:
                    best = length
                    best_distance_at_pos = distance
                if length == maximum:
                    break
            best_length[pos] = best
            best_distance[pos] = best_distance_at_pos

        if pos + MIN_MATCH <= len(data):
            positions[data[pos : pos + MIN_MATCH]].append(pos)

    return best_length, best_distance


def find_rle_lengths(data: bytes) -> list[int]:
    lengths = [0] * len(data)
    for pos in range(1, len(data)):
        if data[pos] != data[pos - 1]:
            continue
        maximum = min(17, len(data) - pos)
        length = 1
        while length < maximum and data[pos + length] == data[pos - 1]:
            length += 1
        if length >= MIN_MATCH:
            lengths[pos] = length
    return lengths


def optimal_parse(data: bytes):
    n = len(data)
    match_length, match_distance = find_matches(data)
    rle_length = find_rle_lengths(data)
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
            candidate = 2 + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("match", length)

        for length in range(MIN_MATCH, rle_length[pos] + 1):
            candidate = 1 + cost[pos + length]
            if candidate < best_cost:
                best_cost = candidate
                best_choice = ("rle", length)

        cost[pos] = best_cost
        choice[pos] = best_choice

    result = []
    pos = 0
    while pos < n:
        selected = choice[pos]
        if selected is None:
            raise RuntimeError(f"no parse decision at {pos}")
        kind, length = selected
        distance = match_distance[pos] if kind == "match" else 0
        result.append((kind, length, distance))
        pos += length
    return result


def compress(data: bytes) -> bytes:
    output = bytearray()
    pos = 0
    for kind, length, distance in optimal_parse(data):
        if kind == "literal":
            output.append(length - 1)
            output.extend(data[pos : pos + length])
        elif kind == "rle":
            if pos == 0 or data[pos] != data[pos - 1]:
                raise ValueError("RLE token has no matching previous byte")
            output.append(RLE_BASE + length - MIN_MATCH)
        elif kind == "match":
            if not (1 <= distance <= WINDOW):
                raise ValueError(f"distance out of range: {distance}")
            token = 0x80 | ((distance >> 8) << 4) | (length - MIN_MATCH)
            if token >= RLE_BASE:
                raise ValueError("back-reference collides with RLE/EOS token")
            output.extend((token, distance & 0xFF))
        else:
            raise ValueError(f"unknown token kind: {kind}")
        pos += length
    return bytes(output)


def decompress(stream: bytes, expected_size: int) -> bytes:
    output = bytearray()
    pos = 0
    saw_eos = False
    while pos < len(stream):
        token = stream[pos]
        pos += 1
        if token == EOS:
            saw_eos = True
            break
        if token < 0x80:
            length = token + 1
            if pos + length > len(stream):
                raise ValueError("truncated literal")
            output.extend(stream[pos : pos + length])
            pos += length
        elif token >= RLE_BASE:
            length = (token & 0x0F) + MIN_MATCH
            if not output:
                raise ValueError("RLE token before first output byte")
            previous = output[-1]
            output.extend((previous,) * length)
        else:
            if pos >= len(stream):
                raise ValueError("truncated back-reference")
            distance = (((token & 0x70) << 4) | stream[pos])
            pos += 1
            length = (token & 0x0F) + MIN_MATCH
            if not (1 <= distance <= WINDOW) or distance > len(output):
                raise ValueError("invalid back-reference distance")
            for _ in range(length):
                output.append(output[-distance])
        if len(output) > expected_size:
            raise ValueError("decoded output too long")

    if len(output) != expected_size:
        raise ValueError(f"decoded {len(output)} bytes, expected {expected_size}")
    if not saw_eos:
        raise ValueError("missing end-of-stream marker")
    if pos != len(stream):
        raise ValueError("trailing bytes after end-of-stream marker")
    return bytes(output)


def self_test() -> int:
    rng = random.Random(0x5A17)
    corpora = [
        b"",
        b"A",
        b"AAA",
        b"A" * 17,
        b"A" * 18,
        b"A" * 257,
        bytes(4096),
        bytes(range(256)) * 8,
        b"abcd" * 2048,
        (b"\x90\x90\x00\x00\xff" * 600),
    ]
    for size in range(1, 140):
        corpora.append(bytes(rng.randrange(8) for _ in range(size)))
        corpora.append(bytes((rng.randrange(4),)) * size)
    for size in (1791, 1792, 2048, 4096):
        corpora.append(bytes(rng.randrange(5) for _ in range(size)))
    for sample in corpora:
        encoded = compress(sample) + bytes((EOS,))
        if decompress(encoded, len(sample)) != sample:
            raise AssertionError(f"round-trip mismatch for {len(sample)} bytes")
    return len(corpora)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss11_rle.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = compress(source) + bytes((EOS,))
    if decompress(encoded, len(source)) != source:
        raise SystemExit("RLE-LZSS round-trip mismatch")
    pathlib.Path(sys.argv[2]).write_bytes(encoded)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded) - 1}")
    print("terminator_bytes: 1")
    print(f"total_stream_bytes: {len(encoded)}")
    print(f"self_test_corpora: {self_test()}")
    print(f"stream_sha256: {hashlib.sha256(encoded).hexdigest()}")


if __name__ == "__main__":
    main()
