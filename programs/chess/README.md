# Chess

Status: 0x88 reference engine and first optimized executable candidate.

The goal is the smallest deterministic chess opponent that always returns a legal move, with a readable rule-correct reference implementation. Search depth and playing strength are secondary to legality and executable size.

The C11 reference supports orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order.

The first size candidate compiles the same rules engine and protocol frontend with size-oriented compiler/linker flags. This isolates compiler/linker savings before changing the move generator. It is not yet a hand-optimized chess engine.

Important limitation: the reference does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter.

Published comparison points include the 354-byte Guinness listing, LeanChess's 288-byte DOS COM edition, and Super Micro Chess's 455-byte simplified / 583-byte full-FIDE DOS assembly editions. They are not directly comparable until rules, interface, platform, file format, and measurement method are normalized.
