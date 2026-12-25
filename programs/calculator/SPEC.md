# Calculator — minimum behavior contract

Maintainer: YH192-Studio.

## Record direction
A candidate for a separately proposed Guinness World Records title: smallest executable integer calculator. The wording and scope are provisional and require Guinness review. No title is approved and no record is claimed.

## Contract v0.1
- Input: one ASCII expression in a single line or read buffer, formatted as signed-decimal integer, one operator, signed-decimal integer. Optional spaces and tabs are accepted.
- Operators: `+`, `-`, `*`, `/`.
- Each operand is in the signed 32-bit range.
- Addition, subtraction, and multiplication produce a signed 64-bit result. Division truncates toward zero.
- Division by zero, malformed input, unsupported operators, and out-of-range operands produce `ERR\n` and a non-zero exit status.
- Successful output is the base-10 result followed by a newline.
- The tiny candidate targets Linux x86-64 and uses direct kernel `read`, `write`, and `exit` syscalls. It has no C library or dynamic-loader dependency.
- Input is one bounded read of at most 63 bytes. The input/output ABI and kernel dependency are part of the declared contract.

## Measurement policy
Measure the complete stripped ELF file. Record compiler version, flags, linker script, ELF program headers, SHA-256, and whether the binary has undefined symbols. The test harness and compiler are development dependencies and are not runtime dependencies; disclose them separately.

## Next reductions
1. Measure the first freestanding ELF.
2. Reduce parser and decimal-output code while preserving all tests.
3. Compare a raw bootable image and DOS COM profile under separately defined input/output contracts.
4. Minimize the build command and dependencies without weakening the test oracle.


## First measured candidate (2026-12-26)

- Size: **880 bytes**
- Format: static Linux x86-64 ELF
- Runtime: Linux x86-64 `read`, `write`, and `exit` syscalls; no C library or dynamic loader
- SHA-256: `e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400`
- Verification: 13 protocol cases passed in GitHub Actions run [#51848767969](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51848767969); no undefined symbols

This is the first verified implementation baseline, not a record claim. Subsequent reductions must preserve the same contract and test suite.
