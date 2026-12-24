#!/usr/bin/env python3
"""Deterministic round-trip and edge-case tests for the RLE-LZSS stream."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "bench"))
import compress_lzss11_rle as codec

count = codec.self_test()
for n in range(1, 1800):
    data = bytes((n * 17 + i * 13) & 0xff for i in range(n % 31 + 1))
    packed = codec.compress(data) + bytes((codec.EOS,))
    assert codec.decompress(packed, len(data)) == data
print(f"RLE-LZSS tests passed ({count} primary corpora plus 1,799 extra cases).")
