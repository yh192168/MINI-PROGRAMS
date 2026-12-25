#!/usr/bin/env python3
"""Compare the freestanding Chess executable with the reference CLI."""
import subprocess
import sys

if len(sys.argv) != 3:
    raise SystemExit("usage: tiny_protocol_test.py TINY REFERENCE")

tiny, reference = sys.argv[1:]
positions = [
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
    "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1",
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
    "7k/P7/8/8/8/8/8/7K w - - 0 1",
    "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",
    "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",
    "4k3/8/8/8/8/8/8/K3R3 w - - 0 1",
]
for i, fen in enumerate(positions):
    data = (fen + "\n").encode()
    a = subprocess.run([tiny], input=data, stdout=subprocess.PIPE, check=True).stdout
    b = subprocess.run([reference], input=data, stdout=subprocess.PIPE, check=True).stdout
    if a != b:
        raise SystemExit(f"position {i}: tiny={a!r}, reference={b!r}")
print(f"Freestanding Chess protocol: PASS ({len(positions)} FEN positions)")
