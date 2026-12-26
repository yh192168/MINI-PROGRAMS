# Conway's Life — compact protocol specification

## Grid and rules

- The grid is exactly 8 columns by 8 rows.
- Each row is one byte. Bit 0 is the leftmost cell; bit 7 is the rightmost cell.
- Cells outside the 8x8 grid are permanently dead. There is no wrapping.
- A live cell survives with 2 or 3 live neighbors.
- A dead cell becomes live with exactly 3 live neighbors.
- Every update uses the previous generation simultaneously.

## Binary interface

Input is exactly 9 required bytes:

1. Generation count, unsigned 8-bit value from 0 to 255.
2. Eight row bytes, from top to bottom.

The program computes that many generations. It writes exactly 8 output bytes, one for each row. A generation count of zero returns the input grid unchanged. Additional bytes after the first 9 are ignored. EOF before all 9 required bytes causes a non-zero exit status and no output.

## Measured target

The tiny profile is a Linux x86-64 statically linked freestanding ELF using only read, write, and exit syscalls. The full ELF, including headers and its single load segment, is measured. The C reference and Python oracle are verification tools, not runtime dependencies of the binary.
