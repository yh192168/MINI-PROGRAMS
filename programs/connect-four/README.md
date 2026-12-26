# Connect Four

**Verified candidate: 608 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `d221d05fb83e088e26a19ba874c8cdb2d75fd21584ac10d680dc39a4cc816d57`

The complete executable contains one `PT_LOAD` segment. Its unused ELF section-header table is removed, while all loadable code/data and required ELF headers remain included in the size.

## Behavior contract

- Board: 7 columns × 6 rows; pieces fall to the lowest free row.
- X moves first; players alternate.
- Four connected pieces horizontally, vertically, or diagonally win.
- A full board with no winner is a draw.
- Tiny protocol input: two little-endian 64-bit bitboards (X then O) and one side byte (0=X, 1=O), 17 bytes total.
- Tiny output: 0–6 for the leftmost available column, 7 for a finished game, 8 for an invalid position/input.

The board uses seven bits per column; the seventh bit is a sentinel and must remain clear. The reference rules implementation validates gravity, overlap, wins and draws. The tiny candidate returns the leftmost available column and does not search for a strategic move.

## Verification and build

GitHub Actions run [#51890430514](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51890430514) passed the reference rule tests and **5,635 reachable-position protocol cases**, plus 2 malformed-input cases. The candidate had no undefined external symbols.

```sh
make -C programs connect-four-build
make -C programs connect-four-test
make -C programs size
```

The 608-byte result is a reproducible engineering candidate, not a Guinness-certified record.
