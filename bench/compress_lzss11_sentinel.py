#!/usr/bin/env python3
"""LZSS11 optimal parser with an explicit one-byte end marker.

The maximum distance is capped at 1792 so no valid back-reference token can
be 0xff. The runtime decoder can therefore stop without storing an output
length or comparing an output pointer against a patched end address.
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import sys

import compress_lzss11_optimal as lzss


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss11_sentinel.py INPUT OUTPUT")

    source = pathlib.Path(sys.argv[1]).read_bytes()
    # Keep the full 2,048-byte window. Only the single ambiguous encoding
    # (distance > 1792 with an 18-byte match) is shortened to 17 bytes, so
    # the reserved 0xff end token remains impossible without discarding the
    # useful long-distance matches of lengths 3..17.
    lzss.WINDOW = 2048
    lzss.find_matches = find_matches_without_reserved_ff
    encoded = lzss.compress(source)

    # Validate the LZSS stream before appending the reserved terminator.
    if lzss.decompress(encoded, len(source)) != source:
        raise SystemExit("LZSS11 sentinel round-trip failed")
    if any(token == 0xFF for token in _control_tokens(encoded)):
        raise SystemExit("reserved 0xff token was emitted by the compressor")

    output = encoded + bytes((255,))
    pathlib.Path(sys.argv[2]).write_bytes(output)
    print(f"raw_bytes: {len(source)}")
    print(f"compressed_bytes: {len(encoded)}")
    print("terminator_bytes: 1")
    print(f"total_stream_bytes: {len(output)}")
    print(f"stream_sha256: {hashlib.sha256(output).hexdigest()}")



def find_matches_without_reserved_ff(data: bytes):
    """Find longest matches while reserving the 0xff control token for EOS."""
    positions: dict[bytes, list[int]] = collections.defaultdict(list)
    best_length = [0] * len(data)
    best_distance = [0] * len(data)

    for pos in range(len(data)):
        if pos + lzss.MIN_MATCH <= len(data):
            key = data[pos : pos + lzss.MIN_MATCH]
            maximum = min(lzss.MAX_MATCH, len(data) - pos)
            best = 0
            distance_best = 0

            for previous in reversed(positions.get(key, ())):
                distance = pos - previous
                if distance > lzss.WINDOW:
                    break

                # 0xff would encode exactly (distance 1793..2048, length 18).
                allowed = min(maximum, 17) if distance > 1792 else maximum
                length = lzss.MIN_MATCH
                while length < allowed and data[previous + length] == data[pos + length]:
                    length += 1

                if length > best:
                    best = length
                    distance_best = distance

                # Only a full-length match at a non-reserved distance is final.
                if length == maximum and distance <= 1792:
                    break

            best_length[pos] = best
            best_distance[pos] = distance_best

        if pos + lzss.MIN_MATCH <= len(data):
            positions[data[pos : pos + lzss.MIN_MATCH]].append(pos)

    return best_length, best_distance


def _control_tokens(stream: bytes):
    """Yield token bytes, skipping literal payload and reference low bytes."""
    pos = 0
    while pos < len(stream):
        token = stream[pos]
        yield token
        pos += 1
        if token < 0x80:
            pos += token + 1
        else:
            pos += 1


if __name__ == "__main__":
    main()
