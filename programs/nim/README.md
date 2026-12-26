# Nim

**Verified candidate: 446 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `59c781d24f518a24fa910f21811573cd43e78eb8af9a27ab91d8bfd879f5942f`

The executable uses Linux x86-64 `read`, `write`, and `exit` syscalls, with no C library, dynamic loader, or undefined external symbols. The complete ELF image has one `PT_LOAD` segment; the unused section-header table is excluded from the measured file.

## Behavior contract

- Input: one byte pile count (1–32), followed by one byte per pile (0–255 stones).
- Output: two bytes, pile index and number of stones to remove.
- The solver uses the XOR (nim-sum) strategy. If the position is winning, it selects the first pile that can be reduced to make the nim-sum zero. If the nim-sum is zero, it makes the first legal one-stone move.
- Terminal output is `FF 00`; malformed input is `FF FF`.

The reference API also applies moves and validates pile counts and removal ranges. The tiny candidate is a move solver, not an interactive terminal match.

## Verification and build

GitHub Actions run [#51890430514](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51890430514) passed reference choose/apply tests, **506 valid protocol positions**, and 3 malformed-input cases. The candidate had no undefined external symbols.

```sh
make -C programs nim-build
make -C programs nim-test
make -C programs size
```

The 446-byte result is a reproducible engineering candidate, not a Guinness-certified record.
