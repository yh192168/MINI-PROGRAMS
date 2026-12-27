# Executable minimization strategy — Othello and Shogi

**Status:** engineering plan and live baselines, 2026-12-27. This document is not a Guinness World Records rule set or approval.

## Objective and comparison rule

The primary metric is the byte length of the exact final runnable executable. Source length, compressed archive size, object-file size, instruction count, and memory usage are secondary metrics and must never be substituted for the executable measurement.

A candidate is eligible for the main comparison only when the measured file itself contains the complete program logic needed for its declared game contract. Any external loader, operating system, firmware call, preloaded board, helper executable, data file, or runtime library must be disclosed. A move generator or selector is a component; it is not a playable game. Keep component experiments in a separate table.

For every size result, preserve the exact bytes, SHA-256, source commit, CPU/OS/loader, executable format, toolchain version and complete build command. Re-run functional tests against the exact stripped/trimmed file that was measured.

## Current comparable playable baselines

| Game | Verified runnable binary | Contract and known exclusions |
|---|---:|---|
| Othello / Reversi | **229 B** — DOS COM, 8086, v29 | Human vs deterministic first-legal-move CPU; ASCII board, coordinate input, flips, forced passes, end detection and outcome. Verified by DOSBox against an independent rules oracle. |
| Japanese Shogi | **4,144 B** — Linux x86-64 freestanding one-load ELF | Human vs deterministic first-legal-action CPU; ASCII board/hands, USI move and drop input, promotion, standard piece movement and king-safe legal actions. This compact profile does not track repetition or adjudicate every tournament ending. |

The 229-byte and 4,208-byte binaries are different games, instruction sets and executable formats. They are not ranked against one another. Each game has its own proposed record definition and must be compared only with candidates implementing the same approved rules and interface.

Separate component experiments remain useful but are not playable-game records: Othello's 30-byte inline fragment / 47-byte DOS COM move selector and Shogi's 145-byte pseudo-legal board move generator are not complete games.

## Theory: reduce fixed cost before game logic

1. **Fix the contract first.** Define board, initial state, valid input, legal moves, passes/endings, promotion/drop rules, and observable output. A smaller program is not an optimization if it silently changes the game.
2. **Choose a low-overhead execution format.** For very small programs, compare flat COM/raw binaries with freestanding ELF builds. Direct OS calls avoid libc and dynamic-loader dependencies; flat binary images avoid general executable headers. Loader/firmware assumptions are still recorded.
3. **Remove decorative output.** Keep only the board symbols, necessary coordinates, current move prompt, and final result. Avoid GUI frameworks, terminal UI libraries, colors and spacing. Board legibility and user input remain part of the playable contract.
4. **Choose representations that encode rules cheaply.** Othello can compare an 8×8 bitboard implementation with a 10×10 mailbox whose sentinels eliminate repeated edge tests. Shogi can compare 9×9 compact-square arrays with a 10×13 mailbox, packed piece codes and shared move-direction tables.
5. **Share loops and state transitions.** Use one ray-walker for eight Othello directions; one legal-action path for human and CPU moves; shared movement tables for Shogi pieces; and deterministic first-legal selection instead of search. Reuse register values, condition flags, terminators and board storage only when the independent oracle confirms equivalence.
6. **Optimize the emitted machine code, not source appearance.** Compare assembler encodings, branch layout, instruction-set variants, register allocation, compiler flags, LTO, linker scripts, and metadata trimming. A compiler flag is accepted only after measuring the final file and re-running the tests.
7. **Treat architectures as separate candidates.** Primary experiments: strict 8086 DOS COM, 80186-compatible DOS COM, Z80 flat/CP-M-style binaries with declared services, and freestanding Linux x86-64. A 6502 or other target is considered only after the complete input/output contract and an independent test harness exist. Never compare a component on one platform with a full game on another.

## Game-specific tracks

### Othello

- Preserve v28 (231 B) and v29 (229 B) as immutable complete-game releases; v29 removes a redundant 2-byte jump to the next instruction.
- First inspect the assembled disassembly and optimize loops whose cost is measurable: board initialization/rendering, two-character coordinate parsing, mailbox scan, shared eight-direction ray traversal, flips and final score.
- Compare alternative mailbox cell encodings and sentinel layouts; keep the eight directional ray cases and edge cases in the independent oracle.
- Benchmark a two-bitboard implementation only if its input/output and complete game behavior are identical; lower memory use does not automatically mean a smaller executable.
- Build an 80186 and a Z80 version under the same human/CPU, pass and final-result contract before choosing the smaller architecture.
- Test full games, not just opening positions: multiple deterministic seeds, both winners, draws, forced passes, no-legal-move termination, invalid coordinates and illegal moves.

### Shogi
- Verified 4,176-byte executable: [CI run 52065245299](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52065245299); SHA-256 `${hash}`. Default GCC pass flags were 32 B smaller than the earlier explicit no-dominator/no-tail-merge profile. The terminal and full size matrix passed.

- Use the 4,496-byte trusted-generated-move terminal ELF as the current playable baseline; retain the 4,656-byte compact-UI ELF as the previous verified release. Keep the 145-byte and 209-byte DOS generators and 288-byte reduced-rule game as explicitly separate experiments.
- The compact UI uses 11-byte rows (rank plus nine piece glyphs and newline). Terminal-only trusted move application is safe because human board moves are checked against generated pseudo-legal candidates; CPU/checkmate board candidates are already generated. Then one shared first-legal-action search routine is used for both human-side no-move detection (on a copy) and live CPU reply, eliminating the separate duplicated search loop. Drop legality and king-safety checks remain active. The 4,144-byte result is tested after stripping. Its drop-candidate upper bound is exactly 523; the board-move upper bound from all physical Shogi pieces is 308.
- Next attack code size rather than only output: packed piece/square representation, mailbox stride, promoted/unpromoted encoding, shared step/ray traversal, hand storage, drop candidate generation, king-safety fast path, and USI parser/output. Validate all legal actions after each change.
- Compare 8086/80186 and Z80 versions under an identical standard-Shogi contract. The 100-byte pseudo-legal component experiment cannot substitute for the complete game.
- Regression set must cover every piece and orientation, blockers/captures, promotion and mandatory promotion, hand demotion, drops, nifu, dead ranks, uchifuzume, king safety/check evasion/checkmate, and independent full-game transcripts. Repetition and tournament adjudication are reported as explicit scope exclusions until implemented.

## Experiment protocol

For each proposed change:

1. Create a named branch/candidate; keep the prior release immutable.
2. Record the hypothesis and predicted code-size effect before editing.
3. Build a release binary and a separate test/instrumentation binary if needed.
4. Run independent unit, randomized-position and full-game oracle tests.
5. Strip/trim only metadata that the declared loader does not require, then run the exact final binary again.
6. Record file size, SHA-256, disassembly, runtime assumptions, toolchain and CI run. Reject a smaller candidate if any required behavior fails.
7. Keep failed experiments and their measurements in chronological logs; do not delete them or retrospectively relabel component code as a game.

## Guinness submission boundary

The working titles are provisional:
- “Smallest executable computer program that plays standard Othello/Reversi.”
- “Smallest executable computer program that plays standard Japanese Shogi.”

Guinness World Records must approve the title and issue title-specific rules before an attempt can be called official. The approved rules determine the supported behavior, measured artifact boundary, platform/dependency treatment, and evidence. Do not assume the published 354-byte chess-program result is a directly comparable byte benchmark for either game.

Prepare source and build instructions, exact candidate binaries and hashes, reproducible CI, independent test corpus, full-game recordings, platform/dependency disclosures, and independent witnesses as required by the official guidelines. Status vocabulary remains: experimental, reproduced, submitted, approved/certified. Only Guinness can grant the latter statuses.
