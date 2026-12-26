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
    "rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 3",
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
invalid_positions = [
    "8/8/8/8/8/8/8/8 w - - 0 1",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w QZ - 0 1",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - i9 0 1",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - - -1 1",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - - 0 0",
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - - 0 4294967296",
]
for i, fen in enumerate(invalid_positions):
    data = (fen + "\n").encode()
    for label, executable in (("tiny", tiny), ("reference", reference)):
        result = subprocess.run([executable], input=data, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if result.returncode == 0 or result.stdout:
            raise SystemExit(f"invalid position {i} accepted by {label}: rc={result.returncode}, out={result.stdout!r}")
print(f"Freestanding Chess protocol: PASS ({len(positions)} valid, {len(invalid_positions)} invalid FEN cases)")
