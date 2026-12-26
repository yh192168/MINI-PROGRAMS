# Nim

**Verified candidate: 418 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `ed7ec83789650534d157a1fbaf05fed76ab0ad76e413914e84ae7d145af987f3`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions`. The executable uses Linux x86-64 `read`, `write`, and `exit` syscalls, with no C library, dynamic loader, or undefined external symbols. The complete ELF image has one `PT_LOAD` segment; the unused section-header table is excluded from the measured file.

## Behavior contract

- Input: one byte pile count (1–32), followed by one byte per pile (0–255 stones).
- Output: two bytes, pile index and number of stones to remove.
- The solver uses the XOR (nim-sum) strategy. If the position is winning, it selects the first pile that can be reduced to make the nim-sum zero. If the nim-sum is zero, it makes the first legal one-stone move.
- Terminal output is `FF 00`; malformed input is `FF FF`.

The reference API also applies moves and validates pile counts and removal ranges. The tiny candidate is a move solver, not an interactive terminal match.

## Compiler comparison

All five profiles were built, reduced to the same one-`PT_LOAD` format, and tested against the protocol oracle:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 460 |
| `-Oz -flto` | 446 |
| `-Oz -flto -fno-inline-small-functions` | **418** |
| `-Oz -flto -fno-jump-tables` | 446 |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | 418 |

## Verification and build

GitHub Actions run [#51893724602](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51893724602) passed reference choose/apply tests, **506 valid protocol positions**, and 3 malformed-input cases across all five compiler profiles. All 5 binaries had one load segment and no undefined external symbols.

```sh
make -C programs nim-build
make -C programs nim-test
make -C programs size
```

The 418-byte result is a reproducible engineering candidate, not a Guinness-certified record.
