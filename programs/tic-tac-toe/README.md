# Tic-Tac-Toe

**Verified candidate: 480 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `5681014f23dba685443277d744a6ae5d09102376ce61da02a7a7c88b6639eb52`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions`. The complete ELF has one `PT_LOAD` segment. Its section-header table is removed; the ELF header and program header remain part of the 480-byte measurement. The executable has no C-library, dynamic-loader, or undefined-symbol dependency.

## Behavior contract

- X moves first; board squares are numbered row-major from 0 to 8.
- Input is five bytes: little-endian X bitboard (16 bits), little-endian O bitboard (16 bits), then side to move (0=X, 1=O).
- Output is one byte: 0–8 for the first empty square while the game is ongoing, 9 for a finished game, or 10 for an invalid position/input.
- The selector detects row, column, and diagonal wins, draws, overlapping marks, and out-of-range bits.

The readable reference implementation additionally supports applying moves and querying status. The tiny candidate intentionally does not perform strategic search or provide an interactive terminal UI.

## Compiler comparison

All five profiles were built, stripped to the same one-`PT_LOAD` format, and tested against the protocol oracle:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 528 |
| `-Oz -flto` | 496 |
| `-Oz -flto -fno-inline-small-functions` | **480** |
| `-Oz -flto -fno-jump-tables` | 496 |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | 480 |

## Verification and build

GitHub Actions run [#51893724602](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51893724602) passed the reference rule tests and **1,008 tiny-protocol positions** across all five compiler profiles. All 5 binaries had one load segment and no undefined external symbols.

```sh
make -C programs ttt-build
make -C programs ttt-test
make -C programs size
```

The 480-byte result is a reproducible engineering candidate, not a Guinness-certified record.
