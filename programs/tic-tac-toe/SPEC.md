# Tic-Tac-Toe tiny protocol v1

Input: exactly five bytes.
1. X bitboard, unsigned 16-bit little-endian; only bits 0–8 are valid.
2. O bitboard, unsigned 16-bit little-endian; only bits 0–8 are valid.
3. Side to move: 0 for X, 1 for O.

Output: exactly one byte.
- 0–8: lowest-index empty square if the position is ongoing.
- 9: a win or draw has already ended the game.
- 10: invalid input (bad side, out-of-range bits, overlapping marks, or both sides winning).

The program is a deterministic first-empty move selector. It does not play a match, render a board, or perform strategic search.
