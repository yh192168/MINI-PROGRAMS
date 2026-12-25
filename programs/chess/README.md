# Chess

Status: 0x88 reference engine started. No smallest-program result is claimed.

The goal is the smallest deterministic chess opponent that always returns a legal move, with a readable rule-correct reference implementation. Search depth and playing strength are secondary to legality and executable size.

The first C11 implementation is intended to support orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order.

Important limitation: the initial reference does not implement repetition history, claimable threefold repetition, 50-move claims, fivefold repetition, the 75-move automatic draw, or insufficient-material adjudication. It must not be described as a complete FIDE tournament arbiter.

Published comparison points include the 354-byte Guinness listing, LeanChess's 288-byte DOS COM edition, and Super Micro Chess's 455-byte simplified / 583-byte full-FIDE DOS assembly editions. They are not directly comparable until rules, interface, platform, file format, and measurement method are normalized.
