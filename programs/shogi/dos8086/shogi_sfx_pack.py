#!/usr/bin/env python3
"""One-level byte-pair compressor for the DOS 8086 Shogi SFX experiment.

The resulting COM contains the compressed token stream, a tiny dictionary
expander and the original program's code assembled for its final RAM address.
This is intentionally not a general-purpose compressor.
"""
from __future__ import annotations

import argparse
from collections import Counter
from pathlib import Path


def nonoverlap_count(data: bytes, pair: bytes, reserved: set[int]) -> int:
    count = i = 0
    while i + 1 < len(data):
        if data[i] not in reserved and data[i + 1] not in reserved and data[i:i + 2] == pair:
            count += 1
            i += 2
        else:
            i += 1
    return count


def encode(data: bytes):
    used = set(data)
    code_start = None
    for start in range(256 - 6 + 1):
        if all(value not in used for value in range(start, start + 6)):
            code_start = start
            break
    if code_start is None:
        raise ValueError("no six-byte unused code range for one-byte dictionary tokens")

    reserved = set(range(code_start, code_start + 6))
    marker = next((value for value in range(256) if value not in used and value not in reserved), None)
    if marker is None:
        raise ValueError("no unused end marker")

    work = data
    dictionary: list[bytes] = []
    for code in range(code_start, code_start + 6):
        counts = Counter(work[i:i + 2] for i in range(len(work) - 1)
                         if work[i] not in reserved and work[i + 1] not in reserved)
        candidates = sorted(counts)
        best_pair = None
        best_count = 0
        for pair in candidates:
            count = nonoverlap_count(work, pair, reserved)
            if count > best_count:
                best_count, best_pair = count, pair
        # Each dictionary entry costs two table bytes. Keep only substitutions
        # whose repeated pair appears at least three times.
        if best_pair is None or best_count < 3:
            break
        out = bytearray()
        i = 0
        while i < len(work):
            if i + 1 < len(work) and work[i:i + 2] == best_pair:
                out.append(code)
                i += 2
            else:
                out.append(work[i])
                i += 1
        work = bytes(out)
        dictionary.append(best_pair)

    stream = work + bytes([marker])
    first = bytes(pair[0] for pair in dictionary)
    second = bytes(pair[1] for pair in dictionary)
    table = first + second

    decoded = bytearray()
    for token in stream[:-1]:
        if code_start <= token < code_start + len(dictionary):
            index = token - code_start
            decoded.extend((first[index], second[index]))
        else:
            decoded.append(token)
    if bytes(decoded) != data:
        raise AssertionError("dictionary round-trip failed")

    return stream, table, code_start, len(dictionary), marker


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("input", type=Path)
    parser.add_argument("stream", type=Path)
    parser.add_argument("dictionary", type=Path)
    parser.add_argument("include", type=Path)
    args = parser.parse_args()

    original = args.input.read_bytes()
    stream, table, code_start, count, marker = encode(original)
    args.stream.write_bytes(stream)
    args.dictionary.write_bytes(table)
    args.include.write_text(
        f"%define SFX_CODE_START {code_start}\n"
        f"%define SFX_CODE_END {code_start + count - 1}\n"
        f"%define SFX_CODE_COUNT {count}\n"
        f"%define SFX_END_MARKER {marker}\n",
        encoding="ascii",
    )
    print(
        f"SFX pair dictionary: input={len(original)} stream={len(stream)} "
        f"dictionary={len(table)} ({count} pairs) code-range="
        f"{code_start:#04x}-{code_start + count - 1:#04x} marker={marker:#04x}"
    )


if __name__ == "__main__":
    main()
