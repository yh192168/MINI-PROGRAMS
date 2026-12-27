# Z80 coordinate-to-board move loop

**Experimental component, not a chess game.** This is a flat Z80 binary assembled for a ZX Spectrum 48K environment. It reads four lowercase coordinate characters from the ROM's LAST_K system variable, converts them to source/target square indices, copies one byte on a 64-byte RAM board, and repeats.

## Intended interface

- Start address: decimal 30000 (`0x7530`).
- Keyboard input: four characters, for example `e2e4`.
- Coordinate mapping: a1=0 through h8=63.
- Board RAM: `0x9000..0x903F`, one byte per square.
- Piece encoding: caller-defined nonzero byte values; zero means empty.
- ROM dependency: ZX Spectrum keyboard scanning must update LAST_K at decimal 23560.

## Size target

The source assembles to **57 bytes**. GitHub Actions run [#52046514813](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52046514813) verified the exact byte string and executed it in Z80Ex. SHA-256: `abccc1a9da984f064054bc29dde3b98dbfaf501227f3fcb70e8b397bfd93692b`. The emulator test passed all **4,096 / 4,096** coordinate-to-board transitions.

This image does not:
- initialize the starting chess position;
- display the board or whose turn it is;
- check source ownership or whether a square is occupied;
- validate movement geometry, sliding blockers, or king safety;
- enforce turns, promotion, castling, en passant, checkmate, or draw rules;
- choose a computer reply.

The board is preloaded by the test harness with synthetic byte values. This tests only the coordinate-to-board-state transition. It is a building block, not a record candidate.

## Verification

`test_move_loop.c` emulates the 57-byte image. LAST_K is mocked to supply the four key bytes; the Spectrum ROM keyboard scanner and display are not emulated. For all 64×64 coordinate pairs, the harness verifies that the source becomes empty, the destination receives the source byte, and all other squares are unchanged (a same-square move leaves the byte unchanged).

## Build and test

From the repository root:

```sh
sudo apt-get install z80asm libz80ex-dev
mkdir -p build/chess-z80
z80asm -o build/chess-z80/move-loop.bin programs/chess/experiments/z80/move-loop.asm
cc -std=c11 -O2 -Wall -Wextra -Werror programs/chess/experiments/z80/test_move_loop.c -lz80ex -o build/chess-z80/test-move-loop
build/chess-z80/test-move-loop build/chess-z80/move-loop.bin
```
