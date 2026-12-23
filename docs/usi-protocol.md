# MINI-SHOGI USI protocol subset

## Purpose

The executable uses the Universal Shogi Interface (USI) command style so that a Shogi GUI or test harness can provide positions and receive legal moves. This is a deliberately small subset, not a claim of full USI feature compatibility.

## Supported commands

| Command | Behavior |
|---|---|
| `usi` | Returns `id name`, `id author`, and `usiok`. |
| `isready` | Returns `readyok`. |
| `usinewgame` | Resets the internal position to the standard start. |
| `position startpos [moves ...]` | Loads the standard start and replays the supplied moves. |
| `position sfen <board> <turn> <hands> <move-number> [moves ...]` | Loads an SFEN position and replays the supplied moves. |
| `go` | Returns the first legal board move or drop as `bestmove <move>`. |
| `go infinite`, `go ponder` | Computes the same deterministic move immediately, but holds the response until `stop` or `ponderhit`. |
| `stop`, `ponderhit` | Releases a held `bestmove`. |
| `gameover` | Clears any held response. |
| `quit` | Exits the process. |

The debug-only `board` command prints the current position for terminal inspection. The `impasse-candidate` result only checks the mechanical 500-move, entering-king, and no-active-check boundary; the rule's 'neither side has a mating prospect' condition still requires external adjudication. The debug-only `result` command reports `ongoing`, repetition/perpetual-check results, checkmate, or the 500-move impasse replay result. The debug-only `declare` command reports the result if the side to move attempts an entering-king declaration. These are local diagnostic extensions, not standard USI commands. Protocol tests cover a fourfold king cycle, a legal repeated rook-check/king-escape cycle, a qualifying 31-point declaration, and the 500-move impasse threshold.

## Move notation

Board moves use USI coordinates such as `7g7f`; a promoting move adds `+`, for example `5c5b+`. Drops use an uppercase piece letter and an asterisk, such as `P*5e`. These moves are passed through the engine's legal move/drop validation before they change the position.

## Current move-selection policy

The engine scans the pseudo-legal board moves in generator order. For each board move it tries non-promotion first, then promotion. If no board move is legal, it scans drops. It returns the first action that passes the full currently implemented move validation.

This is a deterministic legal-action baseline. It performs no evaluation, minimax, alpha-beta search, or opening-book lookup. Clock arguments on `go` are ignored because the response is immediate.

## Deliberate limitations

- `position sfen` is supported; `position startpos` is supported.
- `go mate` returns `checkmate notimplemented`.
- No options are advertised; `setoption` and unknown commands are ignored.
- No time management or real pondering/search is implemented.
- The `position ... moves` replay reconstructs fourfold-repetition and perpetual-check history. The GUI remains responsible for game adjudication and should stop the game and send `gameover` when a repetition result is reached.
- The engine evaluates entering-king declaration and reports a mechanical 500-move impasse candidate through debug diagnostics. It does not establish the Article 9 condition that neither side has a mating prospect, and it does not implement player agreement, event-specific 27-point rules, clocks, resignation negotiation, or complete tournament adjudication.
- The move-selection policy still returns the first legal action and does not search for wins, declarations, or strategic play.

The program should therefore be described as a **minimal USI-core Shogi engine under development**, not as a fully USI-compliant engine or a complete tournament-rules implementation.
