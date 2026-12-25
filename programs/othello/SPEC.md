# Othello behavior contract v1

- 8×8 board; A1 is the bottom-left square.
- 64-bit bitboards, bit index = row-from-top × 8 + file.
- Black is X, White is O, empty is ..
- Initial position: black E4 and D5; white D4 and E5. Black moves first.
- A move must be on an empty square and bracket at least one opposing line.
- Check all eight compass directions and flip every opponent disc bracketed by the placed disc and a friendly disc.
- A player with no legal move passes; the turn changes.
- The game ends when neither player has a legal move, whether or not the board is full.
- Final result is determined by disc count.
- Computer policy: return the lowest-index legal move. This is weak but deterministic.
- Protocol: line 1 is 64 row-major characters X, O, or .; line 2 is X or O. Output a coordinate, PASS, or END.
- Clock, pairing, opening book, and tournament administration are excluded.
