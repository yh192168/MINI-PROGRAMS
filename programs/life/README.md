# Conway's Game of Life

**Initial implementation:** 8x8 finite-grid simulator. The compact profile computes 0–255 generations from a binary input packet and emits the resulting grid.

This project starts with a tightly specified finite board instead of an unbounded or display-dependent simulation. The border outside the 8x8 grid is always dead; the grid does not wrap.

## Behavior contract

- Eight rows, eight cells per row; one byte per row, bit 0 is the leftmost cell.
- Conway's standard B3/S23 rules, with all cells updated simultaneously.
- Input: generation count byte followed by eight row bytes.
- Output: eight row bytes after the requested number of generations.
- Zero generations return the initial grid; short input exits non-zero without writing output.

The reference API supports a single step or an arbitrary number of steps and allows in-place updates. The tiny executable is a deterministic simulator, not a graphical interactive game.

## Verification and build

The reference tests cover empty space, a still-life block, a blinker, finite-edge behavior, null arguments, and aliased input/output. The independent Python oracle checks randomized positions and generation counts.

    make -C programs life-build
    make -C programs life-test

The first measured candidate and its hash will be recorded after the compiler matrix and CI tests complete. This is an engineering candidate, not a Guinness-certified record.
