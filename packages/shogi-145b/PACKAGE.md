# Shogi — 145-byte DOS COM package

**Executable:** `bin/shogi-ram-movegen-145b.com`  
**Measured size:** 145 bytes  
**SHA-256:** `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`  
**Target:** Intel 8086 real mode, DOS COM flat binary; assembled with NASM 3.01.

## Contract

The caller supplies a 10×13 mailbox board at 1000h–1081h, a side-to-move byte at 1090h (00h for Black, 80h for White), and output RAM beginning at 1200h. The program emits (from-index,to-index) byte pairs ending in 00 00. The board, workspace, and output buffer are not part of the 145-byte COM image.

This is a pseudo-legal board-move generator, not a playable Shogi engine. It does not implement drops, self-check filtering, promotion choice, checkmate adjudication, or a complete match. The 145-byte candidate must not be described as a 145-byte complete Shogi game.

## Files

- `bin/`: measured COM executable.
- `src/shogi_ram_movegen.asm`: assembly source.
- `tests/dos8086_movegen_test.py`: independent 16-bit emulator oracle.
- `docs/README.md`: upstream project overview.

## Rebuild and test

Requires NASM 3.01 and Python 3 with `unicorn` installed.

```sh
./build.sh
```
