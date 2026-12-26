# Tic-Tac-Toe

**Verified candidate: 496 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `0e2563870a3796262f61f6e8648372c712159f5f082c388700f6628044d583eb`

The complete ELF has one `PT_LOAD` segment. Its section-header table is removed; the ELF header and program header remain part of the 496-byte measurement. The executable has no C-library, dynamic-loader, or undefined-symbol dependency.

## Behavior contract

- X moves first; board squares are numbered row-major from 0 to 8.
- Input is five bytes: little-endian X bitboard (16 bits), little-endian O bitboard (16 bits), then side to move (0=X, 1=O).
- Output is one byte: 0–8 for the first empty square while the game is ongoing, 9 for a finished game, or 10 for an invalid position/input.
- The selector detects row, column, and diagonal wins, draws, overlapping marks, and out-of-range bits.

The readable reference implementation additionally supports applying moves and querying status. It is kept separate from the tiny first-empty selector, which intentionally does not perform strategic search.

## Verification and build

GitHub Actions run [#51890430514](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51890430514) passed the reference rule tests and **1,008 tiny-protocol positions**. The candidate had no undefined external symbols.

```sh
make -C programs ttt-build
make -C programs ttt-test
make -C programs size
```

The 496-byte result is a reproducible engineering candidate, not a Guinness-certified record.
