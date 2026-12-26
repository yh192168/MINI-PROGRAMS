# Connect Four

A reference rules engine and a compact Linux x86-64 first-legal-column selector.

## Behavior contract

- Board: 7 columns × 6 rows; pieces fall to the lowest free row.
- X moves first; players alternate.
- Four connected pieces horizontally, vertically, or diagonally win.
- A full board with no winner is a draw.
- Tiny protocol input: two little-endian 64-bit bitboards (X then O) and one side byte (0=X, 1=O), 17 bytes total.
- Tiny output: 0–6 for the leftmost available column, 7 for a finished game, 8 for an invalid position/input.

The board uses seven bits per column; the seventh bit is a sentinel and must remain clear. The reference implementation validates gravity and overlap before applying moves.

## Build and test

```sh
make -C programs connect-four-build
make -C programs connect-four-tiny-build
make -C programs connect-four-test
```

No executable-size claim is made until the complete ELF is measured and its protocol tests pass.
