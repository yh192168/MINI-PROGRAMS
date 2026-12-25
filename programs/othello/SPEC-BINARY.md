# Othello compact binary protocol v1

- Board: 8×8, bit 0 is A8, bit 63 is H1.
- Input: exactly 16 bytes; bytes 0–7 are the little-endian current-player bitboard; bytes 8–15 are the little-endian opponent bitboard.
- Input bitboards must not overlap.
- Legal move: an empty square that brackets one or more opponent discs in any of eight directions.
- Output: exactly one byte. 0–63 is the lowest-index legal square; 64 is PASS when the current side has no move but the opponent does; 65 is END when neither side has a move.
- Policy: lowest-index legal square, deterministic and intentionally not strategic.
- Runtime: Linux x86-64 kernel read/write/exit syscalls; static ELF; no C library, interpreter, or dynamic loader.
- The test oracle creates legal game positions from the standard initial position and checks the selected move, forced passes, and terminal state.
- This is a position-to-move selector, not a complete interactive game: it does not apply moves or manage a match.

The ASCII protocol in the earlier SPEC revision is retained as a separate compatibility profile.
