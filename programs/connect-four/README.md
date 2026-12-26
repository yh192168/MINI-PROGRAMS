# Connect Four

**Verified candidate: 592 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `67f62e4a8e1817d0e0159abb6107319ddc7fbb7c4f93916fad590ad4e9bbd82b`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions`. The complete executable contains one `PT_LOAD` segment. Its unused ELF section-header table is removed, while all loadable code/data and required ELF headers remain included in the size.

## Behavior contract

- Board: 7 columns × 6 rows; pieces fall to the lowest free row.
- X moves first; players alternate.
- Four connected pieces horizontally, vertically, or diagonally win.
- A full board with no winner is a draw.
- Tiny protocol input: two little-endian 64-bit bitboards (X then O) and one side byte (0=X, 1=O), 17 bytes total.
- Tiny output: 0–6 for the leftmost available column, 7 for a finished game, 8 for an invalid position/input.

The board uses seven bits per column; the seventh bit is a sentinel and must remain clear. The reference rules implementation validates gravity, overlap, wins and draws. The tiny candidate returns the leftmost available column and does not search for a strategic move.

## Compiler comparison

All five profiles were built, reduced to the same one-`PT_LOAD` format, and tested against the protocol oracle:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 640 |
| `-Oz -flto` | 608 |
| `-Oz -flto -fno-inline-small-functions` | **592** |
| `-Oz -flto -fno-jump-tables` | 608 |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | 592 |

## Verification and build

GitHub Actions run [#51893724602](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51893724602) passed the reference rule tests—including an explicit O-side win test—and **5,635 reachable-position protocol cases**, plus 2 malformed-input cases across all five compiler profiles. All 5 binaries had one load segment and no undefined external symbols.

```sh
make -C programs connect-four-build
make -C programs connect-four-test
make -C programs size
```

The 592-byte result is a reproducible engineering candidate, not a Guinness-certified record.
