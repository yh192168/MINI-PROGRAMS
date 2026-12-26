# Sudoku Solver

Initial implementation: a compact standard 9×9 Sudoku solver with solution-count classification.

Input is 81 row-major bytes (0 = empty, 1–9 = given). Output is one status byte plus 81 board bytes. Status 0 means invalid/unsatisfiable, 1 means exactly one solution, and 2 means at least two solutions. The search stops after finding two solutions; it does not enumerate all completions.

The reference implementation uses row/column/box bitmasks and minimum-remaining-values backtracking. The independent Python test checks the returned solution, all original clues, and the no-solution/unique/multiple status cases.

The tiny Linux x86-64 candidate uses direct syscalls and one-shot input/output; exact size will be recorded after the compiler matrix.

```sh
make -C programs sudoku-build
make -C programs sudoku-test
```

This is a verifiable solver, not a puzzle generator or a Guinness-certified record.
