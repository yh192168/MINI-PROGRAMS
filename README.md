# MINI-SHOGI

A research project to develop an extremely small, verifiable Shogi program.

The long-term objective is to propose a clearly defined Guinness World Records title for the smallest Shogi-playing program and, if accepted, establish the record. The existence or acceptance of such a title is not assumed. Research on prior compact chess projects and transferable implementation techniques is summarized in [docs/prior-art-and-techniques.md](docs/prior-art-and-techniques.md).

## Project dashboard

A simple Japanese overview, progress report, and optimization status page is published through GitHub Pages:

- https://yh192168.github.io/MINI-SHOGI/

The page distinguishes measured whole-executable sizes from decoder-only experiments and documents the reduced scope of experimental candidates.

## Project principles

- **Correctness before compression:** establish a rules-correct baseline before reducing its size.
- **Reproducible measurement:** publish the compiler, version, flags, target platform, binary format, and exact byte-counting method.
- **Independent verification:** provide tests, sample positions, and instructions that allow another person to build and verify the program.
- **No hidden dependencies:** keep the executable self-contained where practical and document any runtime requirements.
- **Preserve every optimization:** benchmark each change against the same test suite and retain a readable reference implementation.

## Proposed initial scope

The first milestone is a compact command-line program with a documented input/output protocol. The rules specification must cover:

- 9×9 board and all standard pieces
- legal movement, captures, promotion, and promotion zones
- drops from hand, including drop restrictions
- check, checkmate, and illegal self-check
- pawn-drop mate prohibition (uchifuzume)
- position state needed to determine repetition (sennichite)

The exact competition scope and treatment of repetition, impasse (jishogi), time controls, and adjudication must be fixed before claiming that the program implements all Shogi rules.

## Measurement policy

The primary candidate metric is the size in bytes of the final executable file produced by a documented, reproducible build. We will also record:

- source-code size
- executable size before and after stripping, where applicable
- compiler and linker versions
- build flags and target architecture
- runtime memory use (secondary metric)

A record claim must specify exactly what is counted. Source size, compressed archive size, and executable size are different metrics and must not be conflated.

## Development milestones

1. Define the rules and record-measurement protocol.
2. Build a readable, testable C11 reference engine.
3. Verify move generation and game-state handling.
4. Reduce executable size without changing behavior.
5. Create reproducible builds and independent verification materials.
6. Research Guinness World Records application requirements and submit a proposed title for review before treating it as an official record category.

## Repository layout

- `src/` — implementation
- `tests/` — correctness tests and test positions
- `docs/` — rules, design decisions, development history, and measurement protocol
- `bench/` — build scripts and size reports

## Development history

The detailed chronological record of work, changed files, implementation decisions, user-reported build results, corrections, and outstanding tasks is maintained in [docs/development-log.md](docs/development-log.md). Executable-size methodology and the first reproducible CI measurements are documented in [docs/size-measurement.md](docs/size-measurement.md). The JSA-based entering-king declaration and 500-move impasse rules are specified in [docs/game-ending-rules.md](docs/game-ending-rules.md).

The provisional record scope is documented in [docs/record-definition.md](docs/record-definition.md). The supported USI command subset is specified in [docs/usi-protocol.md](docs/usi-protocol.md). Repetition-history design, USI replay integration, and verification coverage are documented in [docs/repetition.md](docs/repetition.md).

## Current status

The C11 reference engine initializes the standard 9×9 starting position, with the rook/bishop files checked against the Japanese Shogi Association's diagram and the standard SFEN start position. It generates pseudo-legal moves for every piece, applies legal board moves with capture demotion, enforces promotion/mandatory promotion, detects checks, rejects self-check, validates drops (including nifu and dead-rank restrictions), enforces uchifuzume, and detects checkmate. The executable now implements a documented USI core subset: `usi`, `isready`, `usinewgame`, `position startpos`, `position sfen`, move replay, and deterministic `go`/`bestmove`. SFEN and USI move notation have unit tests; the executable protocol has integration tests. The full test suite and build pass in GitHub Actions on macOS and Ubuntu, with a Linux AddressSanitizer/UndefinedBehaviorSanitizer job also passing. The public pseudo-legal move generator validates null positions and side-to-move values and supports safe count-only calls. A fixed-seed multi-ply state-integrity test checks material conservation and king counts; it explicitly requires captures, promotions, and drops to occur in the test path. The engine chooses the first legal action in generator order and does not perform evaluation or game-tree search. A dynamic game-history module detects fourfold repetition and classifies a single perpetual-checking side. USI `position startpos ... moves` and `position sfen ... moves` replay rebuilds this history and exposes the result through the debug-only `result` command. Protocol integration tests verify both an ordinary fourfold-repetition draw and a legal repeated rook-check/king-escape cycle classified as a Black perpetual-check loss. The both-sides-perpetual-check edge case is intentionally left unresolved. The engine now preserves SFEN move numbers, evaluates entering-king declarations under the JSA's published 31-point/24-point thresholds, and detects a mechanical 500-move impasse candidate only after an entering king and after any checking sequence has ended; it does not establish whether either side still has a mating prospect. These rule functions are covered by dedicated unit tests and debug protocol tests. Earlier agreement-based impasse decisions, 27-point event variants, full tournament adjudication, and full USI feature compatibility remain incomplete. The full test, history, rule, and protocol suites pass in hosted macOS and Ubuntu jobs and a Linux ASan/UBSan job.

The smallest measured **playable-engine profile** is a separate Linux x86-64 freestanding build using an 11-column Shogi mailbox/sentinel board: 13,000 stripped bytes, statically linked with no C library dependency. It is restricted to standard-start move replay, omits history and move-number adjudication, and is not portable to macOS. A separate **100-byte size experiment** now targets DOS COM flat binaries written in x86 assembly and assembled by NASM; the 80186-compatible path is the size target, with strict 8086 retained for comparison. Its starting baseline is a **209-byte DOS 8086 pseudo-legal move generator**, not a playable Shogi engine. The platform choice and scope boundaries are documented in [docs/100-byte-target.md](docs/100-byte-target.md). It outputs 30 fixed move pairs and uses a 130-byte mailbox workspace; it initializes CX and clears DF on entry, but has no drops, promotion handling, king-safety filtering, interactive I/O, or move selection and is not a playable Shogi engine. These categories are not like-for-like. The general full-SFEN engine remains 18,192 bytes on Linux and 34,272 bytes on macOS; see [docs/size-measurement.md](docs/size-measurement.md) for exact hashes, compiler flags, and scope. The latest full-SFEN measurements are 18,192 stripped bytes on Linux x86-64 and 34,272 bytes on macOS arm64. A separate standard-start player profile omits arbitrary SFEN input, in-process repetition history, and move-number tracking while preserving legal move generation and USI move-list replay; it measures 18,192 bytes on Linux and 34,000 bytes on macOS. The reduced profile uses 523-entry move/drop buffers, verified by the full test suites on both platforms. A two-byte packed Move layout is also tested; it reduces candidate-array stack use but does not reduce stripped executable size. It does not support arbitrary SFEN input and relies on its GUI for repetition and game-end adjudication. See [docs/size-measurement.md](docs/size-measurement.md) for exact compiler flags, hashes, dependency details, and scope limitations. No record has been established, Guinness has not approved the proposed Shogi title, and full tournament-rule completeness has not been verified.

## License

To be decided before public contributions or reuse.
