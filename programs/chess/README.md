# Chess

Status: readable 0x88 reference engine plus first freestanding Linux x86-64 candidate.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

The freestanding candidate reuses the same move-generation engine but removes all C-library calls from the core. Its entry point uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It shares the Othello project's custom linker script to avoid duplicating linker infrastructure. The build is statically linked and does not use a C library or dynamic loader.

Protocol: one FEN line on stdin; one UCI move or `0000` on stdout. The reference and freestanding executables are compared over FEN positions including normal play, castling, promotion, checkmate, stalemate, and check legality.

Important limitation: the engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter.

Published comparison points include the 354-byte Guinness listing, LeanChess's 288-byte DOS COM edition, and Super Micro Chess's 455-byte simplified / 583-byte full-FIDE DOS assembly editions. They are not directly comparable until rules, interface, platform, file format, and measurement method are normalized.
