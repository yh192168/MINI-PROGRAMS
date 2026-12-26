# Calculator — MINI-PROGRAMS

YH192-Studio project. The current verified freestanding Linux x86-64 candidate measures **848 bytes** with GCC 15.2.0, GNU ld 2.46, and `-Oz -flto`. It accepts one bounded integer expression and supports four arithmetic operations. All 13 protocol tests pass.

## Verified size history

| Build | Complete ELF size | SHA-256 | Result |
|---|---:|---|---|
| `-Os -flto` baseline | 880 bytes | `e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400` | 13/13 tests passed |
| **`-Oz -flto`** | **848 bytes** | `9e696295e7670762eb2b87344aba46fe2d214adf8deedf4472bd39a22bff2b49` | **13/13 tests passed; no undefined symbols** |

The reduction is 32 bytes (3.64%) without changing the input/output contract. Adding `-fno-jump-tables`, `-ffunction-sections`, and `-fdata-sections` did not reduce the `-Oz` image further; the resulting binary was byte-identical.

The executable is a stripped, static Linux x86-64 ELF using direct `read`, `write`, and `exit` syscalls, with no C library or dynamic loader. The measurement is the complete ELF file, not source length. CI probe: [run #51877408007](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51877408007).

See [SPEC.md](SPEC.md) for the exact behavior contract and platform assumptions. This is a measured minimum within the current project experiments, not a Guinness-certified record.
