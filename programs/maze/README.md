# 8x8 Perfect Maze Generator

Initial implementation: deterministic generation of a perfect 8x8 maze from a 32-bit seed.

## Behavior contract

The generator uses iterative randomized depth-first search with xorshift32. Each cell is encoded as one byte with bit 0 = north opening, bit 1 = east, bit 2 = south, and bit 3 = west. The result has 64 connected cells and exactly 63 undirected passages. All outside boundaries are closed and all openings are symmetric.

Tiny protocol: four seed bytes (little-endian) in, one 64-byte row-major wall-opening map out. The tiny program expects all four input bytes in one blocking read and sends the result in one blocking write. It is a maze data generator, not an interactive maze game or renderer.

## Verification

The readable reference tests validate 258 seeds. The independent Python test reproduces the deterministic PRNG and DFS, compares complete 64-byte outputs for 135 seeds, rejects short input, and checks boundary closure, symmetric passages, connectivity, and the 63-edge tree invariant.

The first candidate size and hash will be recorded after the CI compiler matrix completes. This is an engineering candidate, not a Guinness-certified record.

```sh
make -C programs maze-build
make -C programs maze-test
```
