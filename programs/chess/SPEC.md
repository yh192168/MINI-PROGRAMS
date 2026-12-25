# Chess behavior contract v1

The reference engine plays orthodox chess from a supplied FEN position and returns one deterministic legal move in UCI coordinate format.

Implemented in the initial reference:
- orthodox piece moves, captures, check, and self-check filtering;
- castling rights and attacked-square restrictions;
- en passant target state and capture;
- promotion to queen, rook, bishop, or knight;
- checkmate and stalemate;
- halfmove and fullmove counters in FEN.

Not yet implemented:
- repetition history and threefold/fivefold repetition;
- 50-move claim and 75-move automatic draw adjudication;
- insufficient-material draw recognition;
- clock, tournament protocol, opening book, and search evaluation.

The reference is a legal-move player, not a complete FIDE tournament arbiter. The deterministic opponent picks the first legal move and is intentionally weak.
