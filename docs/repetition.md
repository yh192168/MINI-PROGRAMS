# Repetition and perpetual-check detection

## Rule basis

The Japanese Shogi Association defines an identical position as the same board arrangement, both players' hands, and side to move. Four occurrences establish repetition. If one side gave check on every one of its moves in the sequence between those occurrences, that side loses instead of the game being treated as an ordinary repetition draw.

Reference: [Japan Shogi Association — Match Rules, Article 8](https://www.shogi.or.jp/match/taikyoku_rules/).

## History representation

Each history entry stores:
- a complete `Position`;
- whether the move leading to that position gave check.

The first entry is the initial position; its `gave_check` value is ignored. After each successfully applied move, the caller checks whether the new side to move is in check. That records whether the move just played gave check.

Position identity compares all 81 board squares, both seven-piece hand arrays, and `side_to_move`. It does not compare the SFEN move number or transient notation.

## Result values

- `HISTORY_NONE`: fewer than four occurrences of the current position.
- `HISTORY_DRAW`: the current position has occurred four times and neither player checked on every one of its moves in the interval.
- `HISTORY_BLACK_LOSES`: Black checked on every Black move in the interval.
- `HISTORY_WHITE_LOSES`: White checked on every White move in the interval.
- `HISTORY_BOTH_PERPETUAL_CHECK`: both players' moves were all checks. This is exposed as a distinct result for explicit handling; the current executable reports it as unresolved rather than inventing an adjudication.
- `-1`: invalid history storage or invalid history input.

The detector examines the four most recent occurrences of the current position. Dynamic storage grows as needed. Allocation failure is reported by `game_history_push`; callers must not silently continue after a failed append.

## USI integration

The `position startpos ... moves` and `position sfen ... moves` handlers now:
1. create a temporary history beginning with the loaded position;
2. apply each move through the existing legal move/drop validation;
3. determine whether the move gave check by testing the new side to move;
4. append the resulting position and check flag;
5. query the repetition result after each move;
6. commit the position and history only if the entire command is valid.

A move token after a repetition result in the same `position` command is rejected. The local diagnostic `result` command reports repetition and perpetual-check classifications. It is not a standard USI command. The GUI remains responsible for tournament/game adjudication and should stop the game and send `gameover` when appropriate.

## Limits

The repetition module is limited to fourfold position identity and perpetual-check classification. Entering-king declaration and 500-move impasse behavior are documented separately in [game-ending-rules.md](game-ending-rules.md). The both-sides-perpetual-check result is deliberately surfaced as unresolved. These components do not establish playing strength or full tournament-rule compatibility. The hosted CI protocol tests verify both an ordinary fourfold-repetition draw and a legal fourfold rook-check/king-escape cycle through USI replay, which is classified as a Black perpetual-check loss. The standalone history tests also cover White's perpetual-check loss and the unresolved both-sides-perpetual-check result.
