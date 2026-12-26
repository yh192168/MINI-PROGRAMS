# 8x8 Perfect Maze Generator

**Verified candidate: 563 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `5dc22c36d020a7aeaed13c66b5c0ac77eaf414dfcfa746115c4f7ac6acbfd5ff`

The selected build uses GCC `-Oz -flto`. It is statically linked, uses direct Linux x86-64 `read`, `write`, and `exit` syscalls, has one `PT_LOAD` segment, and has no C-library, dynamic-loader, or undefined-symbol dependency. The unused ELF section-header table is removed; the 563-byte count includes the complete remaining ELF image and its required headers.

## Behavior contract

- Grid: 8 columns × 8 rows, 64 cells.
- Generator: iterative randomized depth-first search (recursive-backtracker equivalent).
- PRNG: xorshift32, shifts 13, 17, and 5.
- Seed: 32-bit unsigned little-endian value; zero is replaced by `0x6d2b79f5`.
- Candidate direction order: North, East, South, West; choose with next PRNG value modulo unvisited in-bounds directions.
- Output: 64 row-major bytes; bits 0–3 are open passages North, East, South, West.
- All passages are symmetric, all outside boundaries are closed, every cell is reachable, and there are exactly 63 undirected passages (a spanning tree).

The tiny protocol expects a single blocking `read` to return all four seed bytes, then emits the 64-byte map with one blocking `write`. Partial reads/writes are not retried. This is a maze-data generator, not a renderer or interactive maze game.

## Compiler comparison

All five candidates were built, ELF-minimized identically, run against the independent Python oracle, checked for a single load segment, and checked for undefined external symbols:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | **563** |
| `-Oz -flto` | **563** |
| `-Oz -flto -fno-inline-small-functions` | 564 |
| `-Oz -flto -fno-jump-tables` | **563** |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | 564 |

The selected `-Oz -flto` candidate is one byte smaller than the repository-wide no-small-function-inlining profile.

## Verification and build

- Reference tests passed for **258 seeds**, verifying deterministic output, boundaries, reciprocal passages, connectivity of all 64 cells, and the 63-edge tree invariant.
- The independent Python oracle passed **135 deterministic seeds**, compared all 64 output bytes, verified the perfect-maze invariants, rejected 3 short inputs, and checked trailing-input handling.
- All five compiler profiles passed the protocol oracle, single-`PT_LOAD` check, and undefined-symbol check in [GitHub Actions matrix run #51895741508](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51895741508).
- The integrated repository reference/build/size pipeline passed, with the initial 564-byte no-inline profile, in [run #51895741470](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51895741470). The standard Makefile and measurement profiles are now set to 563 bytes and are rerun after this change.

```sh
make -C programs maze-build
make -C programs maze-test
make -C programs size
```

The 563-byte result is a reproducible engineering candidate, not a Guinness-certified record.
