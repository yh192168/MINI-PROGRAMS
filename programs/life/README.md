# Conway's Game of Life

**Smallest verified candidate: 452 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `e6918608b11a984b3e5221c3542e0e0e92c1b2e5a81ac695da09a6300b1adecc`

This is the single-read/single-write profile, built with GCC `-Oz -flto -fno-inline-small-functions`. It requires one blocking `read` to return the full 9-byte input record and one `write` to return the full 8-byte result. Partial reads or writes are not retried. For callers that need partial-I/O tolerance, the repository also retains a **541-byte streaming candidate** (SHA-256 `775fa11d07b56c9ca4564d62cc6f679fd6941f43541e65f3ece0b358491dc770`) which loops until all bytes are transferred.

Both binaries have one `PT_LOAD` segment, no section-header table, no C library, no dynamic loader, and no undefined external symbols.

## Behavior contract

- The grid is exactly 8 columns by 8 rows; each row is one byte, bit 0 is the leftmost cell.
- Conway's standard B3/S23 rules apply. All cells update simultaneously.
- Cells outside the 8x8 grid are permanently dead. The grid does not wrap.
- Input: one generation-count byte (0–255), followed by eight row bytes.
- Output: eight row bytes after the requested number of generations.
- Zero generations return the initial grid. Short input exits non-zero without output; trailing bytes are ignored.
- The 452-byte profile uses one blocking read and one blocking write; the 541-byte profile retries partial transfers.

The reference API supports one step or multiple generations and safely supports in-place updates. Neither tiny executable is a graphical interactive game.

## Compiler comparison

Five compiler profiles were tested for each protocol profile, with identical ELF minimization and the independent Python oracle:

| Profile | Single-I/O candidate | Streaming candidate |
|---|---:|---:|
| `-Os -flto` | 458 B | 547 B |
| `-Oz -flto` | **452 B** | 541 B |
| `-Oz -flto -fno-inline-small-functions` | **452 B** | **541 B** |
| `-Oz -flto -fno-jump-tables` | **452 B** | **541 B** |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | **452 B** | **541 B** |

The selected common project build uses `-fno-inline-small-functions`; on the single-I/O candidate it ties the three other `-Oz` profiles.

## Rejected kernel experiments

| Kernel | Bytes | Decision |
|---|---:|---|
| Bit-sliced row-byte neighbor counter | 602 B | Rejected; 150 B larger than the single-I/O candidate. |
| 64-bit whole-board bit-sliced counter | 704 B | Rejected; 252 B larger than the single-I/O candidate. |

Both sources remain under `experiments/` with hashes and protocol-oracle evidence in `programs/registry.json`. Neither bit-sliced approach reduced code size on this target.

## Verification and build

- Reference tests passed: empty board, stable block, blinker, edge behavior, NULL arguments, and source/destination aliasing.
- The independent Python oracle passed **1,206 deterministic board/generation cases**, 3 short-input rejections, and trailing-input behavior for all tested variants.
- All candidates had one load segment and no undefined external symbols.
- Full repository tests and size reporting passed in [GitHub Actions run #51895059035](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51895059035).
- Five-profile compiler matrix for scalar, bit-sliced, 64-bit, and single-I/O variants passed in [run #51895059032](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51895059032).

```sh
make -C programs life-build       # 452 B single-I/O profile + 541 B streaming profile
make -C programs life-test
make -C programs size
```

These are reproducible engineering candidates, not Guinness-certified records.
