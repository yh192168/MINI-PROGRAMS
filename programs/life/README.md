# Conway's Game of Life

**Verified candidate: 541 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `775fa11d07b56c9ca4564d62cc6f679fd6941f43541e65f3ece0b358491dc770`

The selected profile is built with GCC `-Oz -flto -fno-inline-small-functions`. The complete ELF has one `PT_LOAD` segment, no section-header table, no C library, no dynamic loader, and no undefined external symbols.

## Behavior contract

- The grid is exactly 8 columns by 8 rows; each row is one byte, bit 0 is the leftmost cell.
- Conway's standard B3/S23 rules apply. All cells update simultaneously.
- Cells outside the 8x8 grid are permanently dead. The grid does not wrap.
- Input: one generation-count byte (0–255), followed by eight row bytes.
- Output: eight row bytes after the requested number of generations.
- Zero generations return the initial grid. Short input exits non-zero without output; trailing bytes are ignored.

The reference API supports one step or multiple generations and safely supports in-place updates. The tiny executable is a deterministic finite-grid simulator, not a graphical interactive game.

## Compiler comparison

Five profiles were compiled, reduced to the same one-`PT_LOAD` ELF format, and checked against the independent Python oracle:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 547 |
| `-Oz -flto` | **541** |
| `-Oz -flto -fno-inline-small-functions` | **541** |
| `-Oz -flto -fno-jump-tables` | **541** |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | **541** |

The selected common project profile retains `-fno-inline-small-functions`, matching the other compact Linux mini-games; it ties the three other `-Oz` profiles.

A bit-sliced row-byte implementation was also measured at **602 B** under every compiler profile (SHA-256 `1311b5ebbcbbb2f224e80458986de4c94d5f935f0680cb5dbec0ccf3c06877c8`). Although it computes all eight neighbor masks in parallel, its additional bit-plane operations increase code size by 61 bytes. It is preserved in `experiments/bitboard.c` but rejected as the size-minimized implementation.

## Verification and build

- Reference tests passed: empty board, stable block, blinker, edge behavior, NULL arguments, and source/destination aliasing.
- The independent Python oracle passed **1,206 deterministic board/generation cases**, 3 short-input rejections, and trailing-input behavior, across all five compiler profiles.
- Every candidate had one load segment and no undefined external symbols.
- The full repository Makefile test and size workflow passed in [GitHub Actions run #51894425065](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51894425065); the five-profile compiler matrix passed in [run #51894425060](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51894425060).

```sh
make -C programs life-build
make -C programs life-test
make -C programs size
```

The 541-byte result is a reproducible engineering candidate, not a Guinness-certified record.
