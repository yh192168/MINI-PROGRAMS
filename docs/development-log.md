# Development Log

This file is the chronological project record for MINI-SHOGI.

The log records implementation work, repository changes, design decisions, commands, observed results, failures, corrections, and outstanding verification. Entries describe what has actually happened; planned work is labelled as planned and is not presented as completed.

## 2026-12-23 — Repository initialization and first C11 baseline

### Project objective

The project was started to investigate whether a very small executable that can play standard Japanese Shogi could become the subject of a Guinness World Records title proposal.

Important distinction: this is a project objective, not an approved Guinness category or an established record. Guinness World Records must review and accept a proposed title and its evidence requirements before any attempt can be described as an official record attempt.

### Initial repository state

- Repository: `yh192168/MINI-SHOGI`
- Default branch: `main`
- Visibility: public
- Description: `A minimal full-rule Shogi engine in C11`
- The repository initially had no README implementation plan available to the project.

### Files created before implementation

#### `README.md`

Created the project overview and initial policy. It records:

- correctness before executable-size optimization;
- reproducible size measurement;
- independent verification;
- documentation of runtime dependencies;
- the proposed standard-Shogi scope;
- the distinction between source size, executable size, and archive size;
- the planned development milestones;
- the fact that no Guinness title acceptance or record is being claimed.

Initial commit: `78e5bb267d8a97196d3a0009327741ca65131dc6`

#### `docs/record-definition.md`

Created a provisional definition for a candidate record titled “Smallest executable computer program that can play standard Japanese Shogi”.

The document proposes a standalone executable that can accept a position, produce a legal move, and implement standard Shogi movement and relevant legality rules. It also identifies unresolved rule and evidence questions, including repetition, perpetual check, impasse, declaration wins, protocol, target platform, and whether a deterministic legal-move player would qualify.

This is a working proposal only. It is not a Guinness-approved definition.

Initial commit: `7f854e8b31e85d3464f18cef421c54a55ae42b86`

### First implementation files

The first implementation milestone is a readable C11 baseline. It is not yet a playable engine and does not yet generate moves.

#### `src/shogi.h`

Added the initial data model:

- 81 board squares;
- seven hand-piece categories;
- piece-kind identifiers for the standard pieces and promoted forms;
- a side bit to distinguish Black and White;
- a `Position` structure containing the board, both hands, and side to move;
- the `position_start` function declaration.

Current board representation uses one `uint8_t` per square. This is intentionally simple for the reference implementation; packing and other size reductions are deferred until correctness can be tested.

#### `src/position.c`

Implemented `position_start`, which clears the position, initializes empty hands, sets up the standard initial arrangement, and sets Black to move.

The first version placed the rook/bishop and pawn ranks incorrectly. This was corrected after the user tested the displayed board. The current code puts the back ranks on ranks a and i, the rook/bishop rank on b and h, and the pawn rank on c and g.

Relevant correction commits:
- `ff9ae8e113e7ec6185740336218ec0ada8439b78`
- `bc383a9607a64d370025d0585119a26853c8ab7e`

#### `src/main.c`

Added a minimal interactive command-line shell:

- initializes the starting position;
- accepts `board` to display the board;
- accepts `quit` to exit;
- displays the side to move.

This is a diagnostic shell, not a Shogi-playing interface. It does not accept moves or choose moves.

A small cleanup removed an unused character table and grouped promoted-piece display cases.

Cleanup commit: `8416fbecf8328b27d1aa2fcc6c7334ce6cdd9dd0`

#### `tests/test.c`

Added assertions for:

- Black to move in the initial position;
- both kings' locations and sides;
- pawn ranks and ownership;
- empty hands at game start.

The initial test incorrectly checked the pawn rank at board indices for rank b. The user ran the test and reported an assertion failure. The test was corrected to check ranks c and g and to verify the side bits as well.

Correction commit: `854c7ed510173c8593b7d9b2da5c8eccb4c14fc7`

#### `Makefile`

Added these targets:

- `make` / `make all`: build `mini-shogi`;
- `make test`: build and run `test-mini-shogi`;
- `make clean`: remove generated executables.

Default compiler flags are `-std=c11 -O2 -Wall -Wextra -Wpedantic`.

### User-side build and test report

The user cloned the repository on a MacBook Air M4 and ran:

```sh
git clone https://github.com/yh192168/MINI-SHOGI.git
cd MINI-SHOGI
make
./mini-shogi
```

Observed result:

- compilation succeeded with the system `cc`;
- the executable started;
- the `board` command displayed a standard-looking initial board;
- the `quit` command exited.

The user then ran:

```sh
make test
```

The first run failed because the test expected pawns on the wrong rank. The test was corrected in the repository. **The corrected test has not yet been confirmed by a subsequent user run in the conversation.** Do not mark the test suite as passing until that rerun is reported or independently executed.

### Current implementation status

Completed:

- repository initialized;
- project objective and provisional record scope documented;
- initial C11 position data structure added;
- standard initial board setup implemented;
- board display command implemented;
- initial-position assertions added;
- Makefile build and test targets added;
- user confirmed that the initial build and board display work.

Not yet implemented:

- move representation and move parser;
- pseudo-legal move generation;
- legal move filtering and self-check prevention;
- promotion and promotion choice;
- captures and hand updates;
- drops and drop restrictions;
- check and checkmate detection;
- uchifuzume;
- repetition and other game-ending rules;
- actual computer move selection;
- a complete playable game;
- executable-size benchmark and reproducible size report;
- Guinness title proposal review and evidence plan.

No claim of a complete Shogi engine, rules-complete play, or Guinness record is justified at this stage.

## Ongoing logging procedure

For every subsequent development session, add a dated entry to this file. Each entry should include, as applicable:

1. objective of the session;
2. exact files created, changed, or removed;
3. concrete implementation details;
4. design decisions and reasons;
5. commands or build settings used;
6. tests run and their exact outcomes;
7. bugs discovered and how they were corrected;
8. commit hashes or links;
9. remaining work and risks.

Never record a test as passed unless it was actually run and the result is known. Separate completed work from proposed next steps. Keep this log updated in the same repository as the implementation.


## 2026-12-23 — User confirmation of corrected initial-position tests

### Objective

Verify that the corrected initial-position test from commit `854c7ed510173c8593b7d9b2da5c8eccb4c14fc7` passes in the user's local macOS environment.

### Environment and actions reported

The user reported running the following commands in Terminal on a MacBook Air M4:

```sh
git clone https://github.com/yh192168/MINI-SHOGI.git
cd MINI-SHOGI
make
./mini-shogi
```

The build command invoked:

```sh
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic src/main.c src/position.c -o mini-shogi
```

The compiler completed without reported warnings or errors. The program started and displayed the initial board when the user entered `board`. The displayed position was:

```text
  9 8 7 6 5 4 3 2 1
a l n s g k g s n l
b r b . . . . . b r
c p p p p p p p p p
d . . . . . . . . .
e . . . . . . . . .
f . . . . . . . . .
g P P P P P P P P P
h R B . . . . . B R
i L N S G K G S N L
side to move: Black
```

The user entered `quit`; the program returned to the shell prompt.

### Initial test failure and repository update

The user next ran `make test` against the initially cloned checkout. It failed with:

```text
Assertion failed: (PIECE_KIND(p.board[9 + file]) == PAWN), function main, file test.c, line 17.
make: *** [test] Abort trap: 6
```

This was the previously identified test-index error: the test expected pawns on rank b, while the standard initial position places them on ranks c and g.

The user then ran:

```sh
git pull
make test
```

Git updated the local `main` branch from `8416fbe` to `854c7ed`, changing `tests/test.c` (5 insertions, 1 deletion). The updated test was compiled and executed:

```text
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic tests/test.c src/position.c -o test-mini-shogi
./test-mini-shogi
All tests passed.
```

### Verified result

**The corrected initial-position test passed on the user's MacBook Air M4.** This is a user-reported local test result, not a test run performed by the repository maintainer or by CI.

The verified scope is limited to the assertions in `tests/test.c`: initial side to move, king positions and ownership, pawn ranks and ownership, and empty hands. It does not verify move generation or full Shogi rules.

### Current next step

Proceed to the next implementation milestone: define a move representation and implement pseudo-legal move generation for the piece types. Add focused tests for each movement pattern before implementing the full legality filter. Keep this log synchronized with every code and test change.

## 2026-12-23 — First pseudo-legal board move generator

### Objective

Implement the first movement-rule layer for board pieces. The goal is to enumerate destinations based on piece movement and occupancy, while deliberately leaving full legality, promotion choices, and drops for later milestones.

### Files changed or added

- `src/shogi.h`: added `SHOGI_MAX_MOVES`, the `Move` structure, and the public `generate_pseudo_legal` declaration.
- `src/movegen.c` (new): implemented step and sliding movement generation for all unpromoted pieces, promoted minor pieces, horse, and dragon.
- `tests/test.c`: expanded tests for starting-position move count, orientation, pawn, knight, silver, rook, bishop, promoted-pawn/gold movement, king movement, blockers, captures, and output capacity.
- `Makefile`: added `src/movegen.c` to both executable and test builds.

### Movement conventions

The board remains indexed as `rank * 9 + file`. Black (side 0) advances toward decreasing rank indices; White (side 1) advances toward increasing rank indices.

Step movement rejects a friendly-occupied destination and permits an enemy-occupied destination as a capture. Sliding movement continues through empty squares, includes the first enemy-occupied square as a capture, and stops there. A friendly-occupied square is not included and stops the ray.

Implemented movement patterns:

- pawn: one square forward;
- lance: any unobstructed distance forward;
- knight: two forward and one file sideways;
- silver: three forward directions and two backward diagonals;
- gold and promoted pawn/lance/knight/silver: three forward directions, sideways, and one straight backward;
- bishop: diagonal sliding;
- rook: orthogonal sliding;
- king: one square in any direction;
- horse: bishop sliding plus one-square orthogonal steps;
- dragon: rook sliding plus one-square diagonal steps.

### Deliberate limitations

The generator is pseudo-legal, not a complete legal-move generator. It does not yet:
- reject a move that leaves the moving side's king in check;
- distinguish optional/mandatory promotion or generate promoted and unpromoted variants;
- generate drops from hand or enforce nifu, dead-rank, or uchifuzume restrictions;
- calculate check, checkmate, repetition, or game endings;
- validate that a position contains exactly one king per side.

The function returns the total number of generated moves and writes at most the supplied output capacity. Callers must provide storage for the number of entries they intend to inspect.

### Tests added

The test suite now checks:
- 21 pseudo-legal moves in the standard initial position under the current board-move-only rules;
- forward direction for both sides;
- knight and silver movement;
- rook and bishop sliding;
- friendly blockers and enemy capture squares;
- promoted minor piece movement as gold;
- king movement;
- return count when output capacity is smaller than the number of moves.

### Verification status

GitHub Actions Run #239 passed the standard board and all 69 TEST_MODE cases. The standard COM measured 214 bytes. SHA-256: `093a91914c38d0ee52bffebfbd69216e560c1b8ec665284081445aa4184ea9ee`.

## 2026-12-24 — Prune non-standard piece data from the standard COM

The standard-start DOS COM now excludes promoted-piece offset entries and Horse/Dragon prefix bytes that cannot occur in the initialized position. TEST_MODE retains all 14 piece kinds, both orientations, and the complete direction data; its 69 independent cases still pass. GitHub Actions Run #239 measured the standard COM at **214 bytes**, generated 30 starting moves, and passed all 69 TEST_MODE cases. SHA-256: `093a91914c38d0ee52bffebfbd69216e560c1b8ec665284081445aa4184ea9ee`. This is a scope-specialized record candidate; it must not be compared directly with the generalized TEST_MODE binary.


## 2026-12-24 — Share the pawn terminator with the empty-square table entry

### Objective

Remove one standard-COM data byte by reusing the pawn direction list's zero terminator as the empty-square `XLAT` entry.

### Implementation

In the standard-only layout, the pawn list (`0x75,0`) precedes the eight-entry table. `BX=piece_offsets-1` makes the shared terminator the index-0 entry; the pawn offset is signed `-2` and is sign-extended by the existing `CBW`. TEST_MODE retains the original generalized table and direction layout.

### Verification status

The expected standard COM size is 213 bytes. GitHub Actions must verify the standard start board and all 69 independent TEST_MODE cases before acceptance.
