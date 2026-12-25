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
| `go` | Runs a depth-2 material-evaluation alpha-beta search and returns `bestmove <move>`. |
| `go depth N` | Searches to the requested depth (1–8); larger values are clamped to 8. |
| `go infinite`, `go ponder` | Computes the depth-2 result immediately, but holds the response until `stop` or `ponderhit`. |
| `stop`, `ponderhit` | Releases a held `bestmove`. |
| `gameover` | Clears any held response. |
| `quit` | Exits the process. |

The debug-only `board` command prints the current position for terminal inspection. The `impasse-candidate` result only checks the mechanical 500-move, entering-king, and no-active-check boundary; the rule's 'neither side has a mating prospect' condition still requires external adjudication. The debug-only `result` command reports `ongoing`, repetition/perpetual-check results, checkmate, or the 500-move impasse replay result. The debug-only `declare` command reports the result if the side to move attempts an entering-king declaration. These are local diagnostic extensions, not standard USI commands. Protocol tests cover a fourfold king cycle, a legal repeated rook-check/king-escape cycle, a qualifying 31-point declaration, and the 500-move impasse threshold.

## Move notation

Board moves use USI coordinates such as `7g7f`; a promoting move adds `+`, for example `5c5b+`. Drops use an uppercase piece letter and an asterisk, such as `P*5e`. These moves are passed through the engine's legal move/drop validation before they change the position.

## Current move-selection policy

The normal C11 executable uses a deterministic negamax alpha-beta search with material and a small pawn-advancement term. It explores legal board moves, both promotion choices, and legal drops. The default depth is 2; `go depth N` accepts depths 1–8. A requested depth above 8 is clamped to 8. Search reports a legal action found by the rule engine; it does not use an opening book, transposition table, repetition-aware search stack, time allocation, or mate-distance search.

Compact experimental profiles that are built without `MINI_SHOGI_USE_SEARCH` retain the first-legal-action selector. The general C11 binary is not constrained by that compact profile.

Clock arguments on `go` are currently ignored. `go infinite` and `go ponder` hold a completed depth-2 result rather than running an asynchronous search, so they are protocol compatibility shims rather than true infinite search or pondering.

## Deliberate limitations

- `position sfen` is supported; `position startpos` is supported.
- `go mate` returns `checkmate notimplemented`.
- No options are advertised; `setoption` and unknown commands are ignored.
- No time management, asynchronous stop handling, transposition table, or real pondering is implemented. The current bounded alpha-beta search is depth-driven.
- The `position ... moves` replay reconstructs fourfold-repetition and perpetual-check history. The GUI remains responsible for game adjudication and should stop the game and send `gameover` when a repetition result is reached.
- The engine evaluates entering-king declaration and reports a mechanical 500-move impasse candidate through debug diagnostics. It does not establish the Article 9 condition that neither side has a mating prospect, and it does not implement player agreement, event-specific 27-point rules, clocks, resignation negotiation, or complete tournament adjudication.
- The evaluator is material-centric and does not yet search entering-king declaration wins, agreement-based impasse, or tournament-specific adjudication.

The program should therefore be described as a **minimal USI-core Shogi engine under development**, not as a fully USI-compliant engine or a complete tournament-rules implementation.
