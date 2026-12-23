# MINI-SHOGI

A research project to develop an extremely small, verifiable Shogi program.

The long-term objective is to propose a clearly defined Guinness World Records title for the smallest Shogi-playing program and, if accepted, establish the record. The existence or acceptance of such a title is not assumed.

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

The detailed chronological record of work, changed files, implementation decisions, user-reported build results, corrections, and outstanding tasks is maintained in [docs/development-log.md](docs/development-log.md).

The provisional record scope is documented in [docs/record-definition.md](docs/record-definition.md).

## Current status

The C11 baseline initializes and displays the standard 9×9 starting position, including the standard rook and bishop files. A pseudo-legal board move generator is implemented for all piece types, including promoted pieces. Board-move application transfers captured pieces into the mover's hand after demotion and switches the side to move. Geometric square-attack and king-in-check queries are implemented, and board moves that leave the mover's king in check are rejected. Optional and mandatory promotion are implemented for all six promotable piece types. The combined initial-position, movement, capture, check, self-check, promotion, and basic drop tests pass in GitHub Actions on macOS and Ubuntu; a Linux AddressSanitizer/UndefinedBehaviorSanitizer job also passes. Drop handling enforces hand availability, empty destinations, nifu, dead-rank restrictions, and king safety. Uchifuzume is enforced. Legal-action enumeration now checks board moves (with and without promotion) and drops, and checkmate is reported when the side to move is checked with no legal response. The movement, capture, promotion, check, drop, and checkmate tests pass in GitHub Actions on macOS and Ubuntu, with Linux sanitizer checks also passing. The starting rook/bishop squares are now checked against the Japanese Shogi Association's published diagram. The latest full suite has not yet been reported as run on the user's local Mac. Repetition/sennichite, perpetual check, impasse, declaration wins, and a move-playing command-line protocol remain unimplemented.

No record has been established, and the rules-complete implementation has not yet been verified.

## License

To be decided before public contributions or reuse.
