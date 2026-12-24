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

The source changes were committed to GitHub. No local compiler or test execution was performed as part of this commit operation. The user must run `make clean && make test && make` locally and report the exact output before this milestone is marked as tested.

### Next work

After verifying this milestone, add focused tests and implementation for lance, gold, horse, and dragon, then implement promotion variants and legal-move filtering. Do not describe this generator as a complete Shogi engine.


### Pre-verification test review correction

A static review of the newly added test expectations found two arithmetic mistakes before the user ran the new test suite:

- The initial position has **19**, not 21, pseudo-legal board moves: 9 pawn moves, 4 silver moves, and 6 gold moves. The initial knights are blocked by their own pawns, and the other pieces are blocked in the starting position.
- The rook blocker test has **11**, not 10, destinations: one square before the friendly blocker, two squares including the enemy capture, and four squares in each horizontal direction.

The test file was corrected accordingly. Additional direct movement-count tests were added for lance (4), gold (6), horse (20), and dragon (20) from an otherwise empty central-square position. These are expected values encoded in tests, not yet observed passing results.

This correction was made before local execution. The full suite still requires the user to run `make clean && make test && make`.


## 2026-12-23 — Correct initial-position pseudo-legal move count

### User-reported verification attempt

The user pulled commit `16f71ab` and ran:

```sh
make clean
make test
make
```

The clean test build included `src/movegen.c`, confirming that the new source was now part of the test target. The test executable then aborted at the initial-position assertion expecting 19 moves. The subsequent `make` command compiled the main executable successfully, but this does not establish that the test suite passed.

### Root cause and correction

The expected initial-position move count was miscalculated in the previous change. Recounting the Black pseudo-legal board moves under the implemented rules gives:

- 9 pawn moves;
- 4 silver moves (each silver has one forward diagonal blocked by its own bishop);
- 6 gold moves;
- 3 king moves.

Total: **22**.

The knights cannot move because their target squares are occupied by their own pawns. The lances, rook, and bishop are blocked by their own pieces. The test expectation was therefore changed from 19 to 22.

This is a correction to the test expectation, not a change to the move-generation algorithm. The corrected test has not yet been run by the user. The next verification command is:

```sh
git pull
make clean
make test
make
```

Record the result only after the user reports the actual output.


## 2026-12-23 — Correct side-relative movement for silver and gold

### User-reported failure

After pulling commit `9845b96`, the user ran:

```sh
git pull
make clean
make test
make
```

The test executable compiled, then failed at the starting-position move-count assertion:

```text
Assertion failed: (generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES) == 22), function test_start_position, file test.c, line 41.
```

The subsequent `make` compiled the main executable, but the test suite did not pass.

### Root cause found by source inspection

The previous correction to the expected count of 22 was mathematically correct for the standard starting position, but the move generator itself contained a direction-sign error for silver and gold pieces.

The direction tables `silver_black` and `gold_black` were already written from Black's perspective. The implementation then multiplied their rank offsets by `forward`, where Black's `forward` is -1. This reversed the intended Black directions a second time. As a result, Black's silver and gold movement was wrong in the initial position and in other positions. This was an implementation defect, not a reason to lower the expected count.

### Code correction

File changed: `src/movegen.c`

Introduced a separate `black_relative` direction multiplier:
- Black uses +1, preserving the rank offsets already expressed from Black's perspective.
- White uses -1, mirroring those offsets for the opposite side.

Applied this multiplier to the rank component of both silver and gold movement tables. Pawn, lance, and knight continue to use the existing `forward` value because their movement is defined directly relative to the moving side.

Commit: `513fbfd6e62d282229f25c992bed106b0dfe9720`

### Verification status

The correction was committed to GitHub after source inspection. It has **not** yet been compiled or tested in the user's environment, and no passing result is claimed.

Requested next commands:

```sh
git pull
make clean
make test
make
```

The expected starting-position count remains 22, but that expectation must be confirmed by an actual test run. The suite also needs to confirm that silver and gold movement is mirrored correctly for White, not only that the initial Black position has the expected count.


## 2026-12-23 — Correct silver movement test destinations

### User-reported test result

The user pulled commit `3ed2313` and ran the clean build/test sequence. The test executable compiled, then failed at:

```text
Assertion failed: (has_move(moves, n, 40, 39)), function test_knight_and_silver, file test.c, line 77.
```

The subsequent `make` command did not report a compilation error in the supplied output, but the test suite had failed and must not be marked as passing.

### Diagnosis

The failing assertion was in the silver-general test, not evidence of another move-generator defect.

The test placed a Black silver at square 40 (rank 4, file 4). A silver moves one square to any of the three forward squares or either backward diagonal. It does **not** move horizontally sideways.

The test incorrectly expected destinations 39 and 41, which are the horizontal left and right squares. Those are gold-general movement destinations, not silver-general destinations.

Using the board indexing rule `rank * 9 + file`, the correct Black silver destinations from square 40 are:
- 30: forward-left;
- 31: forward;
- 32: forward-right;
- 48: backward-left;
- 50: backward-right.

### Correction

File changed: `tests/test.c`

Replaced the two incorrect horizontal destination assertions (39 and 41) with the correct backward-diagonal destinations (48 and 50). The movement implementation was not changed in this correction.

Commit: `dea5ff83bc9fdf4c122b30cd9cec5e9ce29257ee`

### Verification status

This is a test-expectation correction based on the standard silver movement rule and board-index mapping. The revised test suite has **not** yet been run. No test pass is claimed.

Next local verification:

```sh
git pull
make clean
make test
make
```

If the suite passes, the next improvement should add explicit White-side silver and gold orientation tests so the corrected side-relative logic is checked in both directions.


## 2026-12-23 — Correct total move count in rook blocker test

### User-reported test result

After pulling commit `e8ea824`, the user ran `make clean`, `make test`, and `make`. Compilation of the test executable succeeded, but execution stopped at:

```text
Assertion failed: (n == 11), function test_sliding_and_blockers, file test.c, line 90.
```

The test suite therefore did not pass. The later main-program build completed, but that does not change the failed test result.

### Diagnosis

The test position contains:
- a Black rook at square 40;
- a Black pawn at square 22, placed as a friendly blocker on the rook's upward ray;
- a White pawn at square 58, placed as an enemy capture target on the rook's downward ray.

The rook itself has 11 pseudo-legal destinations:
- one empty square before the friendly blocker;
- two squares downward, including the enemy pawn capture;
- four horizontal squares to the left;
- four horizontal squares to the right.

However, `generate_pseudo_legal` generates moves for **every** piece belonging to the side to move, not only the rook. The friendly Black pawn at square 22 is also scanned and contributes one legal-by-movement pawn destination (square 13). The enemy pawn at square 58 contributes no move because it is not the side to move.

Therefore the total returned move count for this test position is 12, while the rook-specific move count remains 11. The previous assertion counted only the rook's moves and overlooked the blocker pawn's own move.

### Correction

File changed: `tests/test.c`

Changed the total-count assertion in `test_sliding_and_blockers` from:

```c
assert(n == 11);
```

to:

```c
assert(n == 12);
```

The existing assertions that check the rook's blocked ray and capture destination remain unchanged. No move-generation implementation code was changed.

Commit: 9186516f09082246276aa6f7bddb04a8ad2ba591

### Verification status

This correction follows from inspection of the test position and the generator's behavior of scanning all moving-side pieces. The revised test has **not** yet been run by the user. No passing result is claimed.

Next local verification:

```sh
git pull
make clean
make test
make
```

If another assertion fails, diagnose that exact position and assertion before changing either the implementation or expected value.


## 2026-12-23 — User confirms pseudo-legal movement test suite passes

### User-reported commands

The user pulled the latest repository state and ran the following commands on the MacBook Air M4:

```sh
git pull
make clean
make test
make
```

Git updated the local branch from `e8ea824` to `754fc21`. The pull reported changes to `docs/development-log.md` and `tests/test.c`.

### Exact test/build output

```text
rm -f mini-shogi test-mini-shogi
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic tests/test.c src/position.c src/movegen.c -o test-mini-shogi
./test-mini-shogi
All tests passed.
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic src/main.c src/position.c src/movegen.c -o mini-shogi
```

### Verified result

The user-reported test suite completed successfully and printed `All tests passed.`. The main executable also compiled successfully with the configured C11 warning flags. No compiler warnings or errors appeared in the supplied output.

This confirms the currently implemented test cases for:
- standard starting-position setup and its 22 pseudo-legal board moves;
- pawn direction for Black and White;
- knight and Black silver movement;
- rook and bishop sliding;
- blocker and capture behavior;
- promoted pawn movement as a gold;
- king, lance, gold, horse, and dragon movement;
- move-output capacity behavior.

### Scope and limitations

This is a successful test milestone for the current pseudo-legal generator only. It does not establish full Shogi legality or a playable engine. In particular, explicit White-side silver and gold direction tests are still missing. Self-check filtering, promotion choices, drops, drop restrictions, checkmate, uchifuzume, repetition, and game-ending rules remain unimplemented.

### Next planned work

Add explicit mirrored-orientation tests for White silver and gold, and Black/White promoted minor pieces as appropriate. Then begin the next rules layer only after these orientation tests pass. Keep pseudo-legal move generation clearly distinguished from fully legal move generation.


## 2026-12-23 — Add mirrored silver and gold movement tests

### Objective

Expand movement-test coverage to verify that silver and gold movement is correct for both Black and White. This directly checks the side-orientation logic corrected earlier and reduces the risk that tests only validate Black's movement.

### File changed

- `tests/test.c`

Added `test_silver_and_gold_both_sides` and registered it in `main`.

### Test positions and expected movement

Each test uses an otherwise empty board and places one piece on square 40 (the center square). This isolates the movement pattern from blockers and other pieces.

- Black silver: destinations 30, 31, 32, 48, and 50.
- White silver: destinations 48, 49, 50, 30, and 32.
- Black gold: destinations 30, 31, 32, 39, 41, and 49.
- White gold: destinations 48, 49, 50, 39, 41, and 31.

The tests assert both the total number of generated moves and the presence of each expected destination. This checks the vertical mirroring of the two pieces, while retaining the existing tests for the initial position and other movement types.

### Implementation impact

No production source file was changed. The move generator in `src/movegen.c` is unchanged in this step. This commit adds test coverage only.

### Verification status

The test changes have been committed, but they have **not** yet been run in the user's local environment. No passing result is claimed for this new test.

Run:

```sh
git pull
make clean
make test
make
```

If the test suite fails, retain the exact assertion output and diagnose the movement implementation or test expectation before making another change.

### Next step

After these orientation tests pass, continue with promoted minor-piece coverage for both sides, then move toward implementing promotion-aware legal move handling. The current generator remains pseudo-legal and must not be described as a complete Shogi engine.


## 2026-12-23 — Confirm mirrored silver/gold tests and add promoted-minor tests

### Previous verification confirmed by the user

The user ran:

```sh
git pull
make clean
make test
make
```

The supplied terminal output showed:

```text
./test-mini-shogi
All tests passed.
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic src/main.c src/position.c src/movegen.c -o mini-shogi
```

This confirms that the newly added Black/White silver and gold orientation tests passed on the user's MacBook Air M4, and that the main executable compiled successfully. The result applies to the current test suite; it is not evidence of complete Shogi legality.

### New objective

Test all four promoted minor pieces for both sides. A promoted pawn, promoted lance, promoted knight, and promoted silver all move as gold generals. The test checks that this equivalence is respected regardless of side.

### File changed

- `tests/test.c`

Added `test_promoted_minors_both_sides` and registered it in the test runner.

### Test design

For each of the four promoted piece kinds, the test creates an otherwise empty position with the piece on square 40. It repeats the test for Black and White.

Expected Black destinations: 30, 31, 32, 39, 41, 49.

Expected White destinations: 48, 49, 50, 39, 41, 31.

For each of the eight piece/side combinations, the test asserts exactly six generated moves and checks all six destinations.

### Implementation impact

Only `tests/test.c` was changed. No production move-generation code was modified.

### Verification status

The promoted-minor tests have been committed but have **not** yet been run locally. The previous successful test output predates this addition, so it must not be treated as verification of these new cases.

Run:

```sh
git pull
make clean
make test
make
```

### Next step

If these tests pass, extend coverage to promoted lance/knight/pawn edge-rank behavior and both-side lance/knight orientation. After movement geometry is adequately tested, begin implementing explicit legal-move filtering and promotion handling. The current API still generates pseudo-legal board moves only.


## 2026-12-23 — Record promoted-minor test success and add lance/knight edge tests

### Previous verification confirmed by the user

The user ran `git pull`, `make clean`, `make test`, and `make`. The output included `All tests passed.` and a successful compilation command for `mini-shogi`.

This verifies the test suite as it existed after adding promoted pawn, promoted lance, promoted knight, and promoted silver tests for both sides. It does not verify the new tests described below, and it does not establish full Shogi legality.

### New objective

Add focused tests for lance and knight movement orientation for both sides, and for the absence of off-board moves at the board edges.

### File changed

- `tests/test.c`

Added and registered:
- `test_lance_and_knight_both_sides`
- `test_dead_rank_movement_limits`

### Test design

From center square 40:
- Black lance: 31, 22, 13, 4.
- White lance: 49, 58, 67, 76.
- Black knight: 21, 23.
- White knight: 57, 59.

Edge cases:
- Black pawn and lance on rank 0 have no forward destination.
- Black knights on ranks 0 and 1 have no valid on-board jump.
- White pawn and lance on rank 8 have no forward destination.
- White knights on ranks 7 and 8 have no valid on-board jump.

These checks concern geometric pseudo-legal move generation only. They do not yet enforce mandatory promotion when an unpromoted piece would otherwise have no legal move.

### Implementation impact

Only `tests/test.c` was changed. No production source file was modified.

### Verification status

The new tests have been committed but have not yet been run locally. Do not treat the previous successful run as verification of these additions.

Run:

```sh
git pull
make clean
make test
make
```

### Next step

After these tests pass, inspect and test the move generator's board-boundary and sliding-piece behavior comprehensively. Then implement explicit move application and legal-move filtering, including promotion choices and mandatory promotion. The generator remains pseudo-legal at this stage.


## 2026-12-23 — User confirms lance, knight, and edge-rank tests pass

### User-reported commands

The user pulled commit `509386a` and ran the following commands in the repository on the MacBook Air M4:

```sh
git pull
make clean
make test
make
```

### Exact reported output

```text
rm -f mini-shogi test-mini-shogi
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic tests/test.c src/position.c src/movegen.c -o test-mini-shogi
./test-mini-shogi
All tests passed.
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic src/main.c src/position.c src/movegen.c -o mini-shogi
```

The pull fast-forwarded local `main` from `60cef70` to `509386a`. Git reported changes to `docs/development-log.md` and `tests/test.c` (137 insertions across the two files).

### Verified result

The user-reported test executable completed and printed `All tests passed.`. The main executable also compiled successfully with `-std=c11 -O2 -Wall -Wextra -Wpedantic`. No warning or error was present in the supplied output.

This confirms the current test suite, including:
- initial-position setup and the 22 pseudo-legal board-move count;
- pawn direction for both sides;
- knight and silver movement;
- silver and gold direction for both sides;
- all four promoted minor pieces moving as gold for both sides;
- lance and knight direction for both sides;
- pawn, lance, and knight geometric limits at the far ranks;
- rook and bishop sliding, blockers, and capture-square inclusion;
- gold, king, horse, and dragon movement;
- output-capacity behavior.

### Scope

The result verifies the movement cases represented in the current tests. It does not verify promotion selection or mandatory promotion, capture application, hand updates, drops, check detection, self-check prevention, checkmate, uchifuzume, repetition, or complete game play. The current generator remains pseudo-legal.

### Next implementation milestone

The movement geometry now has a useful baseline of passing tests. Before implementing the legal-move layer, add targeted tests for sliding-piece blockers and captures in all directions and for edge-file/rank behavior of step pieces. Then define and test move application, including capture demotion into hand and side-to-move changes. Legal filtering should follow only after move application and attack detection have independent tests. Promotion choice and mandatory promotion must be represented explicitly rather than silently folded into the current two-field `Move` structure.


## 2026-12-23 — Expand sliding-piece blocker and board-edge tests

### Objective

Extend pseudo-legal movement tests beyond the earlier single-ray blocker case. The new tests check all four rook directions, all four bishop diagonals, and a king on a board corner.

### File changed

- `tests/test.c`

Added and registered:
- `test_rook_blockers_all_directions`
- `test_bishop_blockers_all_diagonals`
- `test_king_corner_boundary`

### Test details

The rook test places a rook on square 40 and blockers on each orthogonal ray. It checks that:
- a friendly piece blocks movement and is not a destination;
- an enemy piece can be included as a capture destination;
- no generated rook move passes beyond either kind of blocker;
- the blocker pawns' own moves are included in the global move count.

The bishop test applies the same checks to diagonal rays and also verifies the unobstructed diagonals reach the board edge. The corner-king test checks that a king on square 0 has exactly three on-board adjacent destinations.

### Implementation impact

Only the test file was changed. No production movement code was modified.

### Verification status

These are newly committed test cases. They have not yet been compiled or run in the user's environment. The expected counts and destinations are assertions to be verified, not reported test results.

Run locally:

```sh
git pull
make clean
make test
make
```

The next implementation milestone remains move application, but it should not begin until this expanded movement suite passes. Move application must define capture demotion, hand indexing, side-to-move switching, and promotion behavior explicitly.


## 2026-12-23 — Correct the bishop blocker test's total move count

### User-reported failure

The user pulled the expanded sliding/boundary tests and ran:

```sh
git pull
make clean
make test
make
```

The test executable stopped at:

```text
Assertion failed: (n == 12), function test_bishop_blockers_all_diagonals, file test.c, line 350.
make: *** [test] Abort trap: 6
```

The later `make` command compiled the main executable, but the test suite failed and is not marked as passing.

### Diagnosis

The bishop is at square 40 (rank 4, file 4). The test places:
- a friendly Black pawn at square 30, immediately north-west of the bishop;
- an enemy White pawn at square 50, immediately south-east of the bishop.

The bishop therefore has:
- north-west: 1 destination (square 30, the friendly blocker is not actually a destination);
- south-east: 1 destination (square 50, capturable);
- north-east: 4 destinations (32, 24, 16, 8);
- south-west: 4 destinations (48, 56, 64, 72).

That is **10 bishop moves**, not 11. The friendly pawn at square 30 is also a Black piece and is scanned independently by the global generator; it adds one pawn move to the total. Thus the expected total is **11**, not 12.

The previous test comment incorrectly said the bishop had two south-east destinations. Because the enemy blocker is on the immediately adjacent square 50, the bishop can capture it but cannot continue to square 60.

### Correction

File changed: `tests/test.c`

Changed the total assertion in `test_bishop_blockers_all_diagonals` from 12 to 11. The move generator was not changed. Existing destination assertions continue to check that the bishop can capture square 50 and cannot pass through to square 60.

Commit: c01e6e1b9e1f2f7d06f3df234873eb9ab1b9039a

### Verification status

This is a test expectation correction based on the board geometry and the generator's all-own-pieces behavior. The corrected suite has not yet been run by the user. No passing result is claimed.

Run locally:

```sh
git pull
make clean
make test
make
```


## 2026-12-23 — Correct the bishop blocker test after rechecking friendly occupancy

### User-reported result after the previous correction

The user pulled commit `27dddb3` and reran:

```sh
git pull
make clean
make test
make
```

The test executable compiled, then failed at:

```text
Assertion failed: (n == 11), function test_bishop_blockers_all_diagonals, file test.c, line 350.
make: *** [test] Abort trap: 6
```

The main executable compilation command subsequently ran. The test suite did not pass.

### Correction to the previous diagnosis

The previous log entry and test correction contained another counting error. They counted the friendly pawn on square 30 as a bishop destination. That is incorrect.

Inspection of `add_move` in `src/movegen.c` confirms that a destination occupied by a friendly piece is rejected. Therefore, from the bishop on square 40:

- north-west: 0 bishop destinations; square 30 is occupied by a friendly pawn;
- south-east: 1 bishop destination; square 50 is an enemy piece and can be captured, but the bishop cannot continue to square 60;
- north-east: 4 destinations (32, 24, 16, 8);
- south-west: 4 destinations (48, 56, 64, 72).

The bishop therefore contributes 9 moves. The friendly pawn on square 30 is scanned separately by the generator and contributes one pawn move (to square 21). The total returned count is **10**.

The prior explanation that the bishop had 10 moves and the total was 11 was wrong because it treated the friendly blocker square as a capturable/destination square. The earlier correction also left an assertion claiming that the bishop could move to square 30. Both errors are corrected in this commit.

### Files changed

- `tests/test.c`
  - changed the expected total from 11 to 10;
  - changed the assertion for bishop move 40→30 from present to absent;
  - retained checks that the bishop cannot pass through either blocker and can capture the enemy pawn on square 50;
  - corrected the explanatory comment to 0 NW, 1 SE, 4 NE, and 4 SW bishop destinations, plus one move by the friendly pawn.

No production source file was changed. The movement implementation was not modified.

### Verification status

This commit corrects the test expectations by tracing the actual friendly-occupancy behavior and counting every moving-side piece. It has **not** yet been run by the user. No passing test result is claimed.

Run locally:

```sh
git pull
make clean
make test
make
```

Do not begin move application until the full test suite passes. If the assertion still fails, report the complete output so the exact position and generator behavior can be inspected again.

## 2026-12-23 — User confirms the corrected bishop blocker tests pass

### User-reported commands

The user pulled commit `838d4c1` and ran the full local build sequence on the MacBook Air M4:

```sh
git pull
make clean
make test
make
```

### Exact reported test/build output

```text
rm -f mini-shogi test-mini-shogi
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic tests/test.c src/position.c src/movegen.c -o test-mini-shogi
./test-mini-shogi
All tests passed.
cc -Isrc -std=c11 -O2 -Wall -Wextra -Wpedantic src/main.c src/position.c src/movegen.c -o mini-shogi
```

The pull fast-forwarded local `main` from `27dddb3` to `838d4c1`. Git reported updates to `docs/development-log.md` and `tests/test.c`.

### Verified result

The user-reported `test-mini-shogi` executable completed and printed `All tests passed.`. The main executable also compiled successfully with the repository's C11 warning flags. No warning or error appears in the supplied output.

This confirms the corrected bishop blocker test, including the distinction between a friendly blocker (not a destination) and an enemy blocker (a capturable destination), along with the complete existing movement test suite.

### Scope

This verifies the current pseudo-legal movement tests only. It does not verify move application, hand updates, promotion, drops, check detection, self-check prevention, checkmate, uchifuzume, repetition, or complete-game play. Those features remain unimplemented at this point in the development history.

## 2026-12-23 — Add pseudo-legal board move application and hosted CI

### User-confirmed baseline

Before this implementation, the user reported that the corrected movement test suite passed on macOS and that the main executable compiled successfully. That result is recorded in the preceding entry.

### Objective

Add a separately testable state-transition operation for an already generated pseudo-legal board move. This is an intermediate engine layer: it must move the piece, transfer captured material into the mover's hand in unpromoted form, and switch the side to move, without claiming full legal-move support.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`
- `.github/workflows/ci.yml` (new)

### Implementation

Added `position_apply_pseudo_legal_move(Position *p, Move move)`.

The function:
- rejects a null position, invalid side-to-move value, out-of-range square, same-square move, empty source, and a source piece belonging to the other side;
- verifies that the exact from/to pair is currently returned by `generate_pseudo_legal`;
- rejects king capture rather than treating a king as hand material;
- demotes captured promoted pawn/lance/knight/silver, horse, and dragon to pawn/lance/knight/silver, bishop, and rook respectively;
- increments the correct hand counter for the moving side;
- moves the piece, clears the source square, and switches the side to move;
- checks the destination hand counter for `UINT8_MAX` before incrementing;
- uses a temporary `Position` and only copies it back after validation, so rejected moves leave the input position unchanged.

The new API is explicitly named and documented as pseudo-legal. It does not implement promotion choices, drops, self-check, check evasion, or checkmate.

### Tests added

- A normal opening pawn move updates the board and side to move.
- Captures of every hand-eligible base and promoted piece are checked for both moving sides.
- Captured promoted minors and promoted major pieces enter hand in demoted form.
- Invalid moves, invalid side-to-move, null position, king capture, and hand-counter overflow are rejected.
- Rejected moves are checked for full-position immutability with `memcmp`.

### Continuous integration

Added a GitHub Actions workflow to run `make clean`, `make test`, and `make` on both Ubuntu and macOS. An additional Linux run enables AddressSanitizer and UndefinedBehaviorSanitizer for the test executable and main build.

### Verification status

The user has not yet run these new tests locally. The GitHub Actions workflow has not yet been observed completing. No passing result is claimed for this new implementation until the hosted jobs or a local run report success.

### Known limitations and next work

The move application routine validates pseudo-legal movement only; it can still apply a move that leaves the moving side's king in check. It does not apply promotion and cannot process drops. The next rules-engine layer is attack detection and check validation, followed by explicit promotion representation and drop handling.

## 2026-12-23 — Fix missing standard definition exposed by hosted CI

### Failure observed

The first GitHub Actions run for the move-application implementation failed on all three jobs (macOS, Ubuntu, and Linux sanitizers). The compiler diagnostics identified the same source issue:

```text
src/position.c:64:14: error: use of undeclared identifier 'NULL'
```

The new function checks for a null `Position *`, but `position.c` had not included the standard header that defines `NULL`. The code had not yet been tested by the hosted runners before the previous implementation entry was written.

### Correction

File changed: `src/position.c`

Added the explicit standard include:

```c
#include <stddef.h>
```

No behavior or API changed. This is a compile-time dependency correction.

### Verification status

The failed CI run is recorded as a failure, not a passing test. The include fix has been committed, but the rerun has not yet completed. Await the new macOS, Ubuntu, and sanitizer job results before treating the move-application implementation as verified.

## 2026-12-23 — Hosted CI passes after the standard-header fix

### Workflow run

GitHub Actions run: [C11 build and test #2](https://github.com/yh192168/MINI-SHOGI/actions/runs/51241441352)

- Tested commit: `4c83235e62ed0f916a7f74534fc713d683d36132`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result | Verified steps |
|---|---|---|
| `build-and-test (macos-latest)` | Success | clean, test suite, executable build |
| `build-and-test (ubuntu-latest)` | Success | clean, test suite, executable build |
| `linux-sanitizers` | Success | test suite with AddressSanitizer + UndefinedBehaviorSanitizer; executable build with both sanitizers |

All steps in all three jobs completed successfully.

### Verification significance

The new pseudo-legal move application tests compile and pass on the GitHub-hosted macOS and Ubuntu runners. The Linux sanitizer job also passed, providing additional runtime checks for the exercised test paths. The macOS runner used an ARM64 image.

This is hosted CI verification, not a direct build inside the assistant's local container. The assistant's container could not resolve `github.com` for a direct clone, so no local-container test is claimed. The user has not yet reported running the newly added move-application tests on their own Mac.

### Resolved status

The missing `<stddef.h>` include was the only failure observed in the initial CI attempt. After adding it, all three jobs passed. The original failed run remains part of the development history; the successful rerun is the verification result for this implementation.

## 2026-12-23 — Add geometric attack detection and king check queries

### Objective

Provide an independently testable basis for detecting check. Separate the query "is this square attacked by this side?" from "is this side's king in check?" and define explicit invalid-position results.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`

### APIs

Added:

- `position_is_square_attacked(const Position *p, int square, int by_side)`
- `position_in_check(const Position *p, int side)`

Both return 1 for true, 0 for false, and -1 for invalid arguments or invalid king count (for `position_in_check`).

### Design

The square-attack query copies the position, clears only the queried destination square, sets the probe's side-to-move to the attacking side, and reuses the pseudo-legal move generator. Clearing the queried square allows the routine to detect attacks on a square currently occupied by a friendly piece. Intermediate occupied squares remain in place, so rook, bishop, and lance rays are still blocked correctly. Knight jumps remain independent of intermediate occupancy.

The check query locates exactly one king belonging to the requested side. A missing or duplicate king is treated as an invalid position and returns -1. It then asks whether the opposing side attacks the king square.

This is geometric pseudo-legal attack detection. It deliberately does not yet perform pin analysis or legal-move filtering; those are separate rules-engine stages.

### Tests added

- Black and White pawn attack orientation.
- Positive and negative pawn-check cases.
- Rook and bishop rays with and without intervening blockers.
- Knight attack despite an occupied intermediate square.
- Black and White lance direction.
- Invalid square, invalid side, null pointer, missing king, and duplicate king handling.

### Verification status

The preceding move-application implementation passed GitHub Actions on macOS and Ubuntu, plus the Linux sanitizer job. The newly added attack-detection tests have not yet run in CI at the time of this entry. No result is claimed until the next workflow run completes.

## 2026-12-23 — Attack detection passes hosted CI

### Workflow run

GitHub Actions run: [C11 build and test #5](https://github.com/yh192168/MINI-SHOGI/actions/runs/51241661200)

- Tested commit: `2aef98a410181d9e6636b6e273062db8613d827a`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

Each build-and-test job completed the clean, test, and executable-build steps. The sanitizer job completed the test suite and executable build with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### Verified scope

The hosted suite now passes with the new attack/check tests for pawn direction, rook and bishop blockers, knight jumps, lance direction, invalid query arguments, and missing/duplicate kings. This result verifies the current geometric attack-query implementation on the tested CI runners; it does not establish full legal play.

The test result is from GitHub Actions. The user has not yet reported running these latest tests locally.

### Remaining rule-engine limitations

Attack detection currently reuses the pseudo-legal movement generator. It is a geometric attack query, not a complete legal-move validator. Promotion, drops, nifu, dead-rank drop rules, uchifuzume, self-check filtering, checkmate, repetition, and game-ending rules remain incomplete.

## 2026-12-23 — Add self-check filtering for board moves

### Objective

Use the geometric check query to distinguish a pseudo-legal board move from a board move that preserves the moving side's king safety.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`

### API

Added `position_apply_legal_move(Position *p, Move move)`.

The function:
1. Validates the position pointer and side-to-move.
2. Applies the candidate to a temporary position using `position_apply_pseudo_legal_move`.
3. Locates the moving side's king in the resulting position and tests whether the opponent attacks it.
4. Commits the temporary position only if the check query returns exactly 0.

A candidate that fails pseudo-legal movement, leaves the king attacked, or produces an invalid king count is rejected without modifying the original position. A move that starts while the moving side is in check is still allowed when it successfully resolves that check.

### Tests added

- An ordinary opening pawn move is accepted.
- Moving a gold that currently blocks a rook line is rejected when it exposes the king.
- A gold move that blocks a checking rook line is accepted as a check evasion.
- A king move onto a square attacked by an enemy pawn is rejected.
- Rejected self-check moves are checked for position immutability.

### Scope and limitations

This legal-move function handles board moves only. Promotion is not represented in `Move`; drops are not generated; mandatory promotion and drop restrictions are absent. The attack query is geometric and based on pseudo-legal movement. This is an intermediate legality layer, not yet a complete standard-Shogi legal move generator.

### Verification status

The preceding geometric attack implementation passed the three-job GitHub Actions workflow on macOS, Ubuntu, and Linux sanitizers. The self-check filtering tests added here have not yet run. Await the next workflow result before claiming this stage is verified.

## 2026-12-23 — Self-check filtering passes hosted CI

### Workflow run

GitHub Actions run: [C11 build and test #9](https://github.com/yh192168/MINI-SHOGI/actions/runs/51241818657)

- Tested commit: `dd1cce44149a600d7ac835d64d0a05d1930bcd89`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

The macOS and Ubuntu jobs completed clean, test, and executable-build steps. The Linux sanitizer job completed the test and executable build with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### Verified behavior

The new self-check tests passed, including:
- rejecting a move that exposes the moving side's king to a rook line;
- accepting a move that blocks a checking rook line;
- rejecting a king move onto a square attacked by a pawn;
- preserving the original position when a self-checking move is rejected;
- accepting an ordinary safe opening move.

The implementation's behavior for this set of test positions is verified on the hosted CI runners. The user has not yet reported running these latest self-check tests on the local Mac.

### Scope

`position_apply_legal_move` currently filters pseudo-legal board moves by checking the moving side's king after the move. It does not yet include promotion choices, drops, mandatory promotion, nifu, dead-rank drop rules, uchifuzume, checkmate detection, repetition, or all game-ending rules. It is not yet a complete Shogi engine.

## 2026-12-23 — Self-check filtering passes GitHub Actions

### Workflow run

GitHub Actions run: [C11 build and test #9](https://github.com/yh192168/MINI-SHOGI/actions/runs/51241818657)

- Tested commit: `dd1cce44149a600d7ac835d64d0a05d1930bcd89`
- Status: `completed`
- Conclusion: `success`

All three jobs passed:
- macOS build, test, and executable build;
- Ubuntu build, test, and executable build;
- Linux test and executable build with AddressSanitizer and UndefinedBehaviorSanitizer.

The self-check tests cover exposed-king rejection, check evasion by blocking a rook line, rejection of a king move into a pawn attack, and no mutation after an illegal move is rejected. This verifies the current implementation on hosted runners. The user has not yet reported running this latest stage locally.

This remains a partial legal-move layer. Promotion, drops, mandatory promotion, nifu, dead-rank drops, uchifuzume, checkmate, repetition, and complete game-ending rules are not implemented.

## 2026-12-23 — Add promotion choices and mandatory promotion

### Objective

Represent the promotion choice explicitly and enforce standard promotion-zone and mandatory-promotion conditions in the board legal-move application path.

### Files changed

- `src/shogi.h`
- `src/movegen.c`
- `src/position.c`
- `tests/test.c`

### Move representation

Extended `Move` with a `promote` byte:
- `0`: keep the piece unpromoted;
- `1`: promote the moving piece.

The pseudo-legal move generator initializes this field to 0. It continues to enumerate movement destinations, not separate promotion variants; the caller selects promotion explicitly when applying a legal move.

### Rules implemented

- Pawn, lance, knight, silver, bishop, and rook can promote.
- Promotion is available when either the origin or destination square is in the opponent's promotion zone.
- Promotion is optional when the piece retains an unpromoted move.
- A pawn or lance must promote when its destination is the final rank.
- A knight must promote when its destination is either of the final two ranks.
- White's promotion zone and mandatory-promotion ranks are the vertical mirror of Black's.
- Gold, king, and already promoted pieces cannot promote.
- Promotion flags other than 0 and 1 are rejected.
- The pseudo-legal state-transition API rejects promotion requests; promotion is handled only by `position_apply_legal_move`.

Promotion is applied after the underlying movement/capture transition and before the moving side's king-safety test. Captured pieces still enter hand in demoted form.

### Tests added

- Optional promotion for all six promotable kinds, for both sides.
- Optional non-promotion where an unpromoted move remains possible.
- Mandatory pawn, lance, and knight promotion for both sides.
- Rejection of promotion outside the zone.
- Rejection of Gold promotion and invalid promotion flag values.
- Rejection of promotion flags by the pseudo-legal-only state-transition API.

### Verification status

These promotion tests have not yet run in CI. The prior self-check stage passed on macOS, Ubuntu, and Linux sanitizer runners; that result does not verify the new promotion implementation.

### Test-fixture audit

After extending `Move` with the promotion flag, a source audit found one older test fixture still using a two-field aggregate initializer. It was updated to explicitly initialize `promote = 0` so all move fixtures have defined promotion state and compile without missing-field warnings.

## 2026-12-23 — Correct the standard initial rook and bishop placement

### Discovery

A source review of `position_start` found that both players' rook and bishop placements were not in the standard files. The existing initialization used the same symmetric `hand_rank` array for both sides, placing rooks on the outer files and bishops one file inward. This did not match the standard opening diagram.

The Japanese Shogi Association's official match rules show the standard initial arrangement and identify the rook and bishop positions in the starting formation:
- Rules page: https://www.shogi.or.jp/match/taikyoku_rules/
- Initial-position diagram: https://www.shogi.or.jp/match/images/taikyoku_rules01.jpg

With this repository's board index, columns are displayed from left to right as 9, 8, ..., 1. The correct second-rank placement is:
- upper/White side: bishop on file 2 and rook on file 8;
- lower/Black side: rook on file 2 and bishop on file 8.

### Files changed

- `src/position.c`
- `tests/test.c`

### Correction

Replaced the shared `hand_rank` array with separate `white_hand_rank` and `black_hand_rank` arrays. The board now initializes:
- White bishop at row 1, file index 1; White rook at row 1, file index 7.
- Black rook at row 7, file index 1; Black bishop at row 7, file index 7.

### Tests added

The initial-position test now asserts the exact four rook/bishop squares, asserts that the two outer second-rank squares are empty, and counts one king, one rook, and one bishop for each side.

### Verification status

This correction has not yet run in CI. Earlier movement tests passed but did not check the exact initial rook/bishop files; those earlier results must not be interpreted as verifying the corrected starting formation.

### Follow-up: update the initial move-count expectation

The first CI run after correcting the rook/bishop files failed because the initial-position test still expected the old total of 22. That number came from the previous incorrectly arranged starting position.

For the corrected standard setup, the pseudo-legal board-move count is 30:
- 9 pawn advances;
- 15 moves from the back-rank pieces (including the two lances);
- 6 horizontal rook moves along the second rank;
- the bishop remains blocked by the opening formation.

Updated the assertion in `tests/test.c` from 22 to 30. This is a correction to the test's expected result; no move-generation code change was needed. The corrected expectation has not yet passed CI.

## 2026-12-23 — Promotion rules and corrected initial setup pass hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51242445835)

- Tested commit: `0f6cabe0e19ae36d81f1205264f1dcf51306b4c8`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

The macOS and Ubuntu jobs completed clean, test, and executable-build steps. The Linux job completed the tests and executable build with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### Verified scope

This run includes:
- exact standard initial rook/bishop positions;
- updated initial pseudo-legal board-move count of 30 for the correctly arranged start position;
- pseudo-legal board-move application and capture demotion into hand;
- geometric attack and king-in-check queries;
- self-check filtering and tested check evasions;
- optional promotion for pawn, lance, knight, silver, bishop, and rook for both sides;
- mandatory pawn/lance promotion on the last rank and knight promotion on the last two ranks, for both sides;
- rejection of out-of-zone promotion, Gold promotion, and invalid promotion flag values.

All three hosted jobs pass for this combined implementation. The user has not yet reported running the updated full suite locally on their Mac.

### Important correction to historical baseline

The earlier initial-position expected move count of 22 was based on the incorrectly placed rook and bishop in the old setup. After correcting the standard opening placement, the expected pseudo-legal board-move count is 30. Historical entries above preserve the sequence of discoveries; the latest test and this CI run supersede the earlier baseline expectation.

### Remaining work

Drops and their restrictions (including nifu and dead-rank rules), uchifuzume, checkmate, repetition, adjudication/game-ending rules, complete game protocol, and an executable that actually accepts moves and plays a game remain unimplemented.

## 2026-12-23 — Add drop candidate generation and king-safe drop application

### Objective

Introduce a distinct drop representation and implement the basic hand-drop rules without mixing drops into the board-move `Move` structure.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`

### APIs

Added `Drop` with destination square and unpromoted piece kind.

Added:
- `generate_pseudo_legal_drops`
- `position_apply_drop_if_king_safe`

### Rules implemented

- A drop requires the corresponding piece to be present in the mover's hand.
- Only unpromoted hand-piece kinds from pawn through rook can be dropped.
- The destination must be empty.
- Nifu is enforced for an unpromoted pawn already on the same file; a promoted pawn does not count.
- Pawn and lance cannot be dropped on the final rank.
- Knight cannot be dropped on either of the final two ranks.
- The hand count is decremented, the dropped piece is placed, and the side to move switches.
- Drop application is rejected if it leaves the mover's king in check. A drop that interposes on a checking rook line is accepted.

The candidate generator returns drops satisfying hand, nifu, dead-rank, and empty-square conditions; it does not filter self-check.

### Explicit remaining rule

**Uchifuzume is not implemented yet.** The current application function is deliberately named `position_apply_drop_if_king_safe` rather than claiming complete legal-drop support. It can still accept a pawn drop that gives immediate checkmate. This must be fixed before the engine can claim complete legal Shogi rules.

### Tests added

- Hand consumption and side-to-move update.
- Nifu and the promoted-pawn exception.
- Pawn/lance/knight dead-rank restrictions for both sides.
- Rejection of missing hand material, occupied destinations, and promoted drop kinds.
- Rejection of drops that fail to resolve check.
- Acceptance of a drop that blocks a checking rook line.

### Verification status

These drop tests have not yet run in CI. The immediately preceding full suite, including promotion and the corrected standard initial position, passed on macOS, Ubuntu, and Linux sanitizers. That result does not verify the new drop functionality.

## 2026-12-23 — Basic drop rules pass hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51242699599)

- Tested commit: `4988057f88df9546853a49b1849f0d9d069ac8f2`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

All three jobs passed. The macOS and Ubuntu jobs completed the clean, test, and executable-build steps. The Linux job completed the tests and executable build with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### Verified drop behavior

The tested drop implementation:
- consumes the correct hand counter and changes the side to move;
- rejects drops without the relevant piece in hand;
- rejects occupied destination squares and promoted piece kinds;
- enforces nifu for an unpromoted same-side pawn, but not for promoted pawns or opposing pawns;
- enforces pawn/lance final-rank and knight final-two-rank restrictions for both sides;
- rejects drops that leave the mover's king in check;
- permits a drop that blocks a checking rook line.

### Remaining limitation

Uchifuzume (pawn-drop mate prohibition) is not implemented. The API is intentionally named `position_apply_drop_if_king_safe` and must not be treated as complete legal-drop validation until uchifuzume is added. Checkmate and complete game handling also remain unimplemented.

## 2026-12-23 — Enforce the pawn-drop mate prohibition (uchifuzume)

### Objective

Reject a pawn drop that gives immediate checkmate, while permitting a checking pawn drop when the defender has at least one legal response.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`

### Implementation

Added `side_has_legal_board_reply`, which enumerates the defender's pseudo-legal board moves and tests both promotion choices through `position_apply_legal_move`. Mandatory promotion is therefore considered when checking whether a reply exists.

After a pawn drop is applied to a temporary position:
1. The dropping side's king must remain safe.
2. The opposing side's king must be present exactly once so check can be evaluated.
3. If the drop does not give check, it may proceed.
4. If the drop gives check and the defender has no legal board move, the drop is rejected as uchifuzume.
5. Otherwise the position is committed.

The reply search considers board moves only. A pawn check is a direct attack on the adjacent square in front of the dropped pawn; a drop cannot capture the checking pawn or interpose between it and the king. The defender must move a board piece or king to answer it.

### Tests added

- A constructed pawn-drop mate position is rejected and leaves the original position unchanged.
- A checking pawn drop is accepted when the defending king has a legal escape.
- The post-drop check state and subsequent king escape are verified.

### Verification status

The new uchifuzume tests have not yet run in CI. The prior basic drop implementation passed on macOS, Ubuntu, and Linux sanitizers; that result does not verify the new mate test.

### Follow-up: make the ordinary pawn-drop fixture a valid two-king position

The first CI run after adding uchifuzume failed in `test_drop_consumes_hand_and_changes_turn`. The test had created only the dropping side's king. The strengthened pawn-drop operation now queries the opposing king to determine whether a pawn drop gives check; it correctly rejects a position with no opposing king.

Updated the fixture to include a White king on square 0, far from the dropped Black pawn on square 40. The test continues to verify that a normal pawn drop consumes one pawn, places it on the board, and changes the side to move. This is a test-fixture correction, not a relaxation of the two-king requirement for pawn-drop mate validation.

The corrected test has not yet passed CI.

## 2026-12-23 — Uchifuzume implementation passes hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51243126178)

- Tested commit: `bbe9b527700c6139d23357784fd21b3aea2a4a05`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

The macOS and Ubuntu jobs completed clean, test, and executable-build steps. The Linux sanitizer job completed the test suite and executable build with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### Verified uchifuzume behavior

The test suite verifies:
- a pawn drop that gives immediate checkmate is rejected;
- the original position remains unchanged after rejection;
- a checking pawn drop is accepted when the defending king has a legal escape;
- the defender can then make that king escape legally.

### CI-discovered test fixture correction

The first uchifuzume CI attempt exposed an older pawn-drop test position with no opposing king. Since a pawn-drop application must determine whether the opposing king is checked, that fixture was incomplete. The test now includes both kings, with the defending king outside the dropped pawn's attack. The corrected suite passed on all three CI jobs.

### Scope

This verifies the new pawn-drop mate prohibition test cases and the existing move, capture, promotion, check, and drop tests on hosted runners. It does not yet implement checkmate reporting, repetition, sennichite/perpetual-check handling, impasse, declaration wins, or a complete game protocol. The user has not yet reported running this newest full suite locally.

## 2026-12-23 — Add legal-move availability and checkmate queries

### Objective

Determine whether the side to move has any legal action, including board moves and drops, and expose a checkmate query based on check plus absence of legal replies.

### Files changed

- `src/shogi.h`
- `src/position.c`
- `tests/test.c`

### APIs

Added:
- `position_has_legal_move(const Position *p)`: returns 1 if at least one legal board move or drop exists, 0 if none, and -1 for invalid input/king state.
- `position_is_checkmate(const Position *p)`: returns 1 if the side to move is in check and has no legal response, 0 otherwise, and -1 for invalid input/king state.

### Search procedure

The legal-action query:
1. Validates the position and confirms the side to move has exactly one king.
2. Generates pseudo-legal board moves.
3. For each board move, tries the non-promotion and promotion forms through `position_apply_legal_move`. This also enforces mandatory promotion.
4. If no board move is legal, generates pseudo-legal drops and checks them using `position_apply_drop_if_king_safe`, which includes self-check and uchifuzume.
5. Returns as soon as one legal action is found.

The checkmate query first checks the side-to-move king. A safe king means the position is not checkmate. A checked king is checkmate only if the legal-action query finds no board move and no legal drop.

### Tests added

- A constructed pawn-check position with all king escapes covered and the checking pawn defended has no legal response and is reported as checkmate.
- A checked king with a legal escape is not reported as checkmate.
- A checked king with its board moves blocked can still have a legal drop response that interposes on a rook line; that position is not checkmate.
- Null input, missing king, and invalid side-to-move are rejected as invalid queries.

### Verification status

These checkmate-query tests have not yet run in CI. The uchifuzume suite immediately preceding this change passed on macOS, Ubuntu, and Linux sanitizers. That earlier result does not verify the new checkmate logic.

## 2026-12-23 — Legal-action enumeration and checkmate queries pass hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51243378886)

- Tested commit: `7c7f03c3d6c3989f660a79c6f45559959ca6adda`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

All clean, test, executable-build, AddressSanitizer, and UndefinedBehaviorSanitizer steps completed successfully.

### Verified behavior

The tests now verify:
- checkmate when the side to move is checked and all board responses are illegal;
- a checked king with an available escape is not checkmate;
- a checked king with no legal board move can still avoid checkmate by dropping a piece to interpose on a rook line;
- invalid positions and missing kings are reported as invalid queries.

The legal-action search checks board moves with both promotion states and then legal drops. Drop application includes self-check and uchifuzume validation.

### Scope

This is a checkmate query over the currently implemented move rules. The project still lacks repetition/sennichite and perpetual-check handling, impasse/jishogi, declaration wins, resignation/adjudication protocol, and a complete move-playing CLI. The latest suite has not yet been reported as run on the user's local Mac.

## 2026-12-23 — Correct the rook/bishop orientation against the official board diagram

### Discovery and correction

A second cross-check was made while defining SFEN parsing for the USI protocol. The previous initial-position correction had fixed the outer-file placement but had the rook and bishop reversed between file indexes 1 and 7. The cause was confusing the displayed file labels (9 through 1, left to right) with the internal zero-based array index.

The Japanese Shogi Association's official initial-position diagram shows:
- Upper side (White in this internal representation): rook on 8筋 and bishop on 2筋.
- Lower side (Black): bishop on 8筋 and rook on 2筋.

The official diagram uses 9筋 on the left and 1筋 on the right:
https://www.shogi.or.jp/match/images/taikyoku_rules01.jpg

In this repository, file index 0 corresponds to 9筋 and file index 8 corresponds to 1筋. Therefore:
- Upper/White row 1: index 1 is ROOK; index 7 is BISHOP.
- Lower/Black row 7: index 1 is BISHOP; index 7 is ROOK.

This is also consistent with the standard SFEN start-position ranks `1r5b1` and `1B5R1`.

### Files changed

- `src/position.c`
- `tests/test.c`

### Exact correction

Swapped the rook/bishop values in the separate `white_hand_rank` and `black_hand_rank` arrays. Updated the exact-square assertions in `test_start_position` to reflect the official arrangement. The outermost second-rank squares remain empty.

### Impact on previous claims

The immediately preceding initial-position CI run passed its tests, but those tests asserted the same reversed arrangement and therefore did not independently establish that the placement matched standard Shogi. That prior claim is superseded by this correction. The expected initial pseudo-legal move count remains 30 because the rook and bishop exchange symmetric second-rank files without changing the count.

### Verification status

This correction has not yet run in CI. The next hosted workflow must pass before the official initial setup is treated as verified.

### CI verification for the corrected standard starting arrangement

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51243849474)

- Tested commit: `3255eb9b38bbb148bcbb351bec5807dacd59d058`
- Overall conclusion: `success`
- macOS build/test: success
- Ubuntu build/test: success
- Linux AddressSanitizer + UndefinedBehaviorSanitizer test/build: success

This run verifies the corrected official rook/bishop orientation assertions and the complete previously implemented rules test suite on all three jobs. It supersedes the earlier run whose tests had asserted the reversed placement. The local Mac has not yet run this corrected full suite.

## 2026-12-23 — Add SFEN parsing and USI move notation helpers

### Objective

Implement reusable notation functions for an interoperable Shogi engine interface. The project selected the core USI command flow rather than inventing a separate move notation. The selected scope is a documented subset; full USI timing, search, ponder, option, and arbitrary adjudication behavior is not being claimed.

### Files changed

- `src/notation.c` (new)
- `src/shogi.h`
- `tests/test.c`
- `Makefile`

### SFEN parsing

Added `position_from_sfen`, which parses the four SFEN fields:
- board ranks with piece letters and empty-run counts;
- side to move (`b` or `w`);
- hands, including piece counts and case-based ownership;
- positive move number (validated but not stored).

The parser supports promoted board pieces and rejects malformed ranks, invalid promotion encodings, invalid side markers, missing/duplicate kings, kings in hand, zero or overflowing hand counts, missing/extra fields, and invalid move numbers. It parses into a temporary position and only replaces the caller's position after the entire string validates.

The standard start-position SFEN is used as an exact oracle against `position_start`:
`lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1`.

### USI move notation

Added:
- `position_apply_usi_move` for board moves, promoted moves (trailing `+`), and drops such as `P*5e`;
- `format_usi_move`;
- `format_usi_drop`.

USI file numbers map to the repository's internal file index in reverse order; rank letters `a` through `i` map to rows 0 through 8. Parsed moves are applied through the existing legal board-move and legal-drop functions, so promotion, nifu, dead-rank restrictions, self-check, and uchifuzume remain enforced.

### Tests added

- Standard start SFEN must reproduce byte-for-byte the initialized start position.
- Parsing a promoted pawn and both sides' hand pieces.
- Both side-to-move markers.
- Malformed/short ranks, wrong side marker, invalid promotion, missing/duplicate kings, king in hand, invalid/overflow hand counts, invalid move number, and extra fields.
- Applying and formatting normal USI moves, promotion moves, and drops.
- Invalid notation must leave the position unchanged.

### Verification status

The new notation tests have not yet run in CI. The preceding corrected-start-position and checkmate suite passed on all three hosted runners.

## 2026-12-23 — Replace the board-only main loop with a core USI command loop

### Objective

Make the executable accept a standard starting position or an SFEN position, replay a sequence of legal USI moves, and return a legal action in USI notation.

### File changed

- `src/main.c`

### Commands implemented

- `usi`: returns engine name, author, and `usiok`.
- `isready`: returns `readyok`.
- `usinewgame`: resets the in-memory position to the standard start.
- `position startpos [moves ...]`: resets to the standard start and applies the supplied USI moves.
- `position sfen <board> <turn> <hands> <move-number> [moves ...]`: parses an SFEN position and applies the supplied moves.
- `go`: returns a legal move/drop as `bestmove <move>`, or `bestmove resign` if there is no legal action.
- `stop` and `ponderhit`: release a result held after `go infinite` or `go ponder`.
- `gameover`: clears a held response.
- `quit`: exits.
- `board`: retained as a local debugging extension.

### Move selection policy

The current executable chooses the first legal action in the generator's deterministic order. It checks board moves, non-promotion first and then promotion, followed by drops. This is a legal-move baseline, not an evaluation function or game-tree search. Time-control parameters are accepted but ignored because selection is immediate.

`go mate` returns `checkmate notimplemented`. No options are advertised. This is a deliberately limited USI core and is not a claim of full USI feature support.

### State safety

A position command is applied to a temporary `Position`; it replaces the active position only after the SFEN and every replayed move validate. Invalid positions are marked unusable, and the next `go` returns resignation rather than reusing a stale position.

### Verification status

The command loop has not yet been exercised in CI. Integration tests and an explicit supported-command document are the next steps.

## 2026-12-23 — Add USI command integration tests and protocol documentation

### Files changed

- `Makefile`
- `tests/protocol_test.sh` (new)
- `docs/usi-protocol.md` (new)

### Integration test coverage

The new shell-level integration test launches the actual `mini-shogi` executable with a scripted USI session. It checks:
- `usi` identification and `usiok`;
- `isready` and `readyok`;
- `position startpos` and `position startpos moves ...`;
- `position sfen` with a forced legal drop evasion;
- `position sfen` for a checkmated side and the `bestmove resign` response;
- invalid replayed move rejection and the invalid-position diagnostic;
- held `go infinite` response released by `stop`;
- normal bestmove coordinate syntax and exact deterministic drop output.

`make test` now builds the executable, runs the C unit tests, and runs the USI protocol integration script.

### Protocol contract

The new protocol document lists supported commands, notation, deterministic first-legal-action selection, and unsupported features. This is explicitly a USI core subset; no claim is made for search quality, time management, real ponder search, mate-search protocol, options, repetition, or complete tournament adjudication.

### Verification status

The integration script and latest Makefile change have not yet been run in CI. The next workflow run is the required verification.

### Follow-up: fix the USI position-command token stream

The first hosted run containing the new shell integration test passed all C unit tests but failed the protocol script. The command loop had already called `strtok` to identify the first token (`position`). The helper then attempted to restart tokenization from the same buffer, whose first delimiter had already been replaced with a null byte. It therefore could not read the remaining position fields and marked otherwise valid positions invalid.

Changed `read_position_command` to continue consuming the existing `strtok` token stream with `strtok(NULL, ...)`, rather than trying to tokenize the already modified buffer from its beginning. The SFEN parser itself uses a separate manual tokenizer and does not interfere with the command token stream.

The protocol shell test now prints the complete engine response when an expected line or response count is missing, making future integration failures diagnosable from CI logs.

The correction has not yet passed CI.

## 2026-12-23 — SFEN parsing and the USI core pass hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51244692322)

- Tested commit: `e4d461de034cf85e720db46919769f0174740b9b`
- Overall status: `completed`
- Overall conclusion: `success`

### Job results

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

The C unit tests, executable build, shell-level USI protocol integration test, and Linux AddressSanitizer/UndefinedBehaviorSanitizer checks completed successfully.

### Verified protocol behavior

The integration session verifies:
- engine identification (`usi`) and readiness (`isready`);
- loading the standard start and replaying normal USI moves;
- loading an SFEN position where the only legal evasion is a drop;
- returning a legal drop in USI notation;
- returning `bestmove resign` in a checkmate position;
- rejecting an invalid move sequence rather than reusing stale state;
- holding a result for `go infinite` until `stop`.

The SFEN unit tests also compare the standard SFEN start position byte-for-byte against `position_start`, parse promoted pieces and both sides' hands, and reject malformed input.

### Failure and correction retained in history

The first integration CI attempt passed all C unit tests but failed the shell protocol test because the command loop restarted `strtok` on a line whose first delimiter had already been replaced. The parser now continues the existing token stream. The shell test also prints the captured engine output when an expected response is missing. The corrected version passed all three jobs.

### Limitations

The executable returns the first legal action in deterministic generator order; it has no move evaluation or game-tree search. Clock values are ignored, and this is a USI core subset rather than full USI feature compatibility. Repetition, sennichite/perpetual-check handling, impasse, declaration wins, and full tournament adjudication remain unimplemented. The user has not yet reported running this newest version locally.

## 2026-12-23 — Remove C11 pedantic warnings in direction-array calls

### Discovery

The passing Linux sanitizer workflow still emitted `-Wpedantic` warnings at the calls that passed mutable local two-dimensional direction arrays to helper parameters declared as pointers to const two-dimensional arrays. Before C23, this pointer-to-array qualification conversion is not accepted cleanly by ISO C, even though the helper only reads the values.

### Change

File changed: `src/movegen.c`

Changed `step_moves` and `slide_moves` to accept a flat `const int *` direction array and index each pair as `directions[2 * i]` and `directions[2 * i + 1]`. Call sites now pass the address of the first scalar element.

No movement logic or direction values changed. The purpose is to retain const-correct read-only access while avoiding the C11 pedantic pointer-to-array qualifier warning.

### Verification status

The previous CI run passed but showed these warnings. This cleanup has not yet been compiled by CI.

### Follow-up: convert the remaining horse and dragon direction-array calls

The first CI compile after changing `slide_moves` to use a flat `const int *` found four remaining call sites in the horse and dragon cases that still passed two-dimensional array pointers. The compiler reported incompatible-pointer-type errors at the horse and dragon branches.

Updated those four calls to pass the address of the first scalar direction element, matching the revised helper signature. No movement direction values or piece rules changed.

The failed compile is retained in the CI history. This follow-up has not yet passed CI.

### C11 direction-array cleanup passes hosted CI

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51245125618)

- Tested commit: `022edf0584050f7b8af4ad23ed898d4a4b7896a9`
- Overall conclusion: `success`
- macOS build/test: success
- Ubuntu build/test: success
- Linux AddressSanitizer + UndefinedBehaviorSanitizer: success

For all three jobs, the C unit test executable printed `All tests passed.` and the USI integration script printed `USI protocol tests passed.`. The logs contained no compiler warning, compiler error, AddressSanitizer diagnostic, or UndefinedBehaviorSanitizer diagnostic.

This verifies the C11 flat direction-pointer refactor, including the corrected horse and dragon call sites, together with the existing engine and protocol tests. The workflow run completed against the commit listed above. A later documentation-only commit may have advanced `main`; the tested source tree is identified by this commit SHA.

## 2026-12-23 — Validate pseudo-legal generator input and output capacity

### Objective

Make the public move-generator API safe for null pointers, invalid side-to-move values, and missing/zero-capacity output buffers.

### Files changed

- `src/movegen.c`
- `src/shogi.h`
- `tests/test.c`

### Behavior change

`generate_pseudo_legal` now:
- returns `-1` for a null `Position *`;
- returns `-1` when `side_to_move` is not 0 or 1;
- treats a null output pointer or non-positive capacity as count-only mode;
- still returns the total pseudo-legal move count in count-only mode;
- never writes to the caller's buffer when capacity is zero/negative or output is null.

The header contract now documents the invalid-input result and count-only behavior. Move generation semantics for valid positions are unchanged.

### Tests added/extended

- null position returns -1;
- invalid side-to-move returns -1;
- null output pointer with positive capacity returns the correct count;
- zero and negative capacities return the correct count without overwriting a sentinel output element.

### Verification status

The previous full suite, including SFEN, USI integration, and the C11 warning cleanup, passed on macOS and Ubuntu and on the Linux ASan/UBSan job. These API-hardening tests have not yet run in CI.

### CI-discovered include dependency

The first CI compile after adding `NULL` checks failed on macOS because `src/movegen.c` did not include the standard header that defines `NULL`. Added an explicit `#include <stddef.h>` to `src/movegen.c`. This is a compile dependency correction only; the input-validation behavior is unchanged.

The first failed run is retained in workflow history. The corrected source has not yet passed CI.

### Follow-up: correct the count-only test's sentinel expectation

After the compile include was fixed, CI reached the new capacity test and exposed an incorrect test assertion. The test first called the generator with capacity 1, which correctly wrote a move into the sentinel slot, but then expected the original sentinel values to remain after a capacity-0 call.

Updated the test to save the values produced by the capacity-1 call and verify they remain unchanged after the capacity-0 call. It then resets the sentinel and verifies that null-output and negative-capacity count-only calls do not write to the provided slot.

This corrects the test expectation; the generator implementation is unchanged. The new test version has not yet passed CI.

### Move-generator input-hardening change passes hosted CI

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51245548508)

- Tested commit: `67d9bf66729c37465260b12d161c1bbe04a74ffb`
- Overall conclusion: `success`
- macOS build/test: success
- Ubuntu build/test: success
- Linux AddressSanitizer + UndefinedBehaviorSanitizer: success

All three job logs contain both:
- `All tests passed.`
- `USI protocol tests passed.`

No compiler warning, compiler error, AddressSanitizer diagnostic, or UndefinedBehaviorSanitizer diagnostic was present in the extracted build/test log lines.

The first attempt exposed two separate issues and both are preserved in this log: a missing `<stddef.h>` include for `NULL`, and a test that incorrectly expected a buffer's original sentinel to survive a prior capacity-1 write. The corrected implementation and corrected test are what passed this workflow.

## 2026-12-23 — Add a seeded multi-ply material-integrity test

### Objective

Exercise repeated legal move application over many plies and detect accidental piece loss, duplication, king removal, side-to-move errors, or invalid king states.

### File changed

- `tests/test.c`

### Test design

Added a fixed-seed linear-congruential generator for deterministic candidate ordering. Starting from the standard initial position, the test tries legal board moves in a reproducibly shuffled order, considers both promotion choices, and falls back to legal drops when no board move is available.

After every accepted action, the test verifies:
- side-to-move changed exactly once;
- both kings still exist exactly once;
- total piece inventory, counting promoted pieces as their base types and including both hands, remains equal to the standard initial inventory (18 pawns, four each of lance/knight/silver/gold, two bishops, two rooks);
- both king-check queries still return a valid result.

The test is capped at 256 plies and requires at least 24 successful plies. It is a deterministic state-integrity smoke test, not a complete game adjudication test; it does not establish repetition, perpetual-check, impasse, or winning strength.

### Verification status

This new multi-ply test has not yet run in CI. The preceding test suite, including API hardening and the USI executable integration script, passed on macOS, Ubuntu, and Linux sanitizers.

### Seeded multi-ply state-integrity test passes hosted CI

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51245759969)

- Tested commit: `90a635001316fc64a82cfbf0ee068adaa8606ce7`
- Overall conclusion: `success`
- macOS build/test: success
- Ubuntu build/test: success
- Linux AddressSanitizer + UndefinedBehaviorSanitizer: success

All three job logs contain `All tests passed.` and `USI protocol tests passed.`. The 256-ply-capped deterministic state-integrity test completed successfully on all runners; it passed its minimum 24-ply requirement and maintained the expected total material inventory and exactly one king per side after each action.

No compiler warning/error or sanitizer diagnostic appeared in the extracted log lines.

This test is a multi-ply state-integrity exercise. It does not constitute verification of a complete game, draw/repetition adjudication, or playing strength.

### Playout coverage instrumentation

Added one test-output line reporting the actual deterministic playout length, captures, promotions, and drops. This makes it possible to distinguish merely having the corresponding code paths from the fixed-seed test actually traversing them. The next CI logs will establish the counts; no particular count is claimed yet.

### Follow-up: ensure the seeded playout really exercises drops

The first instrumented playout completed 256 plies with 27 captures and 7 promotions, but made 0 drops. The previous policy tried drops only after exhausting all board moves, so the path did not exercise drop application during an ordinary position.

Changed the test-only action chooser to prioritize a legal drop on a deterministic one-in-four selection when drops are available, then fall back to board moves. It still tries drops at the end if no board move succeeds. Added explicit assertions that the playout performs at least one capture, at least one promotion, and at least one drop, in addition to the 24-ply minimum.

This changes only the test action-selection policy, not the engine's move-selection policy or rules. The updated seed/path must pass hosted CI before coverage is claimed.


## 2026-12-23 — Add a dynamic fourfold-repetition history module

### Objective

Begin implementing the remaining game-history rules required for complete Shogi play. A position must be considered identical only when its board, both players' hands, and side to move all match. The history must also distinguish an ordinary fourfold repetition from a perpetual-check repetition.

### Rule reference and design

The rule basis is the Japan Shogi Association's Match Rules, Article 8:
- an identical position consists of board arrangement, both hands, and side to move;
- four occurrences establish repetition;
- if one side gave check on every one of its moves in the repetition sequence, that side loses.

Reference: https://www.shogi.or.jp/match/taikyoku_rules/

Added a dynamic history structure. Each entry stores a complete `Position` and a flag indicating whether the move leading to that position gave check. The initial entry's check flag is ignored. Position identity compares all board squares, all hand counts, and side to move; it does not compare the SFEN move number.

The detector examines the four most recent occurrences of the current position and evaluates every move in the interval between the oldest of those four occurrences and the current entry.

### Files changed

- `src/shogi.h`: added `HistoryEntry`, `GameHistory`, result constants, and lifecycle/append/query declarations.
- `src/history.c`: implemented dynamic allocation, position equality, append validation, fourfold repetition detection, and perpetual-check classification.
- `tests/history_test.c`: added dedicated history tests.
- `Makefile`: compiles the history module and runs the new test executable as part of `make test).
- `docs/repetition.md`: documented the rule basis, API data model, result codes, and integration boundary.
- `docs/record-definition.md`: corrected the stale protocol paragraph to state that the project has selected the documented USI core subset, and recorded the repetition module's current status.

### Test cases added

- ordinary fourfold repetition returns `HISTORY_DRAW`;
- continuous checking by Black returns `HISTORY_BLACK_LOSES`;
- continuous checking by White returns `HISTORY_WHITE_LOSES`;
- an intermittent checking sequence remains an ordinary repetition draw;
- both sides continuously checking is returned as a distinct unresolved result rather than assigning a winner without a rule interpretation;
- board, hand, and side-to-move are all part of position identity;
- dynamic storage grows beyond its initial capacity;
- null inputs and invalid check flags are rejected;
- destruction releases the allocated history and resets its fields.

### Important integration boundary

This commit adds a detection primitive only. It is not yet connected to USI move replay or game termination. The caller must append the initial position and every resulting position, calculate whether each move gave check, and stop the game when a result is reached. The USI response for a repetition draw and a perpetual-check loss still needs a protocol-level decision. The unusual case in which both players give check on every move is surfaced as `HISTORY_BOTH_PERPETUAL_CHECK` and is intentionally not adjudicated automatically.

### Verification status

The GitHub Actions workflow has not yet been confirmed for this new module. A local clone/test attempt in the assistant's execution container could not reach GitHub because DNS/network access was unavailable; therefore no local compile or test result is claimed. The next verification step is to inspect the hosted workflow result and fix any compiler or test failures before integrating the history API into `main.c`.


### First hosted run: correct the intermittent-check test fixture

The first workflow run for the history module was run 109:
https://github.com/yh192168/MINI-SHOGI/actions/runs/51246189346

The C engine tests and executable compilation passed on both macOS and Ubuntu, and the existing seeded playout still reported 227 plies, 24 captures, 4 promotions, and 19 drops. The new history test then failed in `test_intermittent_check_is_draw` on all three jobs.

The failure was in the test fixture, not the history detector. The fixture originally omitted one Black checking move but still marked every White move as check. Under the implemented rule, White therefore correctly qualified as the perpetual checker, so expecting an ordinary draw was wrong.

Corrected the fixture so that each side misses at least one check during the interval. This now represents a repetition in which neither side checked on every one of its moves. The correction is commit `8c7a21e3951d2991e240d5013ca4f8a883c376e0`.

The corrected test has not yet been confirmed by a hosted workflow. Do not treat the history module as passing until the next CI run succeeds on macOS, Ubuntu, and Linux sanitizers.


### Repetition history module passes hosted CI

The corrected test fixture passed GitHub Actions run 113:
https://github.com/yh192168/MINI-SHOGI/actions/runs/51246271396

Tested commit: `8c7a21e3951d2991e240d5013ca4f8a883c376e0`

All three jobs succeeded:
- `build-and-test (macos-latest)`: success;
- `build-and-test (ubuntu-latest)`: success;
- `linux-sanitizers`: success.

The macOS job output confirms:
- seeded playout: 227 plies, 24 captures, 4 promotions, 19 drops;
- `All tests passed.`;
- `History tests passed.`;
- `USI protocol tests passed.`.

The sanitizer job completed both its test and build steps successfully. This verifies the dynamic history module's unit tests and its C11 compilation under the configured CI matrix. It does not yet verify integration with USI replay or actual game termination.

## 2026-12-23 — Integrate fourfold repetition history into USI position replay

### Objective

Connect the dynamic history module to the executable so a complete `position startpos moves ...` or `position sfen ... moves ...` transcript reconstructs repetition and perpetual-check results.

### Files changed

- `src/main.c`
- `tests/protocol_test.sh`
- `docs/usi-protocol.md`
- `docs/repetition.md`

### Implementation

`read_position_command` now builds a temporary `GameHistory` alongside the temporary `Position`:
1. It pushes the initial startpos/SFEN position with the initial check flag ignored.
2. It applies each USI move using the existing legal move/drop functions.
3. After each move, it checks whether the new side to move is in check. This value records whether the move just played gave check.
4. It appends the resulting position and check flag to the history.
5. It queries `game_history_result` after each append.
6. It commits the new position and history only when the entire command is valid.

If a repetition result is reached, any further move token in the same position transcript is rejected. If parsing fails, the active history is cleared and the active position is marked invalid; the engine does not retain a stale, apparently valid game record. Dynamic history memory is destroyed on `usinewgame` and process exit.

### Debug result command

Added the local diagnostic extension `result`:
- `game result ongoing`;
- `game result repetition-draw`;
- `game result black-loses-perpetual-check`;
- `game result white-loses-perpetual-check`;
- `game result unresolved-both-perpetual-check`;
- checkmate/no-legal-move/invalid diagnostics.

This command is explicitly documented as a debug extension, not a standard USI command. The engine does not emit a non-standard `bestmove draw`. A USI GUI is expected to maintain/adjudicate the game record and notify the engine with `gameover` when a terminal game result is reached.

### Protocol tests

Extended the shell-level USI integration test with a legal two-king SFEN transcript that repeats its exact position four times. The script queries `result` after a normal two-ply opening (expected `ongoing`) and after the repeated king cycle (expected `repetition-draw`).

### Verification status

These changes have not yet run in CI. The standalone history unit tests passed in the previous successful run, but that did not verify the new integration to `main.c`.

### Integration review: correct history ownership cleanup

A post-edit review found an incorrect cleanup call in the new `read_position_command` failure path: it attempted to destroy `&history` (the address of the history pointer parameter) instead of only destroying the temporary `next_history`. This would pass an incompatible pointer to `game_history_destroy` and could corrupt memory.

Removed that invalid call. The active history is owned by `main`; it is cleared by the caller when a position command fails. Added `game_history_destroy(&history)` at the actual end of `main` so the active history allocation is released on process exit.

This was found by source review before CI verification. The corrected integration has not yet passed CI.

### CI-discovered checkmate API call correction

The first CI run for USI history integration failed to compile on all three jobs because `print_game_result` called `position_is_checkmate(position, position->side_to_move)`, while the established API accepts only the position pointer and reads its side-to-move internally.

Corrected the call to `position_is_checkmate(position)`. No checkmate implementation or history semantics changed. The failed workflow logs are retained; the corrected integration has not yet passed CI.


## 2026-12-23 — User macOS verification of current build

The user first ran the build commands from the home directory, where Git and Make correctly reported that no repository or Makefile was present. The user then changed to `~/MINI-SHOGI`, pulled the latest changes, and ran:

```sh
git pull
make clean
make test
make
```

The reported macOS output confirms:
- main executable compiled with `-std=c11 -O2 -Wall -Wextra -Wpedantic`;
- seeded playout: 227 plies, 24 captures, 4 promotions, 19 drops;
- `All tests passed.`;
- `History tests passed.`;
- `USI protocol tests passed.`;
- final `make`: `Nothing to be done for 'all'.`

This is a successful user-reported local build and test run. The initial home-directory errors were unrelated to source code.


## 2026-12-23 — Synchronize repetition documentation with USI integration

### Review finding

A source/documentation consistency review after the user's successful macOS run found that `docs/repetition.md` still described the history module as not connected to USI replay. That statement had become stale: `src/main.c` already constructs history while replaying `position startpos ... moves` and `position sfen ... moves`, detects check after each applied move, and exposes the result through the local diagnostic `result` command.

### Change

Rewrote `docs/repetition.md` to describe the current integration:
- history begins with the loaded startpos/SFEN position;
- each successfully applied move is followed by a check test and history append;
- repetition is queried after each append;
- the position and history are committed only after the full command is valid;
- move tokens after a repetition result in the same transcript are rejected;
- the GUI remains responsible for game adjudication and `gameover`.

The documentation retains the explicit limitation that both-sides-perpetual-check is surfaced as unresolved and that impasse and entering-king declaration are not implemented.

### Verification

This was a documentation-only correction. No source or test behavior changed. The preceding user-reported macOS run passed the unit, history, and USI protocol tests. The documentation correction itself has not required a new compilation.
## 2026-12-23 — USI replay history integration passes hosted CI

### Objective

Verify the integration that reconstructs fourfold-repetition and perpetual-check history while replaying a USI `position ... moves` command.

### Tested workflow

GitHub Actions run: [C11 build and test #115](https://github.com/yh192168/MINI-SHOGI/actions/runs/51246866753)

- Tested commit: `0e0c68b83107f9ac927368631641f96e08cb9cda`
- Overall status: `completed`
- Overall conclusion: `success`

All three hosted jobs passed:

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

Each job log reported `All tests passed.`, `History tests passed.`, and `USI protocol tests passed.` The Linux sanitizer job ran with AddressSanitizer and UndefinedBehaviorSanitizer enabled. The extracted logs contained no compiler warning/error or sanitizer diagnostic.

### Multi-ply state-integrity result

The deterministic seeded playout produced the same result on all three runners:

```text
Seeded playout: 227 plies, 24 captures, 4 promotions, 19 drops.
```

This test exercises repeated state transitions while checking total material inventory, exactly one king per side, and side-to-move alternation. It is not a full-game adjudication or playing-strength test.

### USI history integration verified

The shell-level protocol test loads an SFEN position with a legal king-move cycle that returns to the exact same board, hands, and side-to-move state four times. The debug `result` command reports `game result repetition-draw`. A normal opening transcript is also queried and expected to report `game result ongoing`.

During replay, the engine creates a fresh history for the loaded startpos/SFEN, applies each move through the existing legal board-move/drop validation, records whether the move gave check by checking the new side to move, appends each resulting position and queries the history result, rejects further tokens in the same position command after a repetition result, and commits the new position/history only if the supplied transcript is valid.

### Failure and correction history

The first history-integration CI run failed to compile because `print_game_result` called `position_is_checkmate` with two arguments, while its established API accepts one `Position *`. The call was corrected to `position_is_checkmate(position)`. The corrected commit passed all three hosted jobs.

A source review also caught and corrected a history ownership cleanup mistake before the passing run: the helper destroys only its temporary history on failure, while `main` destroys the active history on process exit.

### Verification boundaries

This run verifies ordinary fourfold repetition detection through USI replay and the standalone history tests for a single side's perpetual-check classification. The USI shell integration transcript currently tests the ordinary repetition-draw case, not a complete legal perpetual-check cycle. The both-sides-perpetual-check outcome remains explicitly unresolved.

The `result` command is a local diagnostic extension, not standard USI. A GUI remains responsible for game adjudication and should stop the game and send `gameover` when a repetition result is reached. Impasse/jishogi, entering-king declarations, and tournament adjudication are not implemented.

### User local verification

A separate user-reported Mac run is recorded in the preceding entry. The hosted run above independently verifies the integrated source on GitHub's macOS and Ubuntu runners and on Linux sanitizers.

## 2026-12-23 — Add a legal USI perpetual-check replay integration test

### Objective

Extend the protocol integration suite beyond ordinary fourfold repetition and verify that the USI replay layer records checking moves correctly and identifies a single side that perpetually checks.

### File changed

- `tests/protocol_test.sh`

### Test position and move cycle

Added a minimal SFEN position with:
- White king on 5a;
- Black rook on 4b;
- Black king on 9i;
- Black to move.

The test replays this four-ply cycle three times:

```text
4b5b 5a4a 5b4b 4a5a
```

Black's rook move gives check on every Black turn; White's king moves between two adjacent safe escape squares. The four-ply sequence returns to the exact same board, hand material, and side to move. After the initial position plus three repetitions, the replay should classify the result as `HISTORY_BLACK_LOSES`.

The script now requires the debug output:
`game result black-loses-perpetual-check`.

### Verification status

This new real-move-sequence integration test has not yet run in CI. The prior CI run verified ordinary repetition-draw replay and the standalone history tests, but did not exercise a legal perpetual-check transcript through USI.

## 2026-12-23 — Legal perpetual-check replay test passes hosted CI

### Workflow result

GitHub Actions run: [C11 build and test #119](https://github.com/yh192168/MINI-SHOGI/actions/runs/51247248145)

- Tested source/test commit: `36e13055603349192893a70a81f73255c0922b04`
- Overall status: `completed`
- Overall conclusion: `success`

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

All three job logs reported:
- `All tests passed.`
- `History tests passed.`
- `USI protocol tests passed.`

The Linux sanitizer job ran with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

### New real-move perpetual-check test

The protocol shell test now begins from SFEN:

```text
4k4/5R3/9/9/9/9/9/9/K8 b - 1
```

It replays the legal four-ply cycle three times:

```text
4b5b 5a4a 5b4b 4a5a
```

Black's rook gives check on every Black turn. White's king moves between safe adjacent squares. After three repetitions, the same board, both hands, and side to move have occurred four times. The USI history reconstruction reports:

```text
game result black-loses-perpetual-check
```

This verifies the check flag recorded after actual legal moves, not only the history module's standalone synthetic unit-test data.

### Combined deterministic playout result

All three CI runners reported:

```text
Seeded playout: 227 plies, 24 captures, 4 promotions, 19 drops.
```

All three also passed the normal fourfold-repetition draw transcript and the perpetual-check loss transcript.

### Scope and remaining limitations

The USI replay layer now has integration tests for both an ordinary fourfold-repetition draw and a legal single-side perpetual-check loss. The standalone history suite also tests the White-perpetual-check and both-sides-perpetual-check result codes.

The both-sides-perpetual-check rule outcome remains intentionally unresolved rather than assigning an unsupported winner. The debug `result` command is not a standard USI command; the GUI remains responsible for official game adjudication and should send `gameover` when a terminal game result is reached. Impasse/jishogi, entering-king declaration, full tournament adjudication, full USI feature compatibility, and move-search/playing strength remain incomplete.

### Verification distinction

This was a hosted GitHub Actions result. It is separate from the user-reported local Mac test entry already present above. No claim is made that the assistant's local container cloned and built the repository.

## 2026-12-23 — Make Position equality tests independent of struct padding

### Discovery

A recent concurrent change added a 32-bit SFEN move number to `Position`. Because the structure now contains a 32-bit member after the one-byte side-to-move field, the compiler may insert padding bytes before that member. Comparing the complete `Position` object with `memcmp` is therefore not a portable semantic equality test: C does not require padding bytes to have a stable value after structure initialization or assignment.

### Change

File changed: `tests/test.c`

Added `positions_equal`, which compares only the meaningful position fields:
- all 81 board squares;
- both hands;
- side to move;
- SFEN move number.

Replaced all whole-`Position` `memcmp` assertions with this helper, including the start-position SFEN equivalence test and no-mutation assertions. The helper still uses `memcmp` on the byte arrays, where every byte is actual array data and there is no internal structure padding in the comparison range.

No engine behavior changes. This prevents compiler/platform padding differences from creating false test failures or hiding actual state changes.

### Verification status

The current source tree including move-number support passed the newer CI run #122 on macOS, Ubuntu, and Linux sanitizers. The test portability cleanup has not yet run in CI.

## 2026-12-23 — Harden rule tests for move-number padding and both-side declaration symmetry

### Background

The move-number and entering-king/impasse APIs were added in a concurrent repository update and are now included in the standard test target. The Japanese Shogi Association's published rules specify that entering-king declaration requires:
- the declaring king in the opponent's three-rank camp;
- at least ten other declaring-side pieces in that camp;
- the declaring king not in check;
- 31 or more points for a win, or 24–30 points for a replay; fewer than 24 points loses.

The same official rules state that the 500th move leads to impasse; if check is still present at that moment, the game continues until the continuous check ends. Sources:
- https://www.shogi.or.jp/match/taikyoku_rules/
- https://www.shogi.or.jp/match/taikyoku_rules/taikyoku_rules.pdf

### Files changed

- `tests/rules_test.c`

### Changes

1. Added a mirrored White-side entering-king position and verified the same point thresholds (31 => win, 24–30 => replay, below 24 => loss).
2. Added White-side rejection cases for a king outside the opponent camp and move number 501.
3. Replaced whole-`Position` `memcmp` comparisons in the move-number overflow tests with a semantic field comparator. The 32-bit move number can introduce structure padding, so the comparison now checks board bytes, hand bytes, side-to-move, and move number individually.

### Verification status

The preceding run #124 passed all three CI jobs with the move-number, entering-king, and impasse tests. The mirrored White-side tests and padding-safe comparison have not yet run in CI.

### CI-discovered test registration error and correction

The first CI run for the new White-side declaration tests failed to compile. The registration call had been added to `main`, and `white_declaration_position` had been added, but the actual `test_entering_king_declaration_for_white` function body was accidentally omitted from the file. The compiler consequently reported an implicit function declaration and an unused helper warning.

Added the missing test function body before `main`. It asserts White-side win/replay/loss point thresholds, a king outside the enemy camp, and the 501st move limit. No engine source code changed.

The original failed run remains in Actions history. The corrected tests have not yet passed CI.

### CI-discovered invalid synthetic history test sequence

The next CI run failed in `test_position_identity_ignores_move_number`. The test had been simplified to push the exact same position four times consecutively. Although this proved that the equality function ignored move_number, it did not represent a possible move-history sequence: all four entries had Black to move, so the interval contained no White move. The history classifier correctly returned an invalid-history result instead of a repetition draw.

Restored a 13-entry synthetic cycle with alternating side-to-move values and distinct intermediate positions. The exact same board, hands, and side-to-move occur at plies 0, 4, 8, and 12, while the SFEN move number is different in every entry. This preserves the intended assertion (move number is excluded from position identity) while ensuring both players have moves in the repetition interval.

The failed run is #128 (GitHub Actions run 51248268269). The corrected history test has not yet passed CI.

### Follow-up: remove duplicate history-test helper definition

The next CI compile exposed a test-source edit error: `position_at_ply` already existed near the top of `tests/history_test.c`, and the repair inserted a second definition instead of updating the original. The compiler correctly reported a redefinition in all three CI jobs.

Updated the original helper to assign a distinct increasing `move_number` to each synthetic history entry and removed the duplicate helper. The 13-entry alternating-side cycle remains, with identical positions at plies 0, 4, 8, and 12. The test checks that no repetition is declared before the fourth occurrence and then expects an ordinary draw.

This is a test-only source correction; `src/history.c` remains unchanged. The corrected suite has not yet passed CI.

## 2026-12-23 — Move-number identity and mirrored declaration tests pass hosted CI

### Workflow run

GitHub Actions run: [C11 build and test](https://github.com/yh192168/MINI-SHOGI/actions/runs/51248658549)

- Tested commit: `bd6f2f4947a509d87ac1e2c283be49274f6d58b6`
- Overall status: `completed`
- Overall conclusion: `success`

All three jobs passed:

| Job | Result |
|---|---|
| `build-and-test (macos-latest)` | Success |
| `build-and-test (ubuntu-latest)` | Success |
| `linux-sanitizers` | Success |

Each job log reported:
- `All tests passed.`
- `History tests passed.`
- `Rule tests passed.`
- `USI protocol tests passed.`

The Linux job used AddressSanitizer and UndefinedBehaviorSanitizer. No warning, compiler error, or sanitizer diagnostic was found in the extracted test logs.

### Test coverage added in this change

- White-side entering-king declaration now has explicit win (31+ points), replay (24–30 points), loss (<24 points), king-outside-camp, and post-500-move cases.
- The move-number identity test now uses a 13-entry alternating-side synthetic history. The exact same board, hands, and side to move occur at plies 0, 4, 8, and 12, while the SFEN move number differs. This avoids the invalid earlier fixture in which four consecutive entries all had Black to move.
- The original `position_at_ply` helper is reused and assigns the move number; no duplicate helper remains.

### Failure history and final correction

The earlier attempts are preserved:
1. The first mirrored declaration test edit registered the function without adding its body.
2. The next attempt repaired the body but introduced a second definition of the pre-existing `position_at_ply` helper.
3. The final edit updated the original helper and removed the duplicate definition.

Run #129 above verifies the corrected source and tests on macOS, Ubuntu, and Linux sanitizers. This is hosted CI verification; it is not a claim that the assistant's local container cloned or built the repository.


## 2026-12-23 — Implement move-count, entering-king declaration, and 500-move impasse support

### Objective

Add the move-count state required by the Japan Shogi Association's published entering-king and 500-move impasse procedures. Preserve that value when loading SFEN, increment it after every successful board move or drop, and add tests for both sides and the key declaration thresholds.

### Rule source and interpretation

Reviewed the Japan Shogi Association's published Match Rules, including the 2025-10-01 revision linked from Article 9:
https://www.shogi.or.jp/match/taikyoku_rules/

The declaration conditions implemented are:
- the declaring side is to move;
- its king is in the opponent's camp (the opponent's three ranks);
- at least 10 other pieces belonging to that side are in that camp;
- the declaring king is not in check;
- count the declaring side's pieces in that camp other than the king, plus its hand;
- rook, bishop, horse, and dragon count as five points; every other non-king piece counts as one;
- at 31 points or more the declaration wins; at 24–30 points it is a replay; below 24 or failure of another condition it loses;
- declaration is available only before 500 moves have been completed.

The move number in SFEN starts at 1, so after 500 plies the next move number is 501. The impasse query therefore becomes due when `move_number > 500`, unless the side to move is still in check. When a checking sequence ends, the impasse result is a replay and does not use the points.

A source review corrected an over-restrictive initial condition: Article 9 requires that the declaring player's own king is not in check; it does not separately add a “the opponent's king is not in check” condition. The implementation still checks that both kings exist exactly once, but only the declaring king's check status is used as a declaration condition.

### Files changed

- `src/shogi.h`: added the 32-bit SFEN move number and entering-king declaration result/API declarations.
- `src/position.c`: initialize move number to 1; increment it atomically after a successful board move or drop; reject increment overflow; implement point/camp/check declaration evaluation; implement the 500-move impasse query and check-delay behavior.
- `src/notation.c`: parse a positive 32-bit SFEN move number, preserve it in the position, reject zero and overflow, and use zero initialization for the extended structure.
- `src/main.c`: extend the local debug `result` command for impasse and add debug-only `declare` output.
- `tests/rules_test.c`: added SFEN number, increments, overflow atomicity, point thresholds, camp-count, king-zone, check, White-side orientation, promoted major-piece values, and delayed-impasse tests.
- `tests/history_test.c`: verify that SFEN move number is not part of repetition identity.
- `tests/test.c`: replace whole-structure `memcmp` with semantic field comparison because the extended structure may contain padding bytes.
- `Makefile`: compile and run the rule suite as part of `make test`.
- `docs/game-ending-rules.md`, `docs/repetition.md`, `docs/usi-protocol.md`, `docs/record-definition.md`, and `README.md`: record the new behavior and remaining rule limits.

### Verification, failures, and corrections

Several CI-discovered test defects were repaired before the final successful run:
1. Adding `move_number` made a previous SFEN initializer incomplete and made whole-`Position` `memcmp` checks non-portable due to padding. The SFEN parser now uses `Position next = {0}`; tests compare board bytes, hand bytes, side to move, and move number individually.
2. One White-side declaration test was registered before its body had been added. The missing test body was added.
3. The repetition-identity test initially supplied four consecutive positions all with Black to move. That was not a valid alternating history and the history API correctly rejected it. The fixture now uses a 13-entry alternating-side cycle, with the same board/hands/side at plies 0, 4, 8, and 12 and a different move number at each entry.
4. An initial repair accidentally duplicated the existing `position_at_ply` helper. The original helper was updated instead and the duplicate was removed.

GitHub Actions run #169, commit `fa8663dc13d304e21a0a5525eb7eb4019e3a97eb`, passed all three jobs:
- macOS build/test;
- Ubuntu build/test;
- Linux AddressSanitizer/UndefinedBehaviorSanitizer.

The logs report `All tests passed.`, `History tests passed.`, `Rule tests passed.`, and `USI protocol tests passed.`. The fixed-seed playout still reports 227 plies, 24 captures, 4 promotions, and 19 drops.

A later review removed the unnecessary “opponent king must not be in check” declaration restriction while retaining validation of both kings. The current full test matrix also passed after this correction.

## 2026-12-23 — Add a minimal release profile and reproducible executable-size benchmark

### Objective

Move from a correctness-first reference build toward a small record candidate without altering the tested USI engine path. Measure the same source on Linux and macOS with reproducible compiler/linker profiles, and test every candidate before reporting its size.

### Release-only diagnostic removal

File changed: `src/main.c`.

Added compile-time define `MINI_SHOGI_TINY`. When enabled, it excludes only the terminal diagnostic commands and their presentation functions:
- `board`;
- `result`;
- `declare`.

The USI command path, move legality, SFEN replay, history reconstruction, and move-selection implementation remain compiled. This is a size-oriented release profile; it is not a claim that the engine has become stronger or that tournament adjudication is complete.

Added `tests/release_test.sh`, which sends `usi`, `isready`, `position startpos`, and `go`; it requires the USI identification/readiness responses and exactly one syntactically valid `bestmove`. It also sends the debug command names and confirms the tiny build does not emit diagnostic output.

### Benchmark tooling

Files added or changed:
- `bench/measure-size.sh`: compiles several candidate profiles from the same five C source files with `-DNDEBUG -DMINI_SHOGI_TINY`; tests each unstripped and stripped candidate; reports bytes, compiler/version, OS, architecture, executable format, SHA-256, and dynamic system-library dependencies.
- `Makefile`: added `make size`.
- `.github/workflows/ci.yml`: added a `size-report` job for `ubuntu-latest` and `macos-latest`. Each runner first executes `make test`, then builds/tests size profiles and uploads the candidate files/report as a workflow artifact.
- `docs/size-measurement.md`: documents the procedure, flags, initial measurements, and dependency boundary.
- `README.md` and `docs/record-definition.md`: link the benchmark methodology and report.

Linux uses ELF section garbage collection and `strip --strip-all`; macOS uses Mach-O dead stripping and `strip -S -x`. Compiler profiles include `-O2`, `-Os`, Clang `-Oz`, and supported LTO variants. Additional profiles test hidden symbol visibility and constant merging. The reported metric is the executable file length only; dynamic system libraries are separately disclosed and are not silently counted as part of the executable.

### First size run

GitHub Actions run #176, tested commit `bd2d4a77ac390ed49feb9842db0074024492e386`, completed successfully on:
- Ubuntu build/test;
- macOS build/test;
- Linux sanitizers;
- Ubuntu size report;
- macOS size report.

Initial best stripped measurements:
- Linux x86-64, GCC 15.2.0, `-Os` + section GC: 22,648 bytes.
- macOS arm64, Apple Clang 21.0.0, `-Oz -flto` + dead strip: 34,408 bytes.

GitHub Actions run #177, tested commit `9330d848905040107693dcfae4e4c55716a76786`, completed successfully on the same five jobs after adding tighter profiles, SHA-256, and dependency reporting.

Best stripped measurements in run #177:
- Linux x86-64, GCC 15.2.0: 22,648 bytes (`-Os` + function/data sections + linker GC). Hidden-visibility and LTO variations did not reduce this figure.
- macOS arm64, Apple Clang 21.0.0: 34,384 bytes (`-Os` + function/data sections + `-fno-ident` + hidden visibility + constant merging + dead strip). This is 24 bytes smaller than the first macOS profile.

The run #177 report identifies the runtime dependencies as `libc.so.6` on the Ubuntu runner and `/usr/lib/libSystem.B.dylib` on the macOS runner. Candidate SHA-256 values are recorded in `docs/size-measurement.md`. The two size-report artifacts were uploaded by Actions as `mini-shogi-size-ubuntu-latest` and `mini-shogi-size-macos-latest`.

### Current status and limits

The benchmark is reproducible for the tested runner/compiler combinations, and each size candidate passes the release protocol smoke test. These are engineering measurements, not Guinness-certified measurements. The GWR title remains only a proposal; a related chess-program title already exists, so title eligibility and distinctness must be decided by Guinness.

The code is still a first-legal-action baseline, not a strong engine. Full tournament-rule adjudication, agreement-based earlier impasse, tournament-specific 27-point variants, complete USI compatibility, and the both-sides-perpetual-check edge case remain open. Further byte reduction must preserve the tested standard-Shogi behavior and keep runtime dependencies explicit.

## 2026-12-23 — Restrict the 500-move impasse boundary to entering-king positions

### Rule review

The Japanese Shogi Association's Article 9 places the 500-move impasse provision in the context of entering-king or mutual-entering-king positions where neither side has a mating prospect. The previous detector checked only the move number and whether the side to move remained in check. It could therefore mark an ordinary non-entering-king position as an impasse.

Official source: https://www.shogi.or.jp/match/taikyoku_rules/

### Changes

- `src/position.c`: `position_impasse_due` now validates that both kings exist exactly once, rejects impossible positions where the non-moving side is in check, requires at least one king to be in the opponent's three-rank camp, requires the SFEN move number to be greater than 500, and waits until the side to move is no longer in check.
- `src/shogi.h`: documents the mechanical boundary and explicitly states that the caller must separately establish the Article 9 condition that neither side has a mating prospect.
- `src/main.c`: renames the debug result from `impasse-replay` to `impasse-candidate`; the program must not present an unverified practical adjudication condition as a final tournament result.
- `tests/rules_test.c`: adds checks that a normal starting position at move number 501 is not an impasse candidate, either Black- or White-entering-king positions can meet the mechanical boundary, and a missing king is rejected.
- `tests/protocol_test.sh`, `docs/usi-protocol.md`, and `docs/record-definition.md`: align tests and documentation with the candidate-only status.

### Verification status

The preceding run #129 passed all four suites on macOS, Ubuntu, and Linux sanitizers. The entering-king precondition and candidate-result change have not yet run in CI.


## 2026-12-23 — Add and measure a standard-start-only executable profile

### Objective

Test whether the program can become smaller when the only supported game origin is the standard Shogi starting position. This is a separate reduced-input profile; it must not replace or be confused with the full-SFEN reference engine.

### Source and test changes

- `src/main.c`: added compile-time flag `MINI_SHOGI_STARTPOS_ONLY`. When enabled, the `position` command accepts `startpos` and its move list, but compiles out the arbitrary `sfen` loading branch. The standard board setup, legal move replay, repetition history, and `bestmove` path remain.
- `tests/startpos_only_test.sh`: added a separate integration test that starts from the standard setup, replays Black's `7g7f` and White's `3c3d`, requests a legal response, resets to the standard starting position, and requests another legal response.
- `bench/measure-size.sh`: added `build_startpos_only_profile`, which compiles the reduced-scope candidate, checks both the normal tiny-release protocol smoke test and the new move-replay test, strips a copy, and repeats both tests against the stripped file. The reduced candidate is printed as `REDUCED_SCOPE_PROFILE` and is excluded from the full-SFEN `SMALLEST_TESTED_PROFILE` calculation.
- `docs/size-measurement.md`, `README.md`, and `docs/record-definition.md`: document the alternate scope and label its measurements separately.

### CI issue and correction: Mach-O UUID

The first macOS attempt failed because the benchmark passed `-Wl,-no_uuid` to the Mach-O linker. The resulting executable lacked the `LC_UUID` load command, and macOS `dyld` refused to launch it. This flag is not an acceptable size optimization for a runnable candidate.

Corrected the platform flags:
- Linux ELF builds may use `-Wl,--build-id=none`.
- macOS Mach-O builds retain their required UUID load command. They continue to use `-Wl,-dead_strip` and `strip -S -x`.
- The macOS unwind-table experiment no longer removes the UUID.
- The benchmark now stores separate test logs for the reduced-scope executable, so a later failure reports which smoke test failed.

The rejected `-no_uuid` profile is not counted as a valid size result.

### Run #210 verification

GitHub Actions run #210:
https://github.com/yh192168/MINI-SHOGI/actions/runs/51250905470

All five jobs completed successfully:
- `build-and-test (ubuntu-latest)`;
- `build-and-test (macos-latest)`;
- `linux-sanitizers`;
- `size-report (ubuntu-latest)`;
- `size-report (macos-latest)`.

The full reference-engine suites passed on both platforms. The Linux sanitizer suite passed. Both stripped and unstripped versions of the reduced-scope profile passed the release and standard-start move-replay tests on each platform.

### Verified measurements from run #210

**Full-SFEN scope (the current general-purpose reference candidate):**
- Linux x86-64, GCC 15.2.0, `-Os -flto`, section garbage collection, hidden visibility, constant merging, and `--build-id=none`: 22,568 stripped bytes; SHA-256 `2efa77d55230bbf705fb720cd0e333635f424a87f37b18940dc5391b38d21ed3`.
- macOS arm64, Apple Clang 21.0.0, `-Os`, section garbage collection, hidden visibility, constant merging, and Mach-O dead stripping: 34,384 stripped bytes; SHA-256 `8f7f2646cc92e823615d228994a4bdf55a373c289a59a8c889d5da79b58fb641`.

**Standard-start-only reduced-input scope:**
- Linux x86-64, GCC 15.2.0, `StartposOnly-Os`: 18,472 stripped bytes; SHA-256 `0fe1d89966ef9fbefdf6a5ea003c1ca1ee209e92ae74751696363285b6111675`.
- macOS arm64, Apple Clang 21.0.0, `StartposOnly-Oz`: 34,224 stripped bytes; SHA-256 `c5a1b7f07d66ab7fd25657da385aa8f6af043e91bdd0a5a157cc231b418a459f`.

The Linux reduced-input profile is 4,096 bytes smaller than the full-SFEN profile. The macOS profile is 160 bytes smaller. These OS/compiler/ABI measurements are not directly comparable to each other. The reduced-input profile does not support arbitrary SFEN positions, which must be stated whenever its size is quoted.

### Remaining work

- Continue size reduction within each clearly labelled scope without removing standard Shogi legality.
- Determine whether a standard-start-only input contract would be acceptable for any proposed GWR title; no such scope has been approved.
- Keep dynamic runtime dependencies explicit: Linux reports `libc.so.6`; macOS reports `/usr/lib/libSystem.B.dylib`.
- Keep the first-legal-action policy and incomplete tournament adjudication limits visible. A small binary is not proof of strong play or complete tournament-rule support.


## 2026-12-23 — History-free and no-counter variants; 576-entry compact buffers

### Purpose and source changes

Continued the size investigation while keeping the full reference implementation separate from reduced-scope variants.

- `src/main.c`: added `MINI_SHOGI_NO_HISTORY`. This path rebuilds a supplied position from `startpos` and its USI move list without allocating or retaining `GameHistory`. The normal build keeps history and repetition detection.
- `src/shogi.h`: made `Position.move_number` conditional on `MINI_SHOGI_NO_MOVE_NUMBER`; made `SHOGI_MAX_MOVES` overrideable while retaining the normal default of 2048; guarded APIs that are omitted from the corresponding reduced build.
- `src/position.c`: conditionally compiles move-number initialization, overflow checks, increments, and entering-king/impasse functions.
- `src/notation.c`: conditionally compiles SFEN parsing helpers and the parser when `MINI_SHOGI_STARTPOS_ONLY` is enabled.
- `bench/measure-size.sh`: measures separately labelled standard-start-only, no-history, and no-move-counter profiles. It tests both pre-strip and post-strip executables; reduced-feature candidates are excluded from the full-SFEN minimum.
- `tests/rules_test.c`: added a stress case with both kings and one of each hand-piece kind, checking 520 generated drop candidates against the configured capacity.
- `.github/workflows/ci.yml`: added `compact-buffer-test` jobs for Ubuntu and macOS, running all test suites and a normal executable build with `SHOGI_MAX_MOVES=576`.
- `docs/size-measurement.md` and `README.md`: updated the verified size baselines, reduced-feature scope, runtime dependencies, and limitations.

### Compiler-option experiments

Run #225, commit `6934ae74cb07dd0925e9079fcc325fb1ee9e75a9`, passed all jobs. The `-fno-jump-tables` and `-fomit-frame-pointer` experiments did not reduce the full build size on either platform. The reduced-feature macOS LTO/no-counter profile measured 34,000 bytes, 16 bytes below the earlier 34,016-byte version.

### Buffer-capacity analysis

The normal default remains 2,048. The reduced standard-start build is tested at 576 entries. The conservative per-side board-move bound is 189:
- 9 pawns × 1;
- 2 lances × 8;
- 2 knights × 2;
- 2 silvers × 5;
- 17 gold-moving pieces (2 golds plus 15 promoted minors) × 6;
- one bishop/horse × 20;
- one rook/dragon × 20;
- one king × 8.

The conservative drop-candidate bound is 553: at most seven hand-piece kinds × 79 empty squares, with both kings occupying squares. The two buffers are separate, so 576 exceeds both bounds. The test fixture generates 520 drops and asserts that the result fits the configured capacity.

A first draft of the board-move estimate was 154. Reviewing the promoted minor pieces showed that this omitted their gold-like movement; the published conservative estimate was corrected to 189. The 576-entry capacity remains above the corrected bound.

At the tested ABI, reducing the two arrays in `first_legal_action` from 2,048 entries to 576 reduces their combined stack storage from 10,240 to 2,880 bytes, a 7,360-byte reduction. This is a stack-memory improvement only: the measured executable file sizes did not change.

### CI failures and corrections

Run #230, commit `8d6e314ef9c67be78de267a666e011a2ba8971c3`, passed all seven jobs: macOS and Ubuntu full builds, macOS and Ubuntu size reports, macOS and Ubuntu 576-entry compact-buffer test suites, and Linux ASan/UBSan.

Run #231, commit `7f2e5527032ea01b66c2c313c646cb0914523d06`, failed at compile time on every job. The test function definition had been renamed from `test_maximal_hand_drop_candidate_count_fits_1024` to `test_maximal_hand_drop_candidate_count_fits_576`, but the old name remained in `main()`. This was a test registration error; no engine execution or move-buffer operation occurred in that run.

Commit `126c027e1f28130782587a66c88ce9a03a09eb7f` corrected the registration.

Run #234, commit `126c027e1f28130782587a66c88ce9a03a09eb7f`, then passed all seven jobs:
- Ubuntu and macOS full build/test;
- Ubuntu and macOS compact-buffer test;
- Ubuntu and macOS size report;
- Linux ASan/UBSan.

Both compact-buffer suites reported `All tests passed.`, `History tests passed.`, `Rule tests passed.`, and `USI protocol tests passed.`. The normal builds passed those same suites. The size-report jobs selected the same minima as Run #230.

### Current measurements and limitations

The verified Run #230/#234 stripped executable lengths remain:
- full-SFEN reference scope: Linux x86-64 18,192 bytes; macOS arm64 34,272 bytes;
- standard-start, no-history, no-move-counter profile: Linux x86-64 18,192 bytes; macOS arm64 34,000 bytes.

The exact profile flags, SHA-256 values, and dynamic dependencies are in `docs/size-measurement.md`. Linux candidates depend on `libc.so.6` and the ELF interpreter; macOS candidates depend on `/usr/lib/libSystem.B.dylib`. Those runtime components are not included in the executable-file byte counts.

The reduced-feature executable does not accept arbitrary SFEN, retain repetition history, or track the SFEN move number. Its GUI must manage repetition and game-end adjudication. The legal movement and drop-validation paths remain included. The engine still chooses the first legal action rather than searching, and complete tournament adjudication remains unfinished. These are engineering measurements, not an official Guinness measurement or an accepted record.


## 2026-12-23 — Recheck the record target and qualify the byte-count methodology

### Official record page reviewed

Reviewed the current public Guinness World Records page for “Smallest chess computer program”:
https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme

The public page displays Alejandro García, 354 bytes, achieved on 23 September 2022. It also warns that records can change daily and are not immediately published online. The page does not explain what artifact the 354-byte number measures (for example, source text, assembled code/data image, or a standalone executable file).

This means the repository's stripped ELF/Mach-O executable-file measurements cannot yet be treated as comparable to the displayed 354-byte value. The engineering benchmark is still useful and reproducible, but it is not an official replication of the chess-title measurement rule.

### GWR policy pages reviewed

- Title criteria: https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title
- FAQ: https://www.guinnessworldrecords.com/records/faqs
- Measurement process: https://www.guinnessworldrecords.com/records/how-are-records-measured

The public criteria describe titles as measurable, breakable, standardisable, verifiable, and based on one variable. The FAQ says a proposed title must be substantially different from an existing title; if a proposal is similar, GWR may direct the applicant to attempt the existing title. The measurement page says an accepted proposal receives title-specific guidelines defining the rules, measurement, and required evidence.

### Documentation updates

- `docs/record-definition.md`: clarified that the 354-byte value is the result displayed on the public chess-title page, not necessarily the current live target; recorded that its public page does not define the byte-count artifact; made title distinctness and metric compatibility explicit open questions.
- `docs/size-measurement.md`: added a section stating that the current executable-file measurements are engineering measurements and must not be compared directly with the displayed chess-title number until GWR defines an equivalent method.

The record proposal remains provisional. No Guinness title has been approved, no official guidelines have been issued, and no record attempt is claimed.

## 2026-12-23 — Correct the compact-buffer theoretical board-move bound

A review of the first compact-buffer note found that its preliminary 154-board-move estimate omitted the gold-like movement of promoted minor pieces. Recalculated a conservative per-side upper bound using the standard Shogi inventory:
- 9 pawns × 1;
- 2 lances × 8;
- 2 knights × 2;
- 2 silvers × 5;
- 17 gold-moving pieces (2 golds plus 15 promoted minors) × 6;
- one bishop/horse × 20;
- one rook/dragon × 20;
- one king × 8.

The conservative total is 189 board candidates. The drop-candidate bound remains 553 (seven hand-piece types × at most 79 empty squares while both kings occupy the board). Both are below the 576-entry buffer used by the reduced standard-start profile. Updated `docs/size-measurement.md` to replace the incomplete 154 estimate with the corrected 189 bound.

The CI evidence remains Run #234, which passed the compact-buffer test matrix on both macOS and Ubuntu, along with the full build/test matrix and Linux ASan/UBSan. The 520-drop stress fixture passed. The smaller buffer reduced local stack-array storage but did not change the measured executable file length.


## 2026-12-23 — Tighten reduced-player candidate buffers from 576 to 523

### Why the bound was recalculated

The earlier 189 board-move estimate counted only one side's original 20-piece inventory. That is not a sufficient bound for a Shogi game after captures: a side may capture the opponent's non-king pieces, hold them in hand, and later drop them onto the board. The reduced player therefore needs a bound that accounts for all 38 non-king pieces potentially being owned by the side to move.

The revised conservative board-move bound is 292:
- 30 minor pieces across both sides (18 pawns, 4 lances, 4 knights, 4 silvers), each counted at the maximum six gold-like destinations when promoted: 180;
- 4 golds × 6: 24;
- 2 bishops/horses × 20: 40;
- 2 rooks/dragons × 20: 40;
- the moving side's king × 8: 8.

Total: 180 + 24 + 40 + 40 + 8 = 292 board candidates. This deliberately ignores blockers and assumes the moving side owns all 38 non-king pieces.

### Exact drop-candidate bound

For Black to move, put both kings on rank 0, which is Black's dead rank for pawn/lance drops and one of the two dead ranks for knight drops. The generator can then produce:
- 72 pawn-drop destinations;
- 72 lance-drop destinations;
- 63 knight-drop destinations;
- 79 each for silver, gold, bishop, and rook.

Total: 72 + 72 + 63 + (4 × 79) = 523. The position uses only two occupied board squares, leaving 79 empty squares. The test constructs this exact pseudo-legal stress case and requires a count of 523.

The 523 bound covers both the 292 upper bound for board moves and the exact drop candidate bound. It is therefore safe for the standard-start-only build, which preserves the full 40-piece inventory through legal move/capture/drop transitions. The general SFEN build retains the default 2,048 capacity because it accepts arbitrary SFEN compositions.

### Files changed

- `tests/rules_test.c`: changed the drop stress fixture to place the two kings on Black's dead-rank row, renamed it to `test_maximal_hand_drop_candidate_count_fits_523`, and asserted exactly 523 candidates.
- `bench/measure-size.sh`: changed the reduced-feature build define from `SHOGI_MAX_MOVES=576` to `SHOGI_MAX_MOVES=523`.
- `.github/workflows/ci.yml`: changed the macOS and Ubuntu compact-buffer jobs to run all suites with `SHOGI_MAX_MOVES=523`.
- `docs/size-measurement.md`: records the corrected 292 board-move bound, exact 523 drop bound, and resulting stack-storage calculation.
- `README.md`: updates the reduced-player buffer size to 523.

### Verification

GitHub Actions Run #244, commit `817076522c4643298c90fe330f194f51ded678de`, passed all seven jobs:
- `build-and-test (ubuntu-latest)`;
- `build-and-test (macos-latest)`;
- `compact-buffer-test (ubuntu-latest)`;
- `compact-buffer-test (macos-latest)`;
- `size-report (ubuntu-latest)`;
- `size-report (macos-latest)`;
- `linux-sanitizers`.

Both compact-buffer jobs compiled with `-DSHOGI_MAX_MOVES=523` and reported:
- `All tests passed.`;
- `History tests passed.`;
- `Rule tests passed.`;
- `USI protocol tests passed.`

The sanitizer job and both ordinary platform builds also succeeded. The stripped executable file sizes did not change from the 523-buffer setting; the optimization saves stack storage only. With `Move` at 3 bytes and `Drop` at 2 bytes on the tested ABI, the two arrays in `first_legal_action` use 2,615 bytes instead of 10,240 bytes at the default capacity, a 7,625-byte reduction.

The compact 523-entry build remains an explicitly reduced standard-start profile. Arbitrary SFEN loading, in-process repetition history, and move-number bookkeeping are omitted in that executable; the GUI is responsible for repetition and adjudication.


## 2026-12-23 — Validate a two-byte packed Move structure

### Objective

Reduce each generated board-move candidate from three bytes to two, without changing the legal-move API or on-board rules. The experimental layout allocates 7 bits each to the source and destination square (values 0–80) and 2 bits to the promotion flag.

### Code and benchmark changes

- `src/shogi.h`: added the opt-in `MINI_SHOGI_PACKED_MOVE` definition. In that configuration, `Move` consists of 7-bit `from`, 7-bit `to`, and 2-bit `promote` fields. Added `_Static_assert(sizeof(Move) == 2)`. The default configuration remains the original three-byte structure.
- `src/notation.c`: parse USI source and destination squares into local `uint8_t` variables, then assign those values to the `Move` fields. This is required because the C language does not permit taking the address of a bit-field.
- `bench/measure-size.sh`: added full-SFEN candidate profiles using `MINI_SHOGI_PACKED_MOVE` alongside the ordinary full-SFEN profiles. The reduced standard-start/no-history/no-counter profiles also use packed Move. Each benchmark profile is compiled, protocol-smoke-tested, stripped, and tested again.
- `.github/workflows/ci.yml`: added a `packed-move-test` matrix job for Ubuntu and macOS. It runs the unit, history, rule, and USI protocol suites and builds the engine with both `MINI_SHOGI_PACKED_MOVE` and `SHOGI_MAX_MOVES=523`.

The packed representation is internal to the program; it is not used in a file or network serialization format. Its bit-field layout is implementation-defined by C, so the static size assertion is an essential build-time guard. The tests verify that source/destination and promotion semantics remain correct on both selected compiler families.

### CI failure and correction

The first packed-profile CI attempt, Run #248 (commit `50a26bb713c5f2a081c3400f2bb7924131ee08a1`), failed in the size jobs and packed-move test jobs because `src/notation.c` attempted to pass `&move.from` and `&move.to` to `parse_usi_square`. C prohibits taking the address of a bit-field. The full/default tests that did not compile with the macro still passed, but this did not validate the packed variant.

Changed `position_apply_usi_move` to parse each square into a local byte and then assign the result to the bit-fields. This was committed in `9d94c3ab95d84716894fe18e1dad5e3687e55b8e`.

### Run #249 verification

GitHub Actions Run #249, commit `9d94c3ab95d84716894fe18e1dad5e3687e55b8e`, passed all nine jobs:
- Ubuntu and macOS build/test;
- Ubuntu and macOS compact-buffer test at capacity 523;
- Ubuntu and macOS packed-Move test;
- Ubuntu and macOS size-report;
- Linux ASan/UBSan.

All suites reported the seeded playout, general tests, history tests, rule tests, and USI protocol tests passing where applicable.

### Full-SFEN packed-size benchmark

Added a direct packed-vs-default comparison to the benchmark script and ran it in GitHub Actions Run #250.

| Target | Default Move | Packed Move | Packed SHA-256 |
|---|---:|---:|---|
| Linux x86-64, GCC 15.2.0 | 18,192 bytes | 18,192 bytes | `4c8ecf9d6c742dc4c3124a441c97092994399c9362b620bb2c5890fe12434bbd` |
| macOS arm64, Apple Clang 21.0.0 | 34,272 bytes | 34,280 bytes | `56f2c1868493eedecb7299b79bea9fcd338995998fd95782a35300a990233771` |

For the reduced standard-start/no-history/no-move-counter profile, the packed Move builds measured:
- Linux x86-64: 18,192 bytes; SHA-256 `3d14e8d30337274c8ce2923cc0797ae1cd4fefd7a96035c0b03bb9670dd6f042`.
- macOS arm64: 34,000 bytes; SHA-256 `e01c4862f8f8138a274513628e38b78394ec60593e96f37d7ab47f6dbbcbe9ee`.

The packed structure does not reduce stripped executable size on Linux. On macOS, the full-SFEN packed binary is 8 bytes larger. The reduced-feature packed binary has the same stripped file length as its three-byte-Move predecessor on both platforms. Therefore, packed Move is retained as an optional memory-footprint experiment, not adopted as a smaller-file profile.

### Memory effect

With the 523-entry compact buffers:
- three-byte Move + two-byte Drop: 523 × 5 = 2,615 bytes for the two candidate arrays;
- two-byte packed Move + two-byte Drop: 523 × 4 = 2,092 bytes.

This saves 523 bytes in those local arrays for the reduced profile. With the default 2,048-entry capacity, the per-call array saving is 2,048 bytes. This is stack-memory savings, not executable-file savings.

The standard-start reduced profile continues to use the packed two-byte layout because it reduces its local candidate arrays without changing the tested move semantics or stripped file length. The general full-SFEN build's default layout remains three bytes unless explicitly built with `MINI_SHOGI_PACKED_MOVE`.

### Run #250 overall verification

GitHub Actions Run #250, commit `d1054357fcf373ad047e3368bb3f153878f6227c`, completed with all nine jobs successful:
- `build-and-test (ubuntu-latest)`;
- `build-and-test (macos-latest)`;
- `compact-buffer-test (ubuntu-latest)`;
- `compact-buffer-test (macos-latest)`;
- `packed-move-test (ubuntu-latest)`;
- `packed-move-test (macos-latest)`;
- `size-report (ubuntu-latest)`;
- `size-report (macos-latest)`;
- `linux-sanitizers`.

The exact size/hash table and measurement limitations are documented in `docs/size-measurement.md`. The Guinness title remains unapproved, and this benchmark remains an engineering measurement only.


## 2026-12-23 — Add a freestanding Linux executable with no C library

### Objective

The regular Linux binary still included an ELF interpreter and dynamic dependency on `libc.so.6`. A reduced-scope player can use the Linux kernel's `read` and `write` syscalls directly, so this experiment removes the normal C runtime and standard I/O path while reusing the existing Shogi legality implementation.

This is a separate Linux x86-64 candidate, not a replacement for the portable full-SFEN reference engine.

### Files added and changed

- `src/tiny_linux.c`: added a small USI-facing input/output loop using direct Linux x86-64 `read` and `write` syscalls. It handles `usi`, `isready`, `usinewgame`, `position startpos [moves ...]`, `go`, `quit`, and a minimal `go mate` not-implemented response. It chooses the first move accepted by the existing full legal-move validation path.
- `src/tiny_linux_start.S`: added a freestanding ELF entry point that calls `tiny_linux_main` and terminates through the Linux `exit` syscall.
- `src/notation.c`: added `MINI_SHOGI_FREESTANDING` guards so the standard-start build avoids ctype dependencies and uses a small local token-length loop instead of `strlen`. The ordinary build retains the prior case-insensitive SFEN-related behavior.
- `tests/freestanding_test.sh`: added protocol tests for engine identity/readiness, standard-start move replay, legal move responses, `usinewgame`, rejection of arbitrary SFEN, and resignation after an invalid position.
- `bench/measure-size.sh`: added a Linux x86-64-only freestanding profile built with `-ffreestanding -fno-builtin -nostdlib -static`. It verifies the raw and stripped executables, checks `nm -u` for unresolved symbols, and reports zero dynamic dependencies.
- `docs/size-measurement.md` and `README.md`: document the separate profile and its restrictions.

The freestanding build reuses `src/position.c`, `src/movegen.c`, and `src/notation.c` with:
- standard start position only;
- no arbitrary SFEN parsing;
- no in-process `GameHistory`;
- no move-number field or entering-king/impasse evaluation;
- packed two-byte `Move`;
- `SHOGI_MAX_MOVES=523`;
- GUI-managed repetition and game-end adjudication.

It retains legal board movement, promotion, captures, drops, self-check restrictions, nifu, dead-rank drop rules, and uchifuzume validation. It does not rely on libc, dynamic linking, `printf`, or `fgets`.

### CI result — Run #262

GitHub Actions Run #262, commit `1880a1b2be96ef298dfddcf8839ba5e93cc47400`, passed all nine jobs:
- Ubuntu and macOS full build/test;
- Ubuntu and macOS compact-buffer test at 523;
- Ubuntu and macOS packed-Move test;
- Ubuntu and macOS size report;
- Linux AddressSanitizer/UndefinedBehaviorSanitizer.

The Ubuntu size-report job additionally built the freestanding executable and verified:
- the unstripped executable runs the protocol tests;
- the stripped executable runs the same tests;
- `nm -u` returns no undefined symbols;
- the artifact is statically linked with no dynamic library dependencies.

### Measured result

| Target | Profile | Unstripped | Stripped | SHA-256 |
|---|---|---:|---:|---|
| Linux x86-64, GCC 15.2.0 | Freestanding Linux `-Os -flto` | 15,128 bytes | 13,416 bytes | `68ed9c7f89b3cbd17c8b8558b80455b8445ed8fa01875aafc37d76c862bbb923` |

The 13,416-byte ELF is 4,776 bytes (about 26.3%) smaller than the repository's 18,192-byte dynamically linked full-SFEN Linux executable.

This is not a like-for-like feature comparison. The 13,416-byte program is Linux x86-64-specific, accepts only standard-start move transcripts, has no in-process repetition history, and does not track the SFEN move number or implement entering-king/impasse adjudication. It also has a smaller USI command surface. Its dependencies are Linux kernel syscalls and therefore must be disclosed in any future measurement definition.

### Current status

This is the smallest verified executable in the repository so far. It is an engineering result, not a Guinness-certified record. The 354-byte chess-program figure on the public GWR page has an unspecified public measurement definition, so the two numbers must not be compared as equivalent. The proposed Shogi title is still unapproved.


## 2026-12-23 — Survey prior compact engines and adopt a measured direction-table optimization

### Research objective

The user requested that MINI-SHOGI incorporate techniques used by earlier compact chess projects and compare executable sizes against published projects. The research deliberately distinguishes source-character counts, DOS COM binaries, boot images, and Linux ELF executable lengths. These are different metrics and are not directly ranked as if they were the same measurement.

### Projects reviewed

- **Toledo Atomchess** (Óscar Toledo): the source README states 352 bytes for a COM build and 356 bytes for a boot-sector build. Its HACK variant reaches 326/330 bytes by removing randomization, shortest-mate preference, and the normal two-square pawn advance. The basic version omits promotion, castling, and en passant, and does not validate the human player's moves. The Reloaded version is 754 bytes as a COM file / 779 bytes as a bootable image and adds legal input validation, castling, en passant, and promotion to queen.
- **LeanChess** (Dmitry Shechtman): the project page lists Barebone DOS 288 bytes, Barebone BIOS 292 bytes, Classic DOS 302 bytes, and Classic BIOS 306 bytes. Its source demonstrates a padded board with border cells, compact piece encoding, and movement-vector lookup tables.
- **Super Micro Chess** (Stefano Maragò): the project page lists 678 characters for its simplified C source, 760 characters for its full-FIDE C source, and 455/583 bytes for simplified/full-FIDE assembler editions.
- **Micro-Max** (H. G. Muller): the Super Micro Chess project page describes the original as under 1,200 source characters including engine, interface, and legal-move checking.
- **lighttransport/tinyshogi**: a clean-room C11 9×9 Shogi engine, useful as a rules/verification reference. Its public README lists legal movement, promotion, drops, nifu, dead-rank drops, uchifuzume, checkmate, repetition/perpetual-check handling, and an associated Lean 4 rules specification/proof project. It does not publish a directly comparable small executable-size figure.
- **Guinness World Records** currently displays 354 bytes for “Smallest chess computer program”, achieved 23 September 2022. Its public page does not state the full measurement protocol, so this project's ELF byte counts must not be compared as equivalent without accepted guidelines.

External references:
- https://github.com/nanochess/Toledo-Atomchess
- https://nanochess.org/chess6.html
- https://github.com/leanchess/leanchess
- https://leanchess.github.io/
- https://smmax.sourceforge.net/
- http://home.hccnet.nl/h.g.muller/max-src2.html
- https://github.com/lighttransport/tinyshogi
- https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme

No third-party implementation code was copied into MINI-SHOGI. The survey records high-level techniques and the original projects' published metrics only.

### Transferable methods identified

1. **Sentinel/mailbox board**: Atomchess and LeanChess place border markers around the board so off-board moves can be rejected by testing a sentinel cell. The 0x88 representation is specific to an 8×8 board; a Shogi version needs an adapted stride and sufficient guard rows for knight jumps. An 11-column mailbox plus top/bottom guard rows remains a separate experiment, not yet adopted.
2. **Compact movement tables**: select vectors by piece type and share symmetric geometry. This is already partially present in `src/movegen.c`.
3. **Strict profile separation**: publish a small restricted build separately from the rules-complete reference build; document every omitted feature instead of silently removing rules.
4. **Freestanding execution**: DOS COM/boot-sector projects avoid a general OS runtime. MINI-SHOGI's Linux x86-64 candidate applies the analogous approach with `_start` and direct Linux syscalls, but is explicitly Linux-specific.
5. **Independent validation**: use rule fixtures and independent transcripts; a size optimization is not accepted merely because it compiles.

### Direction-table experiment

File changed: `src/movegen.c`.

The compile-time option `MINI_SHOGI_RELATIVE_DIRECTIONS` stores one Black-oriented Gold table and one Black-oriented Silver table, then mirrors their row offsets by multiplying by the current side's forward direction. This avoids storing separate White-oriented Gold and Silver tables. Symmetric king, bishop, and rook vectors are unchanged in meaning.

File changed: `bench/measure-size.sh`.

Added a distinct freestanding profile `Freestanding-Linux-Oz-Min-RelativeDirs`, using the same Linux x86-64 standard-start/no-libc scope and the same `tests/freestanding_test.sh` test both before and after stripping.

### Verification — GitHub Actions Run #282

Run #282, commit `3b82452713c14e4e081673cddd460ce25c991162`, passed all nine jobs:
- Ubuntu build/test;
- macOS build/test;
- Ubuntu size report;
- macOS size report;
- Ubuntu compact-buffer test;
- macOS compact-buffer test;
- Ubuntu packed-Move test;
- macOS packed-Move test;
- Linux AddressSanitizer/UndefinedBehaviorSanitizer.

The relative-direction candidate passed the freestanding protocol tests before and after stripping.

Measured results:
- Baseline `Freestanding-Linux-Oz-Min`: 13,056 stripped bytes, SHA-256 `085a9977c577b027acffa8e07d496fccc46a39a96433c69b88e73b3100897b55`.
- `Freestanding-Linux-Oz-Min-RelativeDirs`: 13,024 stripped bytes, SHA-256 `e85814be7dd65af4bf6775f38847453ec1c6c4f93fbc2a5e87395710bf361534`.

The optimized file is 32 bytes smaller; the unstripped file is 120 bytes smaller (14,776 vs 14,896 bytes). The same standard-start-only, no-libc scope is preserved. The optimization is retained.

### Benchmark-report correction

File changed: `bench/measure-size.sh`.

The script previously reported `SMALLEST_TESTED_PROFILE` only for dynamically linked builds and did not show the smaller freestanding candidate in a dedicated summary. Added separate tracking and output:
- `SMALLEST_FREESTANDING_PROFILE`;
- `SMALLEST_FREESTANDING_STRIPPED_BYTES`;
- `SMALLEST_FREESTANDING_BINARY`.

This preserves the separate full-SFEN/dynamic and Linux-freestanding categories rather than comparing incompatible scopes as though they were one profile.

### Documentation changes

Added `docs/prior-art-and-techniques.md` with the comparison table, metric cautions, transferability assessment, and references. Updated `docs/size-measurement.md` with Run #282's 13,024-byte result. Updated `README.md` to link the survey and report the current freestanding minimum.

### Remaining experiment

A Shogi-adapted sentinel/mailbox representation is the next source-level experiment. It must be implemented as a separate benchmark profile first because a 9×9 board cannot use the chess 0x88 mapping unchanged. The benchmark must include standard-start move replay, legal move generation, captures, promotions, drops, nifu, dead-rank restrictions, self-check, and uchifuzume tests. The original 81-square reference representation remains the baseline until the padded design demonstrates a smaller binary without a rule regression.


## 2026-12-23 — Add an i386 executable-format and instruction-set size experiment

### Objective

The existing smallest freestanding candidates use the Linux x86-64 ABI. This experiment adds a separate 32-bit i386 ELF target to test whether 32-bit instruction encodings, registers, system-call conventions, and ELF metadata can reduce the measured executable. It is a separate architecture profile, not a claim that an i386 executable is smaller until CI has measured and tested it.

Two levels are measured separately:

- A stateless snapshot move service receiving a complete 96-byte valid Shogi position and returning one two-byte action. This profile deliberately trusts the caller's snapshot and does not independently validate it.
- A standalone USI player using the standard initial position and move replay, with the same reduced-scope rule engine as the existing freestanding x86-64 player.

Both profiles are built without libc, a dynamic loader, or undefined symbols. They must pass their existing protocol test before and after stripping. Their sizes are compared only with equivalent feature-scope candidates; the snapshot service is not compared as though it were a standalone USI engine.

### Changes

- `src/freestanding/include/stdint.h`: added fixed-width integer typedefs and constants so a freestanding `-m32` build can compile without relying on host multilib libc headers.
- `src/tiny_snapshot.c`: added an optional Linux i386 `int $0x80` system-call backend for `read` and `write`; the normal x86-64 `syscall` backend remains unchanged. The trusted copy path uses `rep movsl` in i386 mode and `rep movsq` in x86-64 mode.
- `src/tiny_snapshot_i386_start.S`: added an i386 ELF entry point that exits with the i386 system-call convention.
- `src/tiny_linux.c`: added the same optional i386 system-call backend to the standalone USI interface.
- `src/tiny_linux_i386_start.S`: added the i386 USI executable entry point.
- `bench/measure-size.sh`: added separate i386 snapshot-service and standalone-USI profiles. Each profile is intended to report raw/stripped size, SHA-256, ELF headers/sections, and test results.
- Existing x86-64 profiles and their measurement definitions are not changed in intent.

### First failure and correction

The first i386 snapshot build attempted to reuse the x86-64 `rep movsq` inline assembly. The Ubuntu size-report job correctly rejected it because `movsq` is only available in 64-bit mode. This was a real architecture-specific build failure; no i386 size from that attempt is valid.

Correction: the trusted snapshot-copy path now selects `rep movsl` with 32-bit pointer/count operands when `MINI_SHOGI_I386_SYSCALL` is enabled, and retains `rep movsq` for the x86-64 profile. The i386 snapshot profile otherwise uses the same 96-byte Position layout and trusted-input contract.

### Verification status at log update

- The earlier standard 64-bit profiles had already built and passed their tests in the same size-report job before it reached the new i386 profile. The 3,280-byte x86-64 trusted stateless snapshot measurement remains the previous verified baseline.
- The i386-specific retry is being checked by GitHub Actions run #375 (commit `d4ea57d3addccad188db2de179aa5aed9b637f86`). Its final result and any i386 byte counts must be added only after the jobs complete and the uploaded reports/logs have been inspected.
- The first 32-bit attempt's failure is retained in this chronology rather than hidden by the correction.

## 2026-12-23 — Verified i386 players, compact ELF layout, and RegABI experiment

### Objective and rationale

Extend the previous Linux x86-64 size work to a 32-bit i386 target, then compare equivalent standalone two-byte protocol players under matching minimal-ELF conditions. The goal is to reduce the actual independently runnable file while preserving the same move-generation and legal-move checks. A smaller stateless helper must not be mistaken for a standalone player.

### Implemented files

- src/freestanding/include/stdint.h: freestanding fixed-width integer definitions for 32-bit builds without requiring 32-bit libc headers.
- src/tiny_snapshot.c and src/tiny_linux.c: optional i386 Linux int $0x80 read/write wrappers.
- src/tiny_snapshot_i386_start.S and src/tiny_linux_i386_start.S: i386 ELF entry points.
- src/tiny_binary.c and src/tiny_binary_i386_start.S: i386 backend and entry point for the two-byte standalone move protocol.
- src/freestanding/i386-minimal.ld and src/freestanding/x86_64-minimal.ld: compact one-PT_LOAD linker layouts.
- src/position.c: optional rollback-based in-place legal drop application under MINI_SHOGI_INPLACE_LEGAL_DROP.
- src/tiny_binary.c: optional in-place board/drop move selection under MINI_SHOGI_BINARY_INPLACE, MINI_SHOGI_INPLACE_LEGAL_MOVE, and MINI_SHOGI_INPLACE_LEGAL_DROP.
- .github/workflows/ci.yml: run the in-place move and drop tests on Ubuntu and macOS; build the binary player with the in-place paths enabled.
- bench/measure-size.sh: build/test/strip/report i386 snapshot, USI, binary protocol and minimal-ELF candidates; also measure the x86-64 minimal-ELF counterpart and a register-ABI variant.
- docs/record-definition.md: add the chess Guinness example, compact chess prior art, Shogi distinctness rationale, and title-approval caveats.
- docs/size-measurement.md: add the measured i386 and minimal-ELF results and their exact feature scope.

### Source-code and linker experiments

1. Reused the existing Shogi mailbox/sentinel move generator and two-byte packed Move structure for i386. The system-call interface uses int $0x80, and the snapshot-copy helper selects rep movsl for 32-bit mode while preserving rep movsq for x86-64.
2. Added a standalone i386 USI profile and a standalone i386 two-byte protocol profile. Both are built with -ffreestanding -nostdlib -static; both have no dynamic dependencies or undefined symbols.
3. Reworked the binary player's candidate path to apply a candidate move directly to the current position using the transactional rollback path, rather than constructing a full Position copy for each candidate. Drops use their own rollback path. The default non-in-place implementation remains available.
4. Added a single-load-segment linker script for i386 and x86-64. After ordinary stripping, objcopy --strip-section-headers removes the section-header table. Every resulting image is then launched and tested; the benchmark records it only if the protocol test passes.
5. Tested the i386 internal register calling convention with -mregparm=3, -mpreferred-stack-boundary=2 and -mincoming-stack-boundary=2, plus one-byte function/jump/label/loop alignment. This reduced the no-section-header image by four bytes, from 3,461 to 3,457 bytes.

### Verified measurements

All values below are stripped executable file lengths from GitHub Actions, not source-code lengths and not GWR-approved measurements.

| Profile | Verified size | Contract/limitation |
|---|---:|---|
| Linux i386 trusted snapshot service | 3,048 bytes | Receives a full 96-byte valid position from caller; stateless helper, not standalone player. |
| Linux i386 freestanding USI player | 4,856 bytes | Standard-start only; no arbitrary SFEN, in-process repetition history or move counter. |
| Linux i386 binary-protocol player | 3,724 bytes | Standalone one-game process, custom two-byte move protocol; GUI/referee owns clocks and adjudication. |
| Linux i386 minimal ELF binary-protocol player | 3,461 bytes | Same protocol/player contract; one PT_LOAD segment, no section-header table; runnable/tested. |
| Linux i386 minimal ELF RegABI player | **3,457 bytes** | Same protocol/player contract; internal RegABI and minimal linker layout; runnable/tested. |
| Linux x86-64 minimal ELF binary-protocol player | 3,665 bytes | Same protocol/player contract; one PT_LOAD segment, no section-header table; runnable/tested. |

The 3,457-byte RegABI file SHA-256 is aa4e92ffb546fbdfe23076e246c4236e35137e7d26a6997c82ab120ec253fd83. It is an ELF32/i386 statically linked executable with no section-header table, one PT_LOAD segment, no dynamic dependencies, and no undefined symbols. The matching x86-64 no-section-header image is 3,665 bytes with SHA-256 00c3703445f9bad7ae092c077178098dd4a198d9315486239dd3a9b9395bb681. On these exact build profiles, i386 is 208 bytes (about 5.7%) smaller.

### Failures and corrections retained in the record

- First i386 snapshot build failed because the shared trusted-copy path emitted rep movsq, which is unavailable in 32-bit mode. Replaced it with rep movsl under the i386 profile. The failed attempt is not counted.
- The first i386 USI executable measured 12,836 bytes because default ELF segment alignment introduced large gaps. Adding -Wl,-N reduced the stripped file to 4,856 bytes. The initial result remains recorded as a failed optimization hypothesis.
- The first conditional in-place implementation in tiny_binary.c had unbalanced preprocessor branches and failed compilation with nested-function/end-of-file diagnostics. Rewrote the conditional paths with balanced branches; the later complete test run passed.
- The in-place move/drop source change did not automatically imply smaller output. The size report retained the explicit minimum rather than assuming the optimization was beneficial.
- The first compact-ELF profile used the i386 linker script; the x86-64 version was added as a control to avoid comparing different linker-layout policies.

### CI verification

- Run #375 (51293441677) and #377 (51293592985) verified the i386 snapshot and USI builds after the rep movsl fix; the latter size-report job passed.
- Run #388 (51294957308) completed successfully and verified the i386 3,461-byte minimal-ELF player, including running the no-section-header output through the binary protocol test.
- Run #390 (51295331020) completed successfully and verified the x86-64 3,665-byte minimal-ELF counterpart.
- Run #391 (51295562138) completed successfully with all 19 jobs passing. It verified the i386 RegABI 3,457-byte profile and passed the full Ubuntu/macOS build/test matrix, mailbox, compact-buffer, packed-move, relative-direction, in-place move, direct-attack, snapshot and binary protocol tests, both size reports, and Linux ASan/UBSan.

### Guinness record research and current limits

The official GWR page for Smallest chess computer program lists 354 bytes, achieved by Alejandro García on 23 September 2022. The public page does not state the exact measured artifact, architecture, executable format, rule coverage or measurement method. Compact projects such as LeanChess and Atomchess report even smaller author-measured variants, but their smallest versions omit important chess rules and/or validation. These are prior-art examples, not interchangeable GWR results.

The current technical candidate is a 3,457-byte Linux i386 binary-protocol Shogi player, not a 3,457-byte complete tournament arbiter. It begins as Black, uses a custom two-byte protocol, and relies on the GUI/referee for clocks, repetition and other game adjudication. The 3,048-byte snapshot service is even narrower and must never be described as the standalone record candidate. The proposed Guinness title remains unapproved. GWR must decide whether a Shogi-specific title is materially distinct from its chess title, whether this custom ELF artifact qualifies, and what bytes/dependencies count.

### Next experiments

- Compare further i386 compiler/linker variants, including no-inline versus selective inlining and reduced alignment, always retaining the full protocol tests.
- Consider whether a single small startup handshake can let the player choose Black or White without a disproportionate size penalty; record both the byte cost and test coverage before adopting it.
- Expand independent Shogi reference tests for full games and all special cases; confirm the required record scope with GWR before removing any feature.
- Keep the full USI implementation and reduced binary-protocol player as separate profiles. Never report the stateless snapshot helper as a standalone engine.

## 2026-12-23 — Referee-assisted input profiles, compiler controls, and DOS COM verification

### Referee-assisted incoming move experiments

The 3,457-byte i386 RegABI profile validates incoming board moves and drops itself. Two explicit, opt-in trust profiles were measured to determine the byte cost of duplicating checks already performed by an external referee:

- `MINI_SHOGI_TRUST_GENERATED_MOVES`: incoming board moves are assumed to have passed the referee's legality checks. The engine still checks coordinate bounds, promotion restrictions, applies the move, and tests its own king safety.
- `MINI_SHOGI_TRUST_GENERATED_DROPS`: incoming drops are also assumed to have passed referee legality checks. The engine still bounds-checks the piece code and square, applies the drop, and checks king safety and pawn-drop mate. Its own candidate-drop generator continues to apply the full drop legality rules.

A dedicated `tests/binary_protocol_trusted_referee_test.py` was added for the profile whose contract trusts both kinds of incoming opponent move. It tests the request/reply protocol on a referee-approved transcript and is run against the unstripped, stripped, and no-section-header executable. It does not replace the separate standard rule/unit tests or independently validate an external referee implementation.

Verified results from Ubuntu CI:

| Profile | Final executable bytes | SHA-256 |
|---|---:|---|
| Strict incoming board-move and drop validation | 3,457 | `aa4e92ffb546fbdfe23076e246c4236e35137e7d26a6997c82ab120ec253fd83` |
| Referee-validated incoming board moves; engine validates drops | 3,145 | `77c15afa3fa23ffc66ad26ef9244b77c5209919d826cc570d961b7723f46a03e` |
| Referee-validated incoming board moves and drops | **3,105** | `c8aa3b574a1f0227603447eccf3d23f738b6dc1da8ea9eedf9d61ea985d5e4f3` |

All are Linux ELF32/i386, statically linked, one `PT_LOAD` segment, no section-header table, no dynamic dependencies/undefined symbols, and the final file was executed by its matching protocol test. The 3,105-byte profile is 352 bytes (about 10.2%) smaller than the 3,457-byte strict-input profile, but has a narrower contract. It must always be labelled referee-assisted and must not be advertised as the same self-validating engine.

### Additional architecture and compiler experiments

The benchmark override-order bug was corrected by placing each profile's extra `-U`/feature options after the script's standard feature defines. The rerun on run #417 measured:

- 3,497 bytes without shared direction tables.
- 3,489 bytes without the mailbox board.
- 3,545 bytes without the in-place move/drop update paths.
- The 3,457-byte baseline with all three optimizations retained.

This confirms that the mailbox, shared direction tables and in-place transactional updates reduce the executable under the tested GCC/i386 profile. Earlier measurements before the override-order fix had accidentally retained the default macros; those earlier results are superseded and must not be used.

Compiler/code-generation comparisons:

- GCC no-inline-functions: 3,621 bytes; larger by 164 bytes.
- GCC short-enum / merge-constant profile: 3,457 bytes; no difference.
- Clang 21.1.8 `-Oz`: 4,288 bytes.
- Clang 21.1.8 `-Oz -flto`: 3,696 bytes.
- GCC i386 RegABI at 3,457 bytes remains smaller than these tested alternatives.

A symbol-size report was added to the size job. In the strict i386 baseline, `generate_pseudo_legal` is the largest individual code function in the measured output (727 bytes in the recorded symbol report), followed by `position_apply_legal_move` (426 bytes). This identifies move generation and legal-move application as the next source-level optimization targets. Avoid changing their semantics merely to shorten code; all move rules must continue to pass.

### DOS COM experiment: working execution and failed optimizations

Added an IA-16 GCC 6.3.0 build and DOSBox integration test:

- `src/tiny_binary.c` contains an optional DOS `INT 21h` read/write backend.
- `tests/dos_binary_protocol_test.py` runs the COM program through a DOS batch file in DOSBox and checks legal move replies and rejection of an illegal pawn drop.
- A debug `-O0` COM file measured 9,672 bytes and passed the DOSBox test.
- An IA-16 GCC `-O1` standard-board COM file measured 6,498 bytes, SHA-256 `84e3ada51d700ea5eba43c9e090b8164f10f12106c1457241f3bb066a48650d1`, and passed the same DOSBox protocol tests.
- An `-Os` mailbox COM file measured 5,188 bytes but failed the DOSBox test: it emitted only two zero bytes where three two-byte replies were expected. It is a failed candidate and is not counted as a valid size result.
- Earlier `-Os` and in-place/mailbox combinations also failed. The mandatory CI job has therefore been simplified to keep the proven `-O1` COM profile and remove the failing optional `-Os` experiment. The failed result remains recorded here rather than hidden.

The COM experiment has not beaten the i386 ELF candidates. It shows that DOS COM is a viable runtime target for this protocol in the tested `-O1` configuration, but the 6,498-byte image is not the leading size candidate.

### Guinness and competitive context

The Guinness World Records public listing for “Smallest chess computer program” shows 354 bytes by Alejandro García, achieved 23 September 2022. The page does not disclose sufficient technical detail to compare its measured artifact directly with MINI-SHOGI's Linux ELF or DOS COM sizes. LeanChess, Atomchess and other micro-chess projects show that executable format and excluded rules strongly influence headline sizes; their author-published variants are useful prior art, not Guinness-verified interchangeable measurements.

A separate Shogi competition was also reviewed: the TinyAI Shogi arena documents a WebAssembly environment, 4 MiB binary ceiling, 32 MiB memory ceiling, a per-move instruction budget and standardized Shogi game rules. This is not a Guinness record; it is a possible secondary strength/size benchmark. The competition evaluates playing engines rather than only the smallest executable, so size and playing strength should be measured separately.

### CI and current branch status

- Run #417 (ID `51300026510`) completed the Ubuntu size-report job successfully and verified the 3,105-byte referee-assisted file. The DOS job passed the 6,498-byte `-O1` COM smoke test and recorded the 5,188-byte `-Os` mailbox failure.
- The DOS CI job was subsequently simplified to use only the verified `-O1` COM profile. One intermediate YAML edit temporarily duplicated the job header; that was corrected in commit `8a137663182cc23101b60c5b0aa5977509a65303`. The CI result for the corrected workflow must be checked before the PR is considered ready.
- No changes have been merged into `main`; all experiments remain on `research/i386-size-optimization`.

### Remaining work

1. Confirm the latest post-cleanup CI is fully green on Ubuntu and macOS, including the DOSBox `-O1` test and Linux sanitizers.
2. Validate the trusted-referee contract against a reference referee and additional transcripts, especially incoming drops, promotions, captures and hand bookkeeping.
3. Continue source-level reductions around `generate_pseudo_legal` and `position_apply_legal_move`, with per-rule regression coverage.
4. Ask GWR whether the proposed Shogi-specific title is sufficiently distinct from its chess title and whether referee-assisted input is eligible. Do not claim a Guinness record until the application is accepted and the title-specific Record Guidelines are followed.


## 2026-12-23 — Final GCC optimization-level comparison

Added a final set of i386 RegABI benchmark variants to `bench/measure-size.sh`, each built with the same i386 minimal-ELF linker script and protocol tests:

| GCC profile | Final bytes | Difference from 3,457-byte `-Oz` baseline |
|---|---:|---:|
| `-O1` | 5,157 | +1,700 |
| `-O2` | 4,269 | +812 |
| `-Os` | 3,577 | +120 |
| `-Oz` | **3,457** | baseline |
| `-Oz -fno-tree-switch-conversion` | 3,565 | +108 |
| `-Oz -fno-ipa-cp -fno-ipa-sra -fno-partial-inlining` | 3,601 | +144 |

Run #425 (ID `51301370243`) completed successfully; all 20 jobs passed and the Ubuntu size report verified the `-O1`, `-O2`, switch and IPA profiles. Run #426 (ID `51301646632`) also completed successfully with all 20 jobs passing, including the 3,577-byte `-Os` measurement, DOS COM `-O1` build/runtime test, Ubuntu/macOS tests, and sanitizers. No tested optimization level or switch/IPA toggle has beaten the GCC 15.2 `-Oz` RegABI baseline.

The benchmark conclusion is currently stable: keep GCC `-Oz`, i386 RegABI, one-segment minimal ELF, mailbox board, shared direction tables and in-place transactional move/drop application for the self-validating player. The 3,105-byte referee-assisted profile remains a distinct, narrower-input-contract alternative.


## 2026-12-23 — DOSBox CI stability and ChesSkelet prior-art detail

The PR-event run #430 failed in the DOSBox test on the second emulator launch: DOSBox reported that it could not initialize SDL because no X11 display was available. The same two-stage test had passed in push run #426, so this was an intermittent test-harness issue rather than a reproducible engine failure. The harness was changed to start DOSBox once and execute both the legal-move transcript and illegal-pawn-drop case in a single batch session. The revised harness is in `tests/dos_binary_protocol_test.py`; push run #433 and PR run #434 are the verification runs for this change.

Additional chess prior-art review found a public ChesSkelet JavaScript port whose README attributes a 268-byte Z80 assembly source to Alex García and highlights its piece encoding, plus a 2024 Computer Chess Club post describing the original as 269 bytes. The same port describes known 1.5-ply behaviour quirks, including positions where the engine can leave its king in check. The Guinness official listing separately says 354 bytes. These numbers refer to different public descriptions/measurement contexts, so the 268/269-byte claim is recorded as secondary-source context, not substituted for the official GWR 354-byte result. Links and caveats are in `docs/prior-art-and-techniques.md`.


## 2026-12-23 — Strict-input i386 fast path, arithmetic reduction, and overlapped ELF32

All new variants are experimental on `research/elf32-header-overlap` / PR #7; none has been merged into `main`.

### Code-size reductions

The latest PR #2 reference measurement is 3,469 bytes for `BinaryProtocol-i386-MinELF-RegABI` (CI run #435). The earlier 3,457-byte value is historical and is not the current comparison baseline.

The strict-input fast path checks externally received board moves once against the pseudo-legal move generator. Internally generated candidate moves use the trusted-generated-move path and are not regenerated/revalidated. The strict protocol tests still reject an impossible two-rank pawn move and an illegal pawn drop. This reduced the initial strict-input profile to 3,293 bytes.

Further variants:
- BSS zero initialization for the statically allocated start position and shared symmetric start-position tables reduced the image further.
- The tiny i386 entry sequence uses `xchg` plus push/pop to prepare `exit(2)`.
- Flat square-number thresholds replace division-by-9 for promotion-zone and dead-rank checks (32-byte saving).
- Simplified 11-wide mailbox to 9x9 index conversion saves another 12 bytes.
- Combining those changes with two-byte atomic frame I/O reached a normal one-segment ELF32 image of 3,133 bytes after section-header stripping (run #461).
- The bitwise promoted-piece mapping experiment increased sizes: 3,177 to 3,181 bytes alone, and 3,133 to 3,141 bytes combined with the index arithmetic. It is not enabled in the best candidate.

### Header-overlap experiment

The experimental packer places the sole ELF32 `PT_LOAD` program header at file offset 32, overlapping fields normally used for section-table metadata. The segment uses `p_offset=52`, `p_vaddr=0x00200034`, `p_align=1`, and the executable entry is `0x00200040`. The file contains no usable section-header table. Linux loads it successfully, but generic file-identification tools report a corrupted section-header size. This is intentionally non-canonical and Linux/i386-specific; it is not a portable ELF candidate.

CI run #472 tested the exact final artifact and reported:
| Transport contract | Bytes | SHA-256 |
|---|---:|---|
| Fragmentable two-byte stream frames | 3,167 | `26619585dc8f140572839b0b33d9d5497a733ca6f6e76389507182026854711b` |
| One atomic two-byte read/write per frame | **3,113** | `4d2f0a9351668357c74c3e489ae46422ec31f906f03393a6f3e113304437678c` |

The stream candidate was tested with a deliberately fragmented frame: one byte was written and flushed, the second byte was written later, and the engine returned a valid move. Both candidates ran the full binary-protocol checks, including strict rejection of invalid input. The atomic 3,113-byte profile has a narrower pipe contract and must not be described as supporting arbitrary fragmented byte streams.

### Build and test evidence

- CI run #472 (push, commit `53a5926`) completed successfully: 20/20 jobs.
- CI run #475 (push, commit `b60c3f0`) completed the Linux size report successfully, including the fragmented-frame test; its full workflow was still finishing the DOSBox job when this entry was drafted.
- CI run #476 (pull request event for the same tree) completed successfully.
- The subsequent mailbox/lance and drop-rollback experiments are still under CI and may change the best size.

The 3,113-byte candidate is a legal-move generator from the standard start position using a private two-byte protocol. It is not a USI engine, does not load arbitrary SFEN, does not maintain game history/repetition, and selects the first legal action rather than performing strategic search. These scope limits must accompany any size comparison or record proposal.


## 2026-12-23 — Fixed 523-entry drop buffer optimization

Added `MINI_SHOGI_FIXED_DROP_CAPACITY` for the tiny standard-start binary profile only. It removes the capacity comparison in `generate_pseudo_legal_drops`; the general generator keeps its original null/capacity checks. The fixed path is used only with a non-null `Drop[523]` buffer.

The bound is 523: four unrestricted hand-piece types can each target at most 79 empty squares; pawn and lance each exclude one dead rank (72); knight excludes two dead ranks (63). The formula is `4*79 + 2*72 + 63 = 523`. Nifu can only reduce the pawn count. The two kings are the two occupied squares in the constructed worst-case test.

Added `tests/fixed_drop_capacity_test.c`, compiled with the fixed-capacity macro by the size-report job for every `FixedDropCapacity` profile. It constructs a position with both kings on Black's dead-rank row and all seven hand-piece types available, requires exactly 523 candidates, and checks a canary entry immediately after the buffer. CI run #493 passed this test twice (for the base fixed-capacity and the trusted-generated-drops variants), with no overflow.

Measured on the overlapped Linux/i386 ELF32 profile:
| Variant | Bytes | SHA-256 |
|---|---:|---|
| Generic lance, atomic frames | 3,075 | `48d3e2b4831338e4854a4329b682baa8ea02092333e6e08341ebc855faa9f34d` |
| Generic lance + fixed drop capacity | **3,067** | `574f3c308b539537c7dc089005494b84fb9bf109e781d60c3d30af0bb4595ab2` |
| Generic lance + fixed drop capacity + trusted generated drops / external prevalidation | 3,085 | `674347fabb69c7393dd71b03e09c95352ba79685f80e24ec25d45512fada0551` |

The trusted-generated-drops/external-prevalidation arrangement increases the image by 18 bytes versus the 3,067-byte best; it is rejected. The 3,067-byte image is 402 bytes (11.59%) below the latest PR #2 reference of 3,469 bytes. CI run #493 (run ID `51314775557`) passed all 20 jobs. The standard ELF and fragmented-stream variants remain separate; the overlapped ELF32 is Linux-specific and non-canonical.


## 2026-12-23 — Exact piece comparisons and lookup tables

Added two compile-time alternatives:
- `MINI_SHOGI_EQUAL_PIECE_TESTS` compares complete piece codes for king lookup and nifu, instead of separately extracting side and kind.
- `MINI_SHOGI_TABLE_CAPTURE_MAP` maps a captured/promoted piece code to its hand slot using a 16-entry table.
- `MINI_SHOGI_TABLE_PROMOTION_MAP` maps base piece kinds to promoted piece kinds using a 16-entry table.

Run #500 on the overlapped Linux/i386 atomic-frame profile measured:
| Variant | Bytes | Change from 3,067-byte base |
|---|---:|---:|
| Equal piece tests only | 3,043 | -24 |
| Capture map table only | 3,043 | -24 |
| Promotion map table only | 3,059 | -8 |
| Both tables | 3,035 | -32 |
| Equal tests + both tables | **3,011** | **-56** |

Best candidate SHA-256: `57fa2d298f829ca6714b5dc3637eca794eaf7a9e05f6f1e1ab7edc3be62642b5`. The run's initial binary-protocol tests passed. A profile-specific `tests/rules_test.c` build has now been added to exercise promotion, capture demotion, drops, uchifuzume and randomized legal playout with these exact macros; its CI run is pending. Full CI run #500 was green (20/20 jobs) for the binary/protocol and normal test matrix. The new profile-specific rules test will provide additional coverage before this candidate is treated as stable.

Compared with the PR #2 strict-input baseline of 3,469 bytes, the 3,011-byte profile is 458 bytes (13.2%) smaller. The transport/format constraints still apply: Linux/i386 only, deliberately non-canonical overlapped ELF32, atomic two-byte input/output frames, standard-start only, custom protocol rather than USI, and no repetition/history accounting or strategic search.


## 2026-12-24 — Verify the i386 LZSS self-unpacking candidate

### Objective

Evaluate the LZSS self-unpacking experiment against the 3,011-byte overlapped-ELF32 reference. Count the complete final executable, including the outer ELF header, decompressor, and compressed game image. Do not treat the compressed payload alone as the executable size.

### CI evidence

Inspected GitHub Actions run #587 (run ID `51460340539`) for this branch, commit `13370034c8e7b3c58aaa76b944fcca34e4387ec0`.

The smallest LZSS-family candidate in the Ubuntu size-report log was:

`BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames`

| Component | Bytes |
|---|---:|
| Outer ELF header + unpacker stub | 176 |
| Compressed payload | 2,395 |
| **Final self-unpacking executable** | **2,571** |
| Reconstructed file-backed game body | 2,961 |

Final executable SHA-256: `54c40596272fd3663203e639f6e89d7ad2ce26c85e8b3fa0935c3f7fc62333f7`.

The final executable passed `tests/binary_protocol_test.py` in the CI size-report job. The profile-specific host `tests/rules_test.c` binary also passed. The compressor performs an internal decode/round-trip check; the final executable test exercises the actual runtime unpacker before testing the binary protocol.

Relative to the 3,011-byte overlapped ELF32 candidate (SHA-256 `57fa2d298f829ca6714b5dc3637eca794eaf7a9e05f6f1e1ab7edc3be62642b5`), the complete 2,571-byte candidate is 440 bytes smaller (about 14.61%).

### Fair-comparison and scope caveats

The 2,571-byte result is not a byte-for-byte compressed copy of the 3,011-byte executable. Its body is rebuilt with additional size-oriented options, including the fast-generated-move/prevalidation path, `rep stos` board initialization, a `rep movsb` back-reference-copy stub, and an x86 BCJ preprocessing pass. Therefore the measured result supports the claim that this combined self-unpacking build is smaller than the 3,011-byte reference; it does not isolate the savings attributable to LZSS alone. A strict attribution experiment still needs an uncompressed executable built from exactly the same body and compile-time options.

The candidate remains Linux/i386-specific. Its outer ELF32 image is deliberately non-canonical: the single `PT_LOAD` program header overlaps section-header fields. The segment is RWE. The interface is a private atomic two-byte request/reply protocol, not USI. The build is fixed to the orthodox starting position and omits arbitrary SFEN input, repetition/history accounting, move-number tracking, tournament adjudication, and strategic search. These limitations are part of the byte-count result.

The binary protocol test checks reply framing, exercises two opponent moves, rejects an impossible two-rank pawn move, and rejects a pawn drop with no pawn in hand. It does not independently prove that every engine reply is a legal Shogi move. The rules test covers the source-level rule implementation, but is not a differential legality test of the exact decompressed executable. The current LZSS profile builder also does not yet run the dedicated fixed-drop-capacity test or the static-start-board test against this exact final artifact.

### Overall CI status and unrelated failure

Run #587 was **not globally green**. The Ubuntu `size-report` job completed all LZSS profiles, including the 2,571-byte candidate and its protocol/rules tests, but failed later on a separate uncompressed overlapped-ELF32 `StaticStartBoard` profile. That other executable emitted an empty reply (`invalid engine reply: b''`) after its standalone static-board source test passed. The macOS size-report and the other listed test jobs passed. The failure must not be attributed to the 2,571-byte LZSS candidate, but the branch's full size-report remains red until the separate profile is fixed or removed from the matrix.

### Conclusion

Record 2,571 bytes as the smallest observed, CI-executed self-unpacking candidate in this experiment, with the exact scope and caveats above. Do not call the whole workflow green, do not claim a rules-complete tournament engine, and do not attribute the full 440-byte difference to compression alone.

### Follow-up verification

1. Added an uncompressed control profile using the 2,571-byte candidate's common body flags in commit `317c6331c2997a8c94ac7a16ba6f9357b9caaca9`. Its CI measurement is pending; compare complete executable sizes and hashes before attributing the net saving to compression.
2. Add the fixed-drop-capacity and static-start-board checks to the LZSS profile's final-artifact verification where applicable.
3. Strengthen the protocol test with an independent legal-move validator for every emitted reply.
4. Fix or remove the separate failing uncompressed `StaticStartBoard` benchmark variant, then rerun the full Ubuntu and macOS size-report matrix.


## 2026-12-24 — Sentinel-terminated LZSS and branch-aware BCJ experiments

### Objective

Continue shrinking the 2,571-byte self-unpacking Linux/i386 candidate by reducing the unpacker stub and exploring a more effective reversible x86 branch filter. Preserve the prior 2,571-byte binary as the verified reference; no new minimum is claimed until the final executable runs the CI protocol and rule tests.

### Sentinel-terminated unpacker

Added a separate LZSS11 stream that reserves control byte `0xff` as end-of-stream. The decompressor no longer needs a patched output-end address and branches directly to post-decompression processing when it sees the terminator. The compressor uses the full 2,048-byte back-reference window, but avoids the one encoding that would collide with `0xff`: an 18-byte match at distance 1,793–2,048 is shortened to 17 bytes. Its Python-side round-trip check also asserts that no encoded control token equals the reserved terminator.

Changed the payload-address setup from a call/pop plus relative-address addition to a directly patched `mov esi, imm32`. The packer recognizes the zero-valued `__payload_return` and `__output_end_patch` symbols as requests for absolute payload addressing and in-band termination. The unpacker uses a stack trampoline: it pushes the decompressed entry address and returns to it after expansion, restoring the original stack pointer without keeping a separate jump register.

A local GNU assembler/linker probe using the same i386 stub layout measured:
- Sentinel LZSS with the existing E8/E9 inverse filter: **162 bytes** for the complete raw stub image including its 64-byte header.
- The branch-aware variant below: **181 bytes** including the header.

These are stub-only measurements, not complete executable measurements and not GitHub Actions results. The 162-byte sentinel stub is 14 bytes smaller than the 176-byte stub reported for the previous 2,571-byte profile; actual payload size and final executable size still need CI verification.

### Branch-aware x86 BCJ experiment

Added `bench/x86_bcj32_branch.py`, which reversibly normalizes both E8/E9 CALL/JMP rel32 operands and near conditional Jcc operands (`0F 80` through `0F 8F`) before compression. Added a matching i386 inverse scan in `src/freestanding/i386_lzss_bcj_branch_repmovsb_sentinel_start.S` and a separate benchmark profile:
`BinaryProtocol-i386-LZSS-BCJBranch-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames`.

The Python preprocessor and runtime inverse scan deliberately use matching skip rules for false-positive opcode bytes. A boundary check prevents the assembly decoder from reading a second opcode byte when fewer than six bytes remain. Added `tests/x86_bcj32_branch_test.py`; the size benchmark runs it before building the branch-aware profile. The test compares Python and assembly-equivalent scan offsets, checks reversible transforms, covers opcode-boundary cases, and uses deterministic randomized input.

Private local algorithm checks passed: LZSS sentinel compression/decompression across 106 test corpora; branch-filter round trips over randomized code-like byte streams; and Python/assembly-equivalent scan-offset checks over 30,000 randomized buffers. These checks validate the algorithm model only. They do not replace assembling and running the exact self-unpacking executable.

### Matched raw control

The benchmark matrix also contains an uncompressed overlapped-ELF control profile with the same common code-generation flags and static start-board table as the 2,571-byte candidate. Its complete file-size result is still pending. This control is required to separate the effect of compression from additional body-level compiler optimizations.

### Current status and remaining verification

- The previous 2,571-byte executable remains the smallest verified self-unpacking candidate.
- The 162-byte sentinel stub is a measured stub-only candidate; no final executable size is yet known.
- The optimized branch-aware BCJ stub is 179 bytes; its extra decoder logic may be offset by a smaller compressed stream, but that has not been measured.
- The benchmark runs the static-start-board source test for LZSS profiles and adds the branch-filter scan test.
- A fresh GitHub Actions run has not yet been observed for the newest API-created commits. Do not label either new profile as passing until its final ELF runs the protocol test, the applicable rule tests, and the matched raw-control size comparison.


## 2026-12-24 — Direct-distance LZSS and smaller self-unpacker

### Objective

Reduce the back-reference decoder by removing its distance-minus-one adjustment. Keep the LZSS stream self-terminating and measure the complete executable, not just the compressed payload.

### New direct-distance format

Added:
- `bench/compress_lzss11_directdist.py`
- `src/freestanding/i386_lzss_bcj_repmovsb_directdist_start.S`
- A separate `DirectDist` size profile in `bench/measure-size.sh`.

The existing LZSS11 format stores `distance - 1`, requiring the decoder to increment the reconstructed distance. The new profile stores the distance directly and caps the window at 2,040 bytes. This makes the reserved `0xff` EOS token unreachable even for an 18-byte match: the largest distance is 2,040 (`0x7f8`), so the maximum match token is `0xf8`. The decoder can therefore omit the `incl %ecx` instruction after rebuilding the distance.

The local i386 assembler/linker probe measured the direct-distance E8/E9 stub at **161 bytes**, including the 64-byte outer header, versus 162 bytes for the ordinary sentinel E8/E9 stub. A combined branch-aware/direct-distance stub measured **178 bytes**, one byte smaller than the 179-byte branch-aware sentinel stub. These are stub-only measurements; the altered distance coding may change the compressed payload size, so no final executable improvement is claimed yet.

The direct-distance compressor uses a 2,047-byte window and limits matches at distance 1,792 or greater to 17 bytes, avoiding the reserved `0xff` control token. Its Python compressor/decoder round-trip passed 119 deterministic and randomized corpora, including repeated-byte streams, literal-heavy data, boundary distances, and inputs larger than the back-reference window. The test also checked that no encoded control token collides with the `0xff` terminator. This is an algorithm-level test, not a CI or real executable test.

### Rejected exit-sequence micro-optimization

A one-byte i386 exit-stub shortening was briefly considered, but inspection showed that swapping EAX/EBX before writing only AL would leave the upper EAX bytes dependent on the incoming EBX value. That is not a valid assumption at process entry. The change and its benchmark profiles were reverted. The original, correct exit sequence remains unchanged.

### Local execution limitation

The local container can assemble and link ELF32/i386 objects, but its Linux kernel returned `Exec format error` when asked to execute the test i386 ELF, indicating that IA32 execution is not enabled in this environment. Consequently, the local 161/162/179-byte stub measurements and Python round-trip tests do not establish runtime success. A GitHub Actions Linux runner or another Linux host with i386 compatibility must run the final candidates.

### Current status

- Previously verified whole-file minimum remains **2,571 bytes**.
- New sentinel E8/E9 stub: 162 bytes including header.
- Optimized branch-aware stub: 179 bytes including header.
- New direct-distance E8/E9 stub: 161 bytes including header.
- Combined branch-aware/direct-distance stub: 178 bytes including header.
- Final executable sizes for the sentinel, branch-aware, direct-distance, combined branch-aware/direct-distance, and matched uncompressed-control profiles remain pending a fresh CI size report.


## 2026-12-24 — 2,557-byte direct-distance sentinel candidate

### CI result

GitHub Actions size-report job 646 measured the following matching static-start-board profiles from the same 2,961-byte decompressed body:

| Profile | Stub | Compressed payload | Whole executable |
|---|---:|---:|---:|
| Existing BCJ + LZSS11 | 176 bytes | 2,395 bytes | 2,571 bytes |
| Sentinel EOS + LZSS11 | 162 bytes | 2,396 bytes | 2,558 bytes |
| Sentinel EOS + direct distance | 161 bytes | 2,396 bytes | **2,557 bytes** |

The direct-distance profile is `BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-DirectDist-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames`.

For the 2,557-byte candidate, the CI log reports:
- uncompressed game body: 2,961 bytes
- unpacker stub: 161 bytes
- compressed payload including one-byte EOS marker: 2,396 bytes
- SHA-256: `e758ea80e8dcb43c787eb735af0784289d37f367259b7e1545c14dd667ffa9ee`
- final-artifact binary protocol test: passed
- rules test: passed
- static start-board test: passed

This is a 14-byte (about 0.54%) reduction from the prior 2,571-byte candidate. It is a CI-executed experimental candidate, not a Guinness record claim and not a general-purpose full-feature Shogi executable.

### Why the full size-report job failed

After the 2,557-byte candidate's tests passed, the size-report job reached the separate branch-aware BCJ scan test and stopped because `tests/x86_bcj32_branch_test.py` used the invalid Python literal `0xBCJ32` as its deterministic random seed. The seed was corrected to `0xBC132` in commit `f68f9c435261267bc88fbee88e831988289d9a80`. The branch-aware and combined branch-aware/direct-distance profiles remain pending a fresh CI run.

Do not label the entire size-report matrix green based on run 646. The 2,557-byte candidate's own protocol and rule tests did pass before the unrelated later preflight failure.


## 2026-12-24 — Single-byte RLE, incremental mailbox indexing, and piece-code layout

### Single-byte repeat-token LZSS

Added a separate self-extracting stream profile:
- `bench/compress_lzss11_rle.py`
- `src/freestanding/i386_lzss_bcj_repmovsb_rle_start.S`
- `tests/compress_lzss11_rle_test.py`

The format reserves:
- `0x00..0x7f` for 1–128-byte literal runs;
- `0x80..0xef` for two-byte direct-distance references (distance 1–1,791; match length 3–18);
- `0xf0..0xfe` for one-byte repeat-previous-byte runs (length 3–17);
- `0xff` for end-of-stream.

An optimal dynamic-programming parser now compares literal runs, ordinary back-references, and one-byte RLE tokens. The extra decoder path copies from the immediately preceding output byte with overlapping `rep movsb`. The 1,791-byte distance cap is deliberate: it leaves the entire `0xf0..0xff` token range free for repeat runs and EOS.

The benchmark includes the new self-extracting profile and a raw-body control built with the same body compiler flags. The compressor test exercises empty and tiny streams, repeated bytes, zero-filled input, literal-heavy input, boundary sizes, and deterministic pseudo-random samples. The final executable must still pass the runtime binary protocol and rule tests before its size can be considered valid.

### Incremental mailbox indexing

Added the `NestedIndex` build option and a matched compressed/raw profile pair. The current mailbox implementation computes a mailbox source index from a linear 0–80 square index using `from + 2 * (from / 9) + 23`. The nested variant advances the linear square and mailbox source pointers as loop variables, adding two mailbox cells at each row boundary. This replaces per-square row arithmetic with loop-state increments. It is a code-size hypothesis, not an assumed improvement; the final executable size and protocol tests decide whether it is retained.

### Alternate piece-code bijection

Added `MINI_SHOGI_PIECE_SIDE_LSB` as a separate compile-time representation:
- legacy: kind in bits 0–3, side in bit 4;
- experiment: side in bit 0, kind in bits 1–4.

Both are injective encodings of the 28 non-empty piece/color pairs. `tests/piece_encoding_test.c` checks round-trip decoding and uniqueness. Separate LZSS and raw-body profiles compare the resulting machine code. The shift needed to recover the kind may erase the saving from the simpler side test; no benefit is assumed until measured.

### Verification status

GitHub Actions run #666 (run ID `51485456710`) was triggered for the RLE profile change. At the time this entry was written, the Ubuntu generic build, binary protocol test, move-buffer/mailbox/in-place tests that had completed, and Linux sanitizer job were successful. The Ubuntu and macOS size-report jobs were still running; the DOS size job was also in progress. The later `NestedIndex` profile commit was pushed after this run began and is not covered by run #666. Do not treat the RLE candidate as verified until the complete executable size and its runtime protocol test are confirmed in the size-report artifact/log.


## 2026-12-24 — Piece-side LSB layout reaches 2,552 bytes; raw-control ELF alignment fix

### Verified size result from GitHub Actions run #666

The size-report job built the following candidate and passed its exact final-artifact protocol test, the host rules test, and the piece-encoding bijection test:

`BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-PieceSideLSB-Strict-AtomicFrames`

| Component | Bytes |
|---|---:|
| Outer ELF header + unpacker stub | 176 |
| Compressed game body | 2,376 |
| **Complete self-unpacking executable** | **2,552** |
| Uncompressed body image | 2,929 |

SHA-256: `52226b65ba876b591694770d654e7a34f14e7e0a220099700a28ea1cd9c5dd09`.

Compared with the preceding 2,571-byte profile, this saves **19 bytes** (about 0.74%). Compared with the 3,011-byte raw executable reference, it is 459 bytes smaller (about 15.24%). This is the new smallest observed candidate whose final executable passed the size-job protocol test and whose corresponding rule and piece-code tests passed.

The only source-level difference in this profile is the alternate piece encoding: side/color occupies bit 0 and piece kind occupies bits 1–4. The 28 non-empty side/kind combinations remain unique and round-trip through `MAKE_PIECE`, `PIECE_KIND`, and `PIECE_SIDE`. The body image was 32 bytes smaller than the prior candidate, while the compressed payload was 19 bytes smaller; the unpacker stub remained 176 bytes.

### Run #666 was not globally green

GitHub Actions run #666 (run ID `51485456710`) did not finish successfully. After the 2,552-byte candidate passed its own tests, the next matched raw-body profile failed in `bench/pack_raw_body_elf32.py`: its linker entry address was not at the required 64-byte page offset. This is a comparison-packer failure, not a failure in the 2,552-byte candidate. The RLE profile and the later NestedIndex profiles were not reached in that aborted size-report job.

### Raw-body control repair

Added `src/freestanding/i386-unpacked-raw-body.ld`, which links raw-control bodies at `0x00204040`, so the first code byte is at the same 64-byte page displacement as its ELF file offset. Updated `pack_raw_body_elf32.py` to use the overlapped 64-byte ELF layout with `PT_LOAD` at file offset 52 and virtual address `entry - 12`; the offsets are page-congruent, and the 12-byte tail of the program header is mapped immediately before the body entry. The raw-body control is rebuilt from the same source flags but at the page-congruent entry address. Its exact file size and runtime result remain pending a fresh CI size-report run.

### Pending experiments

- One-byte RLE LZSS: added an extra token range for repeating the previous output byte; final-file size and runtime protocol test have not yet been reached.
- Nested mailbox indexing: uses loop increments for row/file-to-mailbox offsets instead of computing `from + 2 * (from / 9) + 23` for each square. This profile was added after run #666 and has not yet been measured.
- Direct-distance LZSS and branch-aware BCJ remain decoder-only or whole-file experimental candidates until a new size-report run verifies them.

The 2,552-byte candidate is retained as the current verified experimental minimum. It remains a Linux/i386, standard-start-only, private two-byte protocol build, not a complete tournament arbiter or an approved Guinness record.


## 2026-12-24 — Initialized start state produces a 2,540-byte candidate

### Verified candidate in GitHub Actions run #684

The size-report log for the LZSS profile:
`BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-Strict-AtomicFrames`
reported:

| Component | Bytes |
|---|---:|
| Outer ELF header + sentinel LZSS unpacker | 162 |
| Compressed game body | 2,378 |
| **Complete executable** | **2,540** |
| Uncompressed body image | 2,944 |

SHA-256: `e71c35c71b6ff429699ce737b2efd2a5a6d4d90485d5b60871a032a484e17207`.

This is 12 bytes smaller than the prior 2,552-byte piece-side-LSB candidate, 31 bytes smaller than the earlier 2,571-byte self-unpacking candidate, and 471 bytes smaller than the 3,011-byte comparison baseline (about 15.64%).

The design uses a statically initialized `current_position` containing the orthodox start board and omits the runtime `position_start()` call for this profile. The test binary separately compares the initialized state against `position_start()`; CI also reports that the static start board matches the standard SFEN and move-generation fixture. The final self-unpacking executable passed its binary protocol test and the host rules test. The matched raw-body control for the same initialized-start code-generation profile measured 3,008 bytes and passed the binary protocol test, while the compressed final executable measured 2,540 bytes.

### Other compressor results from the same size-report run

| Candidate | Complete executable | Result |
|---|---:|---|
| Sentinel LZSS, ordinary piece encoding | 2,558 bytes | Protocol and rules tests passed |
| Direct-distance sentinel LZSS | 2,557 bytes | Protocol and rules tests passed |
| Branch-aware BCJ + sentinel LZSS | 2,568 bytes | Protocol and rules tests passed |
| Branch-aware BCJ + direct-distance | 2,567 bytes | Protocol and rules tests passed |
| One-byte RLE token + LZSS | 2,578 bytes | Encoder tests, protocol test, and rules test passed; 7 bytes larger than the 2,571-byte reference |
| Nested mailbox indexing | 2,622 bytes | Protocol and rules tests passed; 51 bytes larger than 2,571-byte reference |

The RLE stream reduced the payload from 2,395 to 2,393 bytes, but the decoder stub grew from 176 to 185 bytes, so the complete file grew by 7 bytes. RLE is therefore not retained as a size improvement. The 162-byte sentinel unpacker did produce a smaller complete file than the ordinary 176-byte-stub BCJ/LZSS combination, but still not as small as the 2,540-byte initialized-start candidate.

### CI status caveat

Run #684's size-report job later failed in a separate uncompressed overlapped-ELF `StaticStartBoard` profile with an empty protocol reply. The 2,540-byte self-unpacking candidate and its raw-body comparison had already been built and passed their own tests before this unrelated failure. Do not describe the entire size-report job or workflow as green.

### Follow-up experiment

The current benchmark adds a combined `InitializedStart + PieceSideLSB` profile and a matching raw-body control. The rules, initialized-start, and static-start verification programs now inherit the same piece-code compile flag as the candidate being tested. These combined-profile results remain pending.


## 2026-12-24 — Combined initialized-start and side-LSB encoding: 2,508 bytes

### Verified candidate — GitHub Actions run #695

The combined profile:
`BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-PieceSideLSB-Strict-AtomicFrames`
measured:

| Component | Bytes |
|---|---:|
| Outer ELF header + sentinel-LZSS unpacker | 162 |
| Compressed game body | 2,346 |
| **Complete self-unpacking executable** | **2,508** |
| Uncompressed game body | 2,912 |

SHA-256: `c870660cc58bdfcdf782b9e2dc98db3b7117261fc5295cfe0ca672f65381ddc8`.

The candidate combines the two source-level changes that previously reduced size:
1. Store the orthodox initial position directly in the initialized `current_position` object, removing the runtime `position_start()` call.
2. Encode side/color in bit 0 and the piece kind in bits 1–4.

Relative to the 2,540-byte initialized-start candidate, this saves 32 bytes. Relative to the original 3,011-byte reference, it saves 503 bytes (about 16.70%). Relative to the 2,552-byte side-LSB-only candidate, it saves 44 bytes.

### Same-build verification

The exact 2,508-byte final ELF passed:
- binary protocol execution test;
- rules test compiled with the same side-LSB representation;
- initialized-start equality test compiled with the same representation;
- piece-code bijection test;
- static-start board / SFEN / move-generation test.

The matched uncompressed raw-body control used the same source flags and produced 2,976 bytes with SHA-256 `1d0b13859b5fac049bc6428f7d95c3fed4568b725eed602e4983061b5f370060`; it passed the binary protocol, initialization, piece-code, and static-start checks. The compressed artifact is 468 bytes smaller than this raw control, while the complete-file baseline comparison remains the primary size figure.

### CI caveat

Run #695's Ubuntu size-report later failed on the separate legacy overlapped-ELF `EqualAndTables-RepStos-StaticStartBoard` profile, which returned an empty engine reply. The failure occurred after the 2,508-byte candidate and its matched raw control had passed. Therefore the candidate is recorded as individually verified; the entire benchmark workflow is not described as green.

### RLE result correction

The one-byte RLE LZSS candidate is 2,578 bytes, which is **7 bytes larger** than the 2,571-byte reference (not 6). Its payload is 2 bytes smaller, but its unpacker is 9 bytes larger; the net result is +7 bytes. It is not an improvement.
