# Terminal Shogi development log

## 2026-12-27 — Freestanding text-only human game

### Objective

Add a human-versus-computer Shogi game with no graphical interface or terminal UI
library. The executable itself should be the measured artifact.

### Implementation

- Added `terminal/tiny_terminal.c` and `terminal/start.S`.
- The human plays Black; the program plays White.
- The board and both hands are displayed as plain ASCII.
- The human enters USI move strings such as `7g7f`, `7g7f+`, or `P*7f`.
- Human moves are passed through the existing legal move and drop validators.
- The computer selects the first legal board move or drop. It has no search or
  strategic evaluation.
- The executable uses direct Linux x86-64 system calls and freestanding C; no
  libc, dynamic loader, GUI framework, or runtime library is intended.
- The profile starts from the standard initial position. Repetition and
  tournament draw adjudication are not part of this compact game profile.

### Build experiment and correction

The first GitHub Actions compile caught an invalid C operation: the parser
attempted to take addresses of packed `Move` bit-fields. The parser was changed
to parse into ordinary `uint8_t` temporaries and then assign the packed fields.

- Initial failing run: [52036157093](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52036157093)
- Corrective source commit: `fc65cf4f7e937d25ee29fe4ee2d53bfe9dc23cea`
- The corrected build/test/size workflow is pending at this log revision.

### Verification status

Not yet marked complete. The candidate must pass compilation, a human legal move,
an engine reply, an illegal-move rejection, a quit path, a post-strip rerun, and
a check for unresolved external symbols. The exact stripped byte count and
SHA-256 are to be added only after the successful CI run.
