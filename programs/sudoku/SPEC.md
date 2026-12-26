# Sudoku solver protocol

## Rules and input

- Standard 9×9 Sudoku: each row, column, and 3×3 box contains digits 1–9 exactly once.
- The input is exactly 81 raw bytes in row-major order.
- Byte values 1–9 are givens; 0 is an empty cell; values above 9 are invalid.
- The solver preserves every given.
- The solver counts solutions only up to two, enough to distinguish no solution, unique solution, and multiple solutions.
- The first solution found is retained when at least one solution exists.

## Output

The program writes exactly 82 bytes:

- Byte 0: status (0 = invalid or unsatisfiable, 1 = unique solution, 2 = at least two solutions).
- Bytes 1–81: the first completed board when status is 1 or 2; all zero when status is 0.

The tiny Linux profile expects a single blocking read to return all 81 input bytes and emits the 82-byte result with one blocking write. Short input or a short output write exits non-zero. Bytes after the first 81 are ignored.

## Implementation

The reference solver uses row, column, and box bitmasks plus minimum-remaining-values backtracking. The Python protocol test independently validates the returned board, all givens, status classification for known puzzle classes, and malformed input behavior.
