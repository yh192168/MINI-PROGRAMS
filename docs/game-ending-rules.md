# Game-ending rules: entering king and 500-move impasse

## Rule source and scope

This implementation follows the Japan Shogi Association's published Match Rules, Article 9, as displayed on 2026-12-23. The page links to a revision dated 2025-10-01. Organizers may adopt more detailed event rules, so this document describes the published JSA baseline rather than every tournament's regulations.

Reference: [Japan Shogi Association — Match Rules](https://www.shogi.or.jp/match/taikyoku_rules/), Article 9 (入玉).

## Entering-king declaration

A player may attempt a declaration only while it is that player's turn and before 500 moves have been completed. The declaration succeeds as a win or a replay according to all of these conditions:

1. The declaring player's king is in the opponent's promotion zone (the opponent's camp).
2. At least 10 other pieces belonging to the declaring player are in that camp.
3. The declaring player's king is not in check.
4. Count only the declaring player's pieces in the opponent's camp, excluding the king, plus that player's hand. Rook, bishop, horse, and dragon are worth 5 points each. Every other non-king piece, including promoted minor pieces, is worth 1 point.
5. At 31 points or more, the declaration wins. At 24–30 points, the result is a replay. Below 24 points, or if any of conditions 1–4 is not met, the declaration loses.

For this engine, the SFEN move number starts at 1 and increments after each move. Therefore, a position with move number 500 has completed 499 plies and remains within the “fewer than 500 moves” declaration window. A move number greater than 500 is outside that window.

## Impasse after 500 moves

If the players have not agreed on an earlier impasse and 500 moves have been completed, the JSA baseline calls for a replay without applying the point count. If the position at that point has a king in check, the impasse is delayed until the checking sequence has ended.

The engine represents this condition with `position_impasse_due`:
- returns 0 before the 500-move threshold;
- after the threshold, returns 0 while the side to move is in check;
- returns 1 after the threshold when the side to move is not in check;
- returns -1 for invalid input or king state.

The debug-only `result` command reports `game result impasse-replay` when this condition is due.

## Implementation

- `Position.move_number` stores the SFEN move number.
- `position_start` initializes it to 1.
- SFEN parsing validates and preserves a positive 32-bit move number.
- Every successfully applied board move and drop increments the number.
- A move is rejected without changing the position if incrementing would overflow.
- `position_entering_king_declaration` returns `DECLARATION_WINS`, `DECLARATION_REPLAY`, or `DECLARATION_LOSES` for an attempted declaration; malformed/inconsistent input returns `DECLARATION_INVALID`.
- The debug-only `declare` command prints the evaluated outcome. It is a diagnostic extension, not a declaration action in the standard USI command set.

The repetition identity deliberately does not include the move number: identical Shogi positions are defined by board, both hands, and side to move. The move number is retained for the 500-move rules, not for repetition comparison.

## Tests

`tests/rules_test.c` covers:
- SFEN move-number preservation, zero rejection, and 32-bit overflow rejection;
- move-number increments for board moves and drops;
- atomic rejection at move-number overflow;
- 31-point win, 24–30-point replay, and below-24-point loss;
- failure when the king is outside the opponent's camp, there are fewer than 10 camp pieces, the king is in check, or the move-number window has ended;
- the 500-move threshold and delayed impasse while the side to move remains in check.

The USI protocol integration test also checks a successful declaration evaluation and the 500-move impasse result.

## Remaining scope limits

The engine does not implement player agreement or adjudication for an earlier impasse. The JSA rule permits event-specific 27-point variants in certain agreement-based impasse situations; those tournament-specific options are not implemented. Time controls, clocks, and an official GUI declaration workflow are outside the current protocol subset. The implementation must not be described as a complete tournament arbiter.
