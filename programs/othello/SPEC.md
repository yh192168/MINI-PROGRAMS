# Othello behavior contract v1

## Board and encoding

- 8×8 board; A1 is the bottom-left square.
- 64-bit bitboards, bit index = row-from-top × 8 + file.
- Black is X, White is O, empty is ..
- Initial position: black discs on E4 and D5; white discs on D4 and E5.
- Black moves first.

## Rules implemented

- A move must be on an empty square and bracket at least one opposing line.
- Check all eight compass directions.
- Flip every opponent disc bracketed by the placed disc and a friendly disc.
- A player with no legal move passes; the turn changes.
- The game ends when neither player has a legal move, whether or not the board is full.
- Final result is determined by disc count.

## Computer move policy

The baseline returns the lowest-index legal move. This is intentionally weak but deterministic. Search strength is not part of the size contract.

## Protocol

Input line 1: exactly 64 characters in row-major top-to-bottom order, using X, O, and ..
Input line 2: X or O for the side to move.
Output: a coordinate such as d3, PASS, or END. Coordinates use files a-h and ranks 8-1 for the row-major input.

This is a testing interface, not a graphical user interface. Clock, pairing, opening book, and tournament administration are excluded.
