# Chess

Status: readable 0x88 reference engine plus a verified **4,184-byte freestanding Linux x86-64 executable candidate**.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

The freestanding candidate reuses the same move-generation engine but removes all C-library calls from the core. Its FEN tokenizer and decimal parser are small bounded routines. Its entry point uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It shares the Othello candidate's custom linker script and is built without libc or a dynamic loader.

| Candidate | Bytes | Compiler flags | SHA-256 |
|---|---:|---|---|
| **Freestanding FEN → UCI** | **4,184** | GCC 15.2.0, `-Oz -flto`, freestanding static ELF | `6c7bbd9990a843e02e47fee6f7eaf36087c080a79a3699a3cbf658c9fc96946b` |
| Previous `-Os` build | 4,248 | GCC 15.2.0, `-Os -flto` | `b0296e2c41ba3553f4bca73a15a011f931cec7b6766b0af28cebfcc2a50e3f69` |
| Dynamic C-runtime FEN → UCI | 14,320 | glibc + dynamic loader | — |

Switching from `-Os` to `-Oz` reduces the complete ELF by 64 bytes (about 1.51%) without changing the executable's behavior contract. Disabling switch-conversion or small-function inlining did not improve on the 4,184-byte image.

The reference and freestanding executable were compared over seven FEN positions, covering normal play, castling, promotion, checkmate, stalemate, and check legality. The reference engine also passed perft and special-rule tests. GitHub Actions probe: [run #51877467422](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51877467422).

Important limitation: the engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter. The 4,184-byte figure is not an official record.
