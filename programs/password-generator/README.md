# Alphanumeric Password Generator

**Verified candidate: 447 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: `bea339cfcdf7f48bc0e25d6a1814cfd3015158c`

The selected profile uses GCC `-Oz -flto -fno-inline-small-functions`. The complete ELF has one `PT_LOAD` segment, no section-header table, no C library, no dynamic loader, and no undefined external symbols.

## Behavior contract

- Input: one byte containing the requested length, 1–255.
- Output: exactly that many characters from `A-Z`, `a-z`, and `0-9`.
- Length zero exits with status 2 and no output. Short input or a random/output syscall failure exits non-zero.
- Bytes after the first length byte are ignored.
- No trailing newline is added.

Random bytes come directly from the Linux x86-64 `getrandom` syscall. Rejection sampling accepts only values 0–247 and maps accepted bytes modulo 62. Since 248 is divisible by 62, every character in the 62-character alphabet has equal probability. Values 248–255 are discarded. Random buffers are filled completely, including partial `getrandom` returns.

## Compiler comparison

All five compiler profiles passed the independent protocol tests and binary checks:

| Compiler profile | Bytes |
|---|---:|
| `-Os -flto` | 479 |
| `-Oz -flto` | 479 |
| `-Oz -flto -fno-inline-small-functions` | **447** |
| `-Oz -flto -fno-jump-tables` | 479 |
| `-Oz -flto -fno-inline-small-functions -fno-jump-tables` | **447** |

## Verification and build

- Reference tests cover invalid lengths, missing callbacks/output buffers, RNG failure, determinism with a test-only source, and the maximum 255-character output.
- The independent tiny protocol tests passed **8 lengths** (1, 2, 8, 16, 32, 64, 128, 255), zero length, short input, and trailing input.
- The executable uses direct Linux syscalls and has one load segment with no undefined symbols.
- Compiler matrix passed in [GitHub Actions run #51898975200](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51898975200); integrated reference/build/size workflow passed in [run #51898975151](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51898975151).

```sh
make -C programs password-build
make -C programs password-test
make -C programs size
```

This is a password generator, not a password manager or a Guinness-certified record.
