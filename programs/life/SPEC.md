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

The compact 452-byte profile (`life-linux-x86_64`) requires a single blocking `read(0, packet, 9)` call to return all nine bytes. A short or interrupted read is treated as an error. It then performs one `write(1, rows, 8)` call and requires all eight bytes to be written; a short write is an error. This makes the protocol smallest when the complete packet is supplied at once (for example, as one write to a pipe). It does not retry partial reads or writes.

The 541-byte streaming profile (`life-stream-linux-x86_64`) retries partial reads and writes until the complete packet and result have been transferred. Both profiles have identical board rules and input/output byte layouts. Additional input bytes after the first 9 are ignored. EOF before the full packet causes a non-zero exit status.

A generation count of zero returns the input grid unchanged.

## Measured target

Both tiny profiles are Linux x86-64 statically linked freestanding ELF files using only `read`, `write`, and `exit` syscalls. The full ELF, including headers and its single load segment, is measured. The C reference and Python oracle are verification tools, not runtime dependencies of either binary.
