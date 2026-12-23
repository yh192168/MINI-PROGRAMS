# Executable size measurement

## Purpose

The goal is to minimize the final executable without changing the standard-Shogi behavior being tested. Correctness and the supported rule scope take priority over byte reduction. The primary measurement is the exact length of the executable file on its target platform; Linux ELF and macOS Mach-O results are reported separately.

This is an engineering benchmark, not a Guinness World Records measurement or approved record attempt.

## Reproduce the measurement

From the repository root:

```sh
make test
make size
```

The size script is `bench/measure-size.sh`. Set `OUT_DIR` to keep binaries and the report:

```sh
OUT_DIR=/tmp/mini-shogi-size make size
```

The script reports:
- OS and CPU architecture;
- compiler name and version;
- each tested optimization profile;
- unstripped and stripped executable byte counts;
- executable format and SHA-256;
- dynamic system-library dependencies;
- the smallest tested stripped candidate.

Each candidate is built from the same five C source files with `-std=c11 -DNDEBUG -DMINI_SHOGI_TINY`. The `MINI_SHOGI_TINY` define removes only the terminal diagnostics `board`, `result`, and `declare`; the USI-facing engine path and game-rule code remain. Compiler profiles are tested with the release protocol smoke test before their sizes are reported.

Linux uses ELF section garbage collection (`-Wl,--gc-sections`) and `strip --strip-all`. macOS uses the Mach-O dead-strip linker option (`-Wl,-dead_strip`) and `strip -S -x`. Compiler optimization levels differ by toolchain: GNU builds test `-Os`; Clang builds test both `-Os` and `-Oz`, with LTO variants where supported. The report lists dependencies separately; their bytes are not added to the executable file length.

GitHub Actions runs the full test suite before the size measurement on both `ubuntu-latest` and `macos-latest`, then uploads the report and candidate binaries as workflow artifacts.

## First measured baseline

GitHub Actions run #176 completed successfully on 2026-12-23. The full test suite, history tests, rule tests, USI protocol tests, size-profile smoke tests, and Linux sanitizer job passed.

| Target | Compiler | Smallest tested profile | Stripped executable |
|---|---|---|---:|
| Linux x86-64 | GCC 15.2.0 | `-Os` + function/data sections + linker GC | 22,648 bytes |
| macOS arm64 | Apple Clang 21.0.0 | `-Oz -flto` + function/data sections + dead strip | 34,408 bytes |

Other tested sizes in that run:

| Target | Profile | Unstripped | Stripped |
|---|---|---:|---:|
| Linux x86-64 | `-O2` | 30,520 | 26,752 |
| Linux x86-64 | `-Os` | 26,368 | 22,648 |
| Linux x86-64 | `-Os -flto` | 25,872 | 22,648 |
| macOS arm64 | `-O2` | 36,096 | 35,640 |
| macOS arm64 | `-Os` | 36,128 | 35,368 |
| macOS arm64 | `-Oz` | 36,800 | 35,384 |
| macOS arm64 | `-Oz -flto` | 35,952 | 34,408 |

These are separate OS/compiler/ABI results and must not be treated as directly comparable cross-platform measurements. They are also not a universal minimum: they describe only the tested compilers, options, source revision, and runner environments. New profiles are being evaluated; later reports supersede this baseline.

## Follow-up measurement with additional compiler profiles

GitHub Actions run #177 completed successfully on 2026-12-23. The benchmark script also recorded executable format, SHA-256, and dynamic dependencies, and tested additional hidden-visibility/constant-merging profiles.

| Target | Compiler | Smallest tested profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64, Ubuntu 26.04.1 LTS | GCC 15.2.0 | `-Os -flto` + function/data sections + hidden visibility + constant merging + `--build-id=none` | 22,568 bytes | `2efa77d55230bbf705fb720cd0e333635f424a87f37b18940dc5391b38d21ed3` |
| macOS arm64 | Apple Clang 21.0.0 | `-Os` + function/data sections + `-fno-ident` + hidden visibility + constant merging + dead strip | 34,384 bytes | `8f7f2646cc92e823615d228994a4bdf55a373c289a59a8c889d5da79b58fb641` |

The additional macOS profile reduced the earlier macOS result by 24 bytes (34,408 to 34,384). A later Linux profile disabled the ELF Build ID and combined LTO with the existing section-garbage-collection settings, reducing the stripped binary by a further 80 bytes, from 22,648 to 22,568. The first-run tables above are retained as historical results, while this latest table is the current full-SFEN-scope baseline.

The candidates are dynamically linked to the platform's standard runtime: Linux reports `libc.so.6`; macOS reports `/usr/lib/libSystem.B.dylib`. The byte counts do not include those OS-provided libraries. This dependency must remain explicit in any eventual record submission and measurement definition.

## Important limitations

- The smallest candidate is still a legal-move baseline, not a strong Shogi engine.
- The USI command set is intentionally limited.
- The full tournament adjudication scope is not complete.
- Dynamic runtime libraries are dependencies and are listed by the report; the executable byte count alone does not describe the complete installed footprint.
- A Guinness title must be accepted and its evidence/measurement guidelines issued before a result can be represented as an official record attempt. The proposed Shogi title remains unapproved.
