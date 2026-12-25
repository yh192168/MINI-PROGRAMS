# Othello — 57-byte DOS COM package

**Primary executable:** `bin/othello-v23-57b.com`  
**Measured size:** 57 bytes  
**SHA-256:** `a9dace255df585b3bc54e92a8198babebb5804fd81037aa83124f2b85ade4b1c`  
**Target:** Intel 8086 real mode, flat DOS COM; NASM 3.01.

## Primary DOS COM contract

The caller supplies a normalized 10×10 mailbox at DS:1000h, with ES=DS and DF=0. Cell tags are empty=1, own=0, opponent=80h, and border=2. The program scans row-major order and checks all eight rays. DI returns the address one byte after the first legal square; 1064h means no legal move. The caller queries the other side to distinguish PASS from END.

This is a position-to-move selector only. It does not apply disc flips, retain match history, render a board, or manage a complete game.

## Included Linux alternative

`bin/othello-linux-binary-520b` is a separate 520-byte static Linux x86-64 ELF profile. It accepts 16 bytes (two little-endian 64-bit bitboards) and returns one byte: 0–63 for a move, 64 for PASS, or 65 for END. Its SHA-256 is `3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927`. It also selects a move from a supplied position; it does not apply flips or run a full match.

These two sizes represent different architectures, formats, caller interfaces, and input encodings. They are not like-for-like byte-count comparisons.

## Files

- `bin/`: measured DOS COM and Linux ELF candidates.
- `src/`: assembly, freestanding C, linker script, and ELF minimizer.
- `tests/`: 16-bit emulator differential tests and binary-protocol oracle.
- `docs/`: upstream project specifications and optimization notes.
- `manifest.json`: hashes, platforms, and interface contracts.

## Rebuild and test

Requires NASM 3.01, a GCC-compatible compiler with `-Oz` and LTO, Python 3, and Unicorn.

```sh
./build.sh
```
