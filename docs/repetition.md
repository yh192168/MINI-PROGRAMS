# Repetition and perpetual-check detection

## Rule basis

The Japanese Shogi Association defines an identical position as the same board arrangement, both players' hands, and side to move. Four occurrences establish repetition. If one side gave check on every one of its moves in the sequence between those occurrences, that side loses instead of the game being treated as an ordinary repetition draw.

Reference: [Japan Shogi Association — Match Rules, Article 8](https://www.shogi.or.jp/match/taikyoku_rules/).

## History representation

Each history entry stores:
- a complete `Position`;
- whether the move leading to that position gave check.

The first entry is the initial position; its `gave_check` value is ignored. Callers append a position after every successfully applied move and set `gave_check` according to whether the new side to move is in check.

Position identity compares all 81 board squares, both seven-piece hand arrays, and `side_to_move`. It does not compare move number or any transient notation.

## Result values

- `HISTORY_NONE`: fewer than four occurrences of the current position.
- `HISTORY_DRAW`: the current position has occurred four times and neither player checked on every move in the interval.
- `HISTORY_BLACK_LOSES`: Black checked on every Black move in the interval.
- `HISTORY_WHITE_LOSES`: White checked on every White move in the interval.
- `HISTORY_BOTH_PERPETUAL_CHECK`: both players' moves were all checks. This is exposed as an explicit unresolved result rather than silently inventing an adjudication.
- `-1`: invalid history storage.

The history uses dynamically growing storage. Allocation failure is reported by `game_history_push`; the caller must not silently continue a game after a failed append.

## Current boundary

This module is a tested detection primitive. It is not yet wired into USI position replay or game termination. In particular, the USI layer must decide how to report a repetition draw and a perpetual-check loss, and must stop accepting moves after an adjudicated result. The both-sides-perpetual-check case needs a rule interpretation before it can be mapped to a winner.
