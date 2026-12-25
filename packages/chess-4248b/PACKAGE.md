# Chess — 4,248-byte Linux x86-64 package

**Executable:** `bin/chess-linux-x86_64`  
**Measured size:** 4,248 bytes  
**SHA-256:** `b0296e2c41ba3553f4bca73a15a011f931cec7b6766b0af28cebfcc2a50e3f69`  
**Target:** Linux x86-64 static freestanding ELF.

## Contract

Reads a FEN position and returns one deterministic legal move in UCI coordinate format. The underlying engine implements orthodox movement, captures, check detection and legal-move filtering, castling, en passant, all four promotion choices, checkmate, and stalemate.

The executable uses Linux x86-64 `read`, `write`, and `exit` syscalls. It does not require libc or a dynamic loader.

It is not a complete FIDE tournament arbiter: repetition history, threefold/fivefold repetition, 50-/75-move draw adjudication, and insufficient-material adjudication remain out of scope. The selected move is the first legal move in deterministic generation order, not a strategic search result.

## Files

- `bin/`: measured ELF executable.
- `src/reference/`: readable rules engine and header.
- `src/tiny/`: freestanding entry point.
- `tests/`: perft/special-rule tests and FEN-to-UCI differential protocol tests.
- `docs/`: project overview and rules scope.
- `manifest.json`: executable hash and runtime contract.

## Rebuild and test

Requires a GCC-compatible compiler with LTO support.

```sh
./build.sh
```
