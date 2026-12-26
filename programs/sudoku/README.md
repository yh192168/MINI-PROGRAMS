# Sudoku Solver

**Smallest verified candidate: 821 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `216bbab8965eb5fc01b1f2bfc78066d11e571ff0e5179ccd6546b196e0e75236`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions` and the first-empty-cell backtracking policy. It is statically linked, has one `PT_LOAD` segment, and has no C-library, dynamic-loader, or undefined-symbol dependency.

## Behavior contract

- Standard 9×9 Sudoku; each row, column, and 3×3 box must contain digits 1–9 exactly once.
- Input: 81 raw bytes in row-major order. Values 1–9 are givens; 0 is an empty cell; values above 9 are invalid.
- Output: 82 bytes. Byte 0 is status (0 = invalid/unsatisfiable, 1 = unique solution, 2 = at least two solutions). Bytes 1–81 contain the first solution, or all zeroes when status is 0.
- Search stops after the second solution, which is sufficient to distinguish uniqueness.
- The tiny profile uses one blocking `read` for all 81 input bytes and one blocking `write` for the 82-byte result. Partial reads/writes are not retried.

The selected first-empty search is smaller but may explore more branches than a minimum-remaining-values search. A **991-byte MRV alternative** is retained as `sudoku-mrv-linux-x86_64` (SHA-256 `76c42f6f5960f5e9ca414217d1681b1c1a81010626f5a2e27c933426ed0d3535`). Both variants implement the same result contract.

## Compiler comparison

All five GCC profiles were checked against the same protocol oracle, including a sparse hard puzzle:

| Compiler profile | First-empty | MRV |
|---|---:|---:|
| `-Os -flto` | 858 B | 1,038 B |
| `-Oz -flto` | 821 B | 991 B |
| `-Oz -flto -fno-inline-small-functions` | **821 B** | **991 B** |
| `-Oz -flto -fno-jump-tables` | 821 B | 991 B |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | 821 B | 991 B |

The first-empty policy saves **170 bytes** versus MRV at the selected profile.

## Verification and build

- Reference C tests passed: standard unique puzzle, sparse hard unique puzzle, empty grid with multiple solutions, duplicate givens, out-of-range cell value, unsatisfiable but locally consistent clues, and NULL-argument checks.
- The independent Python oracle validates all rows, columns, boxes, and original clues; checks all six puzzle classes; rejects two short inputs; and verifies trailing-input behavior.
- Both variants passed all five compiler profiles, one-`PT_LOAD` checks, and no-undefined-symbol checks.
- The compiler matrix passed in [GitHub Actions run #51898358318](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51898358318); the integrated repository build/size workflow passed in [run #51898358358](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51898358358).

```sh
make -C programs sudoku-build   # 821 B first-empty + 991 B MRV
make -C programs sudoku-test
make -C programs size
```

This project is a solver, not a puzzle generator or a Guinness-certified record.
