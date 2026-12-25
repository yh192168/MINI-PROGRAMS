# Calculator — 880-byte Linux x86-64 package

**Executable:** `bin/calculator-linux-x86_64`  
**Measured size:** 880 bytes  
**SHA-256:** `e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400`  
**Target:** Linux x86-64 static ELF, built with GCC-compatible `cc` and the repository's freestanding flags.

## Contract

Reads one bounded ASCII expression with two signed-decimal 32-bit operands and one operator: `+`, `-`, `*`, or `/`. Successful output is a signed decimal result and newline. Division truncates toward zero. Invalid syntax, unsupported operations, out-of-range operands, and division by zero produce `ERR\n` and a non-zero exit status. Input is one bounded read of at most 63 bytes.

The executable uses Linux x86-64 `read`, `write`, and `exit` syscalls. It has no C library or dynamic-loader dependency.

## Files

- `bin/`: measured ELF executable.
- `src/linux_x86_64.c`: freestanding source.
- `tests/test.py`: 13 protocol cases.
- `docs/README.md` and `docs/SPEC.md`: upstream project overview and full contract.
- `manifest.json`: executable hash and scope.

## Rebuild and test

Requires a GCC-compatible compiler with LTO and freestanding support.

```sh
./build.sh
```
