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


## 2026-12-27 — First verified playable terminal executable

GitHub Actions run [52036540169](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52036540169) passed.

Measured with Ubuntu 26.04 x86-64, GCC 15.2.0, NASM not used:
- unstripped Linux ELF: 6,896 bytes;
- \`strip --strip-all\`: **5,232 bytes**;
- SHA-256: \`82444d1cd678222ec3410d2d30562689232d2bde95975326bc23dba9059dfbb7\`.

Verification ran the same interaction test against both the unstripped and stripped executables:
- accepted human move \`7g7f\`;
- produced a computer reply;
- rendered the board and both hands;
- rejected illegal move \`7g7e\`;
- quit cleanly;
- confirmed there are no undefined external symbols.

The candidate is a real text-only human-vs-computer Shogi game, but it is not a full tournament arbiter: it has no search, does not track repetition, and does not adjudicate all tournament endings. The byte count does not include the Linux kernel.

The first attempt to remove ELF section metadata using the shared Othello ELF trimmer failed because this ELF has more than one program header. That trimming step was removed from the terminal profile rather than claiming an invalid smaller number. The reproducible primary measurement is therefore the exact stripped ELF file length, 5,232 bytes.

## 2026-12-27 — Target revised to 300 bytes

The user revised the stretch target from 100 bytes to **300 bytes**, with the requirement that the measured artifact be one runnable executable that lets a human play against the computer. The active definition is in \`docs/300-byte-target.md\`; the earlier 100-byte move-generator target is preserved as historical research.

A compiler/rule-path matrix script was added at \`terminal/size-matrix.sh\` to compare GCC optimization variants and alternate legal-move paths. These experiments must all run the terminal interaction tests after stripping. The 145-byte and 209-byte DOS COM move generators remain component-only baselines and are not counted as playable games.

No 300-byte human-playable candidate has been built or measured yet. Standard Shogi features must not be silently removed to meet the byte target.
