#!/usr/bin/env python3
"""LZSS11 optimal parser with direct distance fields and an EOS marker.

Back-reference offsets encode distance (1..2040), not distance-minus-one.
This removes the decoder's final increment. The 2040-byte window keeps the
reserved 0xff match token unreachable, including 18-byte matches.
"""
from __future__ import annotations

import hashlib
import pathlib
import sys

import compress_lzss11_optimal as lzss


WINDOW = 2040


def compress(data: bytes) -> bytes:
    lzss.WINDOW = WINDOW
    output = bytearray()
    pos = 0
    for kind, length, distance in lzss.optimal_parse(data):
        if kind == "literal":
            output.append(length - 1)
            output.extend(data[pos : pos + length])
        else:
            if not (1 <= distance <= WINDOW):
                raise ValueError(f"distance out of range: {distance}")
            token = 0x80 | (((distance >> 8) & 0x07) << 4) | (length - 3)
            if token == 0xFF:
                raise ValueError("reserved end token collision")
            output.extend((token, distance & 0xFF))
        pos += length
    return bytes(output)


def decompress(data: bytes, expected_size: int) -> bytes:
    output = bytearray()
    pos = 0
    while len(output) < expected_size:
        if pos >= len(data):
            raise ValueError("truncated LZSS stream")
        token = data[pos]
        pos += 1
        if token < 0x80:
            length = token + 1
            if pos + length > len(data):
                raise ValueError("truncated literal")
            output.extend(data[pos : pos + length])
            pos += length
        else:
            if pos >= len(data):
                raise ValueError("truncated reference")
            distance = (((token & 0x70) << 4) | data[pos])
            pos += 1
            length = (token & 0x0F) + 3
            if not (1 <= distance <= WINDOW) or distance > len(output):
                raise ValueError("invalid direct-distance reference")
            for _ in range(length):
                output.append(output[-distance])
        if len(output) > expected_size:
            raise ValueError("decoded output too long")
    if pos != len(data):
        raise ValueError("trailing compressed bytes")
    return bytes(output)


def control_tokens(stream: bytes):
    pos = 0
    while pos < len(stream):
        token = stream[pos]
        yield token
        pos += 1
        pos += token + 1 if token < 0x80 else 1


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss11_directdist.py INPUT OUTPUT")
    source = pathlib.Path(sys.argv[1]).read_bytes()
    encoded = compress(source)
    if decompress(encoded, len(source)) != source:
        raise SystemExit("direct-distance LZSS round-trip failed")
    if any(token == 0xFF for token in control_tokens(encoded)):
        raise SystemExit("reserved 0xff token emitted")
    stream = encoded + bytes((255,))
    pathlib.Path(sys.argv[2]).write_bytes(stream)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded)}")
    print("terminator_bytes: 1")
    print(f"total_stream_bytes: {len(stream)}")
    print(f"stream_sha256: {hashlib.sha256(stream).hexdigest()}")


if __name__ == "__main__":
    main()
