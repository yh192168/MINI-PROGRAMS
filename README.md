# MINI-PROGRAMS — the smallest programs series

A reproducible engineering project for creating and measuring extremely small programs: board games, computer games, algorithms, and tiny utilities.

The project began as MINI-SHOGI. Its Shogi implementation and long-running development history are preserved; the repository is being expanded into a collection of independently testable minimum-size projects.

## Featured projects

| Project | Goal | Status |
|---|---|---|
| [Othello](programs/othello/README.md) | Smallest complete Othello rules engine and playable opponent | Independent tiny candidate under differential test |
| [Chess](programs/chess/README.md) | Smallest legal-move chess opponent | First size-oriented build candidate |
| [Pong](programs/computer-game/pong/README.md) | Smallest complete single-player computer game | Full terminal game and first size candidate |
| [Shogi](programs/shogi/README.md) | Continue the original Shogi minimization project | Existing project preserved |
| [More ideas](programs/ideas.md) | Expand the series beyond board games | Open |

## Repository map

- programs/ — project catalogue and independent projects
- docs/ — measurement rules, shared engineering policy, and roadmap
- src/, tests/, bench/, site/ — original Shogi implementation and supporting files, retained for compatibility
- .github/workflows/mini-programs.yml — CI for Othello, Chess, and Pong

## What counts as “smallest”

A byte count is meaningful only when behavior and execution assumptions are stated. Every result must publish exact functionality and omitted rules, input/output, runtime assumptions, executable format, CPU, OS, toolchain, flags, final byte count, SHA-256, and tests.

The primary target is the smallest runnable executable that meets a declared contract. Source characters, compressed archives, runtime libraries, assets, and RAM use are reported separately. A restricted demo is never described as a complete game.

See programs/README.md and docs/measurement-policy.md. No Guinness title is claimed or assumed to have been approved.
