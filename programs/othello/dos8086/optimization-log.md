# Othello DOS COM size optimization log — v21 to v23

All measurements below use NASM 3.01, `nasm -f bin`, a flat 8086 DOS COM image with `org 100h`, and the complete assembled code+data image. Default and `-Ox` outputs are identical for the passing candidates.

| Version | Bytes | Test status | Notes |
|---|---:|---|---|
| v17 | 58 | PASS | Earlier minimum standalone candidate; DF=0 precondition |
| v18 | 52 | PASS | Caller-prepared payload; not standalone |
| v19 | 48 | PASS | Caller-prepared register payload; not standalone |
| v20 | 49 | PASS | Caller-preloaded direction-table pointer; larger than v19 |
| v21 | 58 | PASS | REPNE SCASB scan; DI returns matching mailbox cell |
| v22 | 56 | FAIL | Biased ray delta was used for all ray steps, so multi-disc rays fail |
| v23 | **57** | PASS | Corrected SCASB ray stepping; DI returns one byte past the move cell |

## v22 failure

v22 used a direction delta biased by one byte because `SCASB` leaves DI one byte beyond the scanned cell. That correction is useful for addressing the first adjacent cell, but it must not be reused unchanged as the ray stride. The first adjacent cell is read at the biased address; the movement delta is then restored to the actual direction. v22 omitted this restoration and therefore did not correctly examine longer rays. It remains in the source tree and is assembled/disassembled in CI, but is excluded from passing tests.

## v23 correction and result

v23 adds one `INC BX` immediately after reading the adjacent cell. This converts the biased first-cell displacement back into the normal signed direction delta before the ray loop continues.

- File: `othello_movegen_v23.asm`
- Complete COM image: 57 bytes
- SHA-256: `a9dace255df585b3bc54e92a8198babebb5804fd81037aa83124f2b85ade4b1c`
- Assembler: NASM 3.01
- Both `nasm -f bin` and `nasm -Ox -f bin`: 57 bytes, same hash
- Verification: 737 deterministic game positions and 19 directional/ray-length cases passed for both outputs
- GitHub Actions run: [51864581336](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51864581336)

## Interface caveats

The mailbox at DS:1000h is 10×10. The playable 8×8 cells are surrounded by a sentinel border. Tags are empty=1, own=0, opponent=80h, border=2. The caller supplies ES=DS and DF=0. The program returns DI as the address one byte after the first legal square; 1064h represents no available move. The caller must test the other side to distinguish a forced pass from a finished game.

The program chooses the first legal square in row-major order. It does not apply the flips, manage a full match, read an external board file, or render a user interface. The 48-byte v19 payload is smaller but relies on caller-preloaded registers and is not a standalone COM executable. The 57-byte v23 image is the current smallest verified standalone DOS COM candidate in this repository; it is not a Guinness-certified record.

## Repository publication

The Othello project README, DOS COM experiment README, registry entry, repository overview, and project website were synchronized to identify v23 as the 57-byte verified standalone candidate. The Linux compact binary profile remains separately listed at 520 bytes. These are distinct executable contracts and must not be ranked as equivalent builds.

For v23 callers, subtract 1001h from DI to obtain the selected 10×10 mailbox cell index (11–88). The no-move sentinel is the distinct absolute pointer 1064h.
