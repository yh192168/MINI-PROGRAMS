# Chess

Status: readable 0x88 reference engine plus a verified **4,248-byte freestanding Linux x86-64 executable candidate**.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

The freestanding candidate reuses the same move-generation engine but removes all C-library calls from the core. Its FEN tokenizer and decimal parser are small bounded routines. Its entry point uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It shares the Othello candidate's custom linker script and is built without libc or a dynamic loader.

| Candidate | Bytes | Runtime |
|---|---:|---|
| Freestanding FEN → UCI | **4,248** | Static Linux x86-64 ELF; kernel syscalls |
| Dynamic C-runtime FEN → UCI | 14,320 | glibc + dynamic loader |

The reference and freestanding executable were compared over seven FEN positions, covering normal play, castling, promotion, checkmate, stalemate, and check legality. Chess perft and special-rule tests are also run in CI.

Important limitation: the engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter.

Published comparison points include the 354-byte Guinness listing, LeanChess's 288-byte DOS COM edition, and Super Micro Chess's 455-byte simplified / 583-byte full-FIDE DOS assembly editions. They are not directly comparable until rules, interface, platform, file format, and measurement method are normalized. The 4,248-byte figure is not an official record.
