# Record and program definition (provisional)

**Status:** Draft for engineering discussion. This is not a Guinness World Records-approved title or set of rules.

## 1. Proposed record title

"Smallest executable computer program that can play standard Japanese Shogi"

The title wording is provisional. Guinness World Records must review and approve the title, eligibility criteria, evidence requirements, and measurement method before any attempt can be represented as an official record attempt.

## 2. What counts as a Shogi-playing program?

The candidate must:

1. Start as a standalone executable on the declared target platform.
2. maintain a standard 9×9 Shogi position, including both players' hands and the side to move;
3. accept a legal position and produce one legal move for the computer-controlled side;
4. reject or safely handle malformed input and positions with no legal move;
5. implement the standard movement, capture, promotion, and drop rules, including check legality and the pawn-drop-mate prohibition;
6. play a complete game against a human or another program, rather than merely print a preselected move.

The initial engine may use a simple deterministic move-selection policy. Strong play is not a requirement of this engineering definition; legal and complete play is. Whether this scope is sufficient for an official record must be confirmed with Guinness World Records.

## 3. Proposed interaction protocol

To avoid counting a graphical interface or external UI framework, the first candidate will use a documented text interface.

- Input: a position in a documented notation, followed by a request for the computer's move.
- Output: exactly one legal move in a documented notation, or a documented terminal/error response.
- The process must be able to continue for multiple plies in one game.
- The protocol, encoding, and examples will be published in this repository.

The project has selected a documented USI core subset. Its supported commands and limitations are specified in [docs/usi-protocol.md](usi-protocol.md). Protocol size overhead will be measured separately during executable-size optimization.

## 4. Rules scope

The implementation target is standard Japanese Shogi, not Mini Shogi, variants, or a reduced-piece game.

Required core rules:

- 9×9 board, standard initial position, and standard piece set;
- movement and capture for all piece types;
- promotion zones, optional and mandatory promotion;
- captured pieces changing ownership and entering the capturer's hand unpromoted;
- legal drops and all drop restrictions;
- check detection and prohibition of moves that leave one's own king in check;
- checkmate and no-legal-move handling;
- nifu (no two unpromoted pawns on one file);
- dead-rank drop restrictions;
- uchifuzume (pawn-drop mate prohibition).

Game-ending and adjudication rules need a separately documented decision before the final claim. In particular, the project must specify how it handles sennichite (fourfold repetition), perpetual check, impasse/jishogi, resignation, and declaration wins. A candidate must not claim full tournament-rule completeness until these are implemented and tested.

## 5. Primary size metric

**Proposed metric:** byte length of the final executable file on the declared target platform.

The measurement report must state:

- operating system and version;
- CPU architecture and executable format;
- compiler, assembler, and linker names and exact versions;
- complete build command and flags;
- whether the executable is stripped;
- exact file-size command or measurement method;
- whether any external runtime libraries, data files, or helper programs are required.

The executable must be measured in its final submitted form. The report must not substitute source-code size, compressed archive size, or an in-memory measurement for executable file size.

Secondary measurements (reported separately):

- source bytes and source line count;
- stripped and unstripped executable sizes;
- peak runtime memory;
- dependencies and data-file sizes.

## 6. Fairness and reproducibility

- The same rules and interface requirements must apply to every candidate compared.
- All source files, build instructions, tests, and measurement scripts must be public.
- A clean build must reproduce a working executable.
- The exact executable submitted for measurement must be archived and identified by a cryptographic hash.
- Compiler-specific tricks are allowed only if they are documented and the resulting executable remains independently runnable and verifiable.
- No precomputed opponent moves, remote service, hidden helper executable, or undeclared external data may be used.

## 7. Open decisions

The protocol choice is resolved: the project uses a documented USI core subset. The current implementation is not yet fully USI-feature-compatible; see `docs/usi-protocol.md`.

A dynamic history module detects fourfold repetition and identifies a single side that gave check on every move in the repetition interval. USI `position ... moves` replay reconstructs this history. Protocol integration tests cover a fourfold repetition draw and a legal single-side perpetual-check loss; a debug-only `result` command reports the classification, while the GUI remains responsible for standard game adjudication. See `docs/repetition.md` and `docs/usi-protocol.md`. The both-sides-perpetual-check edge case remains unresolved.

The following decisions must still be resolved before implementation is considered specification-complete:

1. Target platform and architecture for the primary record attempt.
2. Exact treatment of the both-sides-perpetual-check edge case, impasse, and declaration wins. Fourfold repetition and single-side perpetual-check detection are implemented and reconstructed during USI move replay.
3. Whether the official title measures only executable bytes or includes required runtime assets.
4. Whether Guinness World Records accepts a deterministic legal-move player as a qualifying Shogi-playing program.

## 8. Verification plan

The test suite should include:

- initial-position legal move count and known reference positions;
- movement and capture tests for every piece;
- promotion and mandatory-promotion cases;
- hand and drop tests, including nifu and dead-rank restrictions;
- check, check evasion, self-check rejection, and checkmate;
- uchifuzume and legal pawn-drop non-mate cases;
- game-ending and repetition cases once their rules are specified;
- full-game transcripts checked by an independent Shogi rules implementation.

A small executable is not a valid record candidate unless its behavior can be independently verified.
