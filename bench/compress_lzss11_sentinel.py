#!/usr/bin/env python3
"""LZSS11 optimal parser with an explicit one-byte end marker.

The maximum distance is capped at 1792 so no valid back-reference token can
be 0xff. The runtime decoder can therefore stop without storing an output
length or comparing an output pointer against a patched end address.
"""
from __future__ import annotations

import hashlib
import pathlib
import sys

import compress_lzss11_optimal as lzss


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: compress_lzss11_sentinel.py INPUT OUTPUT")

    source = pathlib.Path(sys.argv[1]).read_bytes()
    lzss.WINDOW = 1792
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
