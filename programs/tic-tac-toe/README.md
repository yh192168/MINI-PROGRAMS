# Tic-Tac-Toe

A compact 3×3 board-game move selector with a fully tested reference rule kernel and a freestanding Linux x86-64 protocol executable.

## Behavior contract

- X moves first; board squares are numbered row-major from 0 to 8.
- Input is five bytes: little-endian X bitboard (16 bits), little-endian O bitboard (16 bits), then side to move (0=X, 1=O).
- Output is one byte: 0–8 for the first empty legal square, 9 for a finished game, or 10 for an invalid position/input.
- The selector detects row, column, and diagonal wins, draws, overlapping marks, and out-of-range bits.

The reference implementation additionally supports applying moves and querying status. It is kept readable and independently tested.

## Build and test

```sh
make -C programs ttt-build
make -C programs ttt-tiny-build
make -C programs ttt-test
```

No record-size claim is made until CI has measured the complete executable and its protocol tests.
