# 8x8 perfect maze protocol

## Generator

- Grid: 8 columns by 8 rows, 64 cells.
- Generator: iterative randomized depth-first search (recursive-backtracker equivalent).
- PRNG: xorshift32 with shifts 13, 17, and 5.
- Seed: a 32-bit unsigned integer; seed zero is replaced by `0x6d2b79f5`.
- Candidate direction order: North, East, South, West.
- Selection: next PRNG value modulo the number of unvisited in-bounds neighbors.
- Result: a perfect maze; all 64 cells are connected and there are exactly 63 undirected passages.

## Binary interface

Input is four bytes containing the seed in little-endian order. One blocking read must return all four bytes. Short input exits non-zero without output; trailing bytes are ignored.

Output is 64 bytes, one per cell in row-major order. Bits 0–3 indicate open passages to North, East, South, and West respectively. The outside boundary is always closed. A passage is represented symmetrically in both adjacent cells.

The tiny Linux x86-64 ELF uses one blocking read and one blocking write. The reference implementation is readable C; the Python oracle independently reproduces the specified generator and checks connectivity, symmetry, boundaries, and edge count.
