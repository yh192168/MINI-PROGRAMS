# Record and program definition (provisional)

**Status:** Draft for engineering discussion. This is not a Guinness World Records-approved title or set of rules.

## 1. Proposed record title

"Smallest executable computer program that plays Japanese Shogi from the standard initial position"

The title wording is provisional. Guinness World Records must review and approve the title, eligibility criteria, evidence requirements, and measurement method before any attempt can be represented as an official record attempt.

### Existing related title and approval risk

As checked on 2026-12-23, the Guinness World Records public page for **Smallest chess computer program** lists Alejandro García and a result of **354 bytes**, achieved on 23 September 2022: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme. The page also states that records can change daily and are not immediately published online, so 354 bytes must be described as the result currently displayed on that page, not guaranteed to be the live target.

The public GWR page currently displays 354 bytes (last checked 2026-12-30) but does not explain what exactly that figure counts: for example, source text, assembled machine-code image, executable file, or code plus data. The current MINI-SHOGI benchmark counts the stripped executable file length for specific ELF and Mach-O builds. These are engineering measurements only and **must not be compared numerically with the published 354-byte figure as if they used the same measurement rule**. An official GWR guideline is needed to define the measured artifact, permitted platform, included data/runtime, and verification procedure.


There are also community sources that refer to ChesSkelet figures of 268/269
bytes, 352 bytes and 377 bytes. Those sources do not establish a matching
measurement method or prove that any of those figures is the officially
certified result. The present specification therefore treats 354 bytes as
the value currently displayed on the official Guinness page and flags the
underlying counted artifact as unknown. See [the prior-art research](prior-art-and-techniques.md#conflicting-small-chess-byte-claims-keep-official-and-community-figures-separate).



GWR's public criteria require a title to be measurable, breakable, standardisable, verifiable, and based on one variable. Its FAQ additionally requires a proposed title to be substantially different from an existing record; where an idea is similar, GWR may ask the applicant to attempt the existing title instead. Whether a Shogi-specific title is sufficiently distinct is therefore an open approval question, not something this repository can decide. GWR says that after a proposal is accepted, it issues title-specific guidelines describing the rules, measurement method, and evidence requirements. The proposed Shogi title remains unapproved.

References:
- Existing chess title and displayed result: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- Title acceptance criteria: https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title
- FAQ, including similarity to existing titles: https://www.guinnessworldrecords.com/records/faqs
- Measurement guidance: https://www.guinnessworldrecords.com/records/how-are-records-measured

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

Game-ending coverage is now partially implemented and specified separately. Fourfold repetition and single-side perpetual-check classification are reconstructed during USI position replay. The engine also evaluates entering-king declaration outcomes and detects the 500-move impasse point after check has ended. The both-sides-perpetual-check edge case, agreement-based earlier impasse, 27-point event variants, resignation handling, and complete tournament adjudication remain open. See [docs/game-ending-rules.md](game-ending-rules.md) and [docs/repetition.md](repetition.md). A candidate must not claim complete tournament-rule coverage until the remaining rules are resolved and independently tested.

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

The initial reproducible CI size baseline and measurement script are maintained in [docs/size-measurement.md](size-measurement.md). Results are reported separately for each OS, architecture, compiler, and executable format.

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

## Component measurements versus a Shogi-playing program

The 20-byte Z80, 21-byte Z80 and SM83, 22-byte Intel 8080, 28-byte MOS 6502
subroutines, and the 27-byte, 45-byte, 61-byte and 75-byte 8086 COM-format payloads in
[the microcomponent size matrix](microcomponent-size-matrix.md) are engineering
component measurements only. They do not satisfy the
standalone-program criteria above: they require a caller to prepare a board
and/or select a source piece and provide masks/vector pointers, and they omit
the complete Shogi rules and multi-ply game interface. Their caller setup,
board construction, loader and platform services are not included in those
component sizes. The 8086 preloaded images are executed as COM-format entry
payloads in the test harness; they are not callable routines returning to an
arbitrary application. They must not be described as a 20-byte, 21-byte, 22-byte, 27-byte, 28-byte, 45-byte,
61-byte or 75-byte complete Shogi computer program, nor compared directly
with the published 354-byte chess entry as a record claim.

A future record candidate must include all code and data needed by the
approved specification in the exact runnable artifact. Helper results can
guide implementation, but the record size is the complete final executable
plus any required assets or runtime components according to Guinness's
eventual written measurement rules.

## 7. Open decisions

The protocol choice is resolved: the project uses a documented USI core subset. The current implementation is not yet fully USI-feature-compatible; see `docs/usi-protocol.md`.

A dynamic history module detects fourfold repetition and identifies a single side that gave check on every move in the repetition interval. USI `position ... moves` replay reconstructs this history. Protocol integration tests cover a fourfold repetition draw and a legal single-side perpetual-check loss; a debug-only `result` command reports the classification, while the GUI remains responsible for standard game adjudication. See `docs/repetition.md` and `docs/usi-protocol.md`. The both-sides-perpetual-check edge case remains unresolved.

The following decisions must still be resolved before implementation is considered specification-complete:

1. Target platform and architecture for the primary record attempt.
2. Exact treatment of both-sides-perpetual-check, agreement-based earlier impasse, event-specific 27-point variants, resignation, and complete tournament adjudication. Fourfold repetition, single-side perpetual-check detection, entering-king declaration evaluation, and mechanical 500-move impasse-candidate detection are implemented and tested. The code does not verify whether either player still has a mating prospect, so it is not a full impasse arbiter.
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
- fourfold repetition, single-side perpetual-check, entering-king declaration thresholds, and the 500-move impasse/check-delay boundary;
- agreement-based impasse and tournament-specific variants when their target rules are fixed;
- full-game transcripts checked by an independent Shogi rules implementation.

A small executable is not a valid record candidate unless its behavior can be independently verified.


## 9. Standard-start-only experimental candidate

An optional compile-time profile, `MINI_SHOGI_STARTPOS_ONLY`, disables arbitrary SFEN position loading while preserving standard start-position setup, USI move replay, legal move generation, and legal move output. This profile is measured separately and must not be confused with the full-SFEN candidate. Its eligibility depends on whether Guinness accepts a record definition limited to games beginning from the standard initial position. No such scope has been approved. Measurements and CI evidence are recorded in [docs/size-measurement.md](size-measurement.md).

## 8. Impasse boundary scope

The implementation detects the mechanical 500-move boundary only when at least one king is in the opponent's three-rank camp and the side to move is no longer in check. The Japanese Shogi Association's Article 9 also requires the practical condition that neither side has a mating prospect. This cannot be established by the current deterministic legal-move engine, so the debug output is an `impasse-candidate`, not an independently adjudicated official result. See the official rules: https://www.shogi.or.jp/match/taikyoku_rules/.


## 10. Latest measurement and submission status

The current measured profile is 4,144 bytes, SHA-256 `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`. It uses a shared first-legal-action search routine both to detect the human side's available legal moves (on a copied position) and to select/apply the CPU response; this removes a separate duplicated search function. Human board moves are checked against generated pseudo-legal candidates before the trusted terminal-only application path is used. The trusted flag is not enabled in the standard reference engine. The exact stripped file passed [terminal CI run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778). The earlier 4,176-byte default-GCC shared-search, 4,208-byte shared-search, 4,496-byte trusted-generated and 4,656-byte compact-UI variants remain historical tested candidates. The current terminal-only profile proves the 523-slot maximum for both board moves and drops and removes three repeated count checks; the generic move-generation API retains defensive checks. Its result is recorded in `programs/shogi/terminal/README.md` and `programs/shogi/terminal/DEVELOPMENT-LOG.md`. The 100-byte pseudo-legal generator target and other component sizes are not complete-game results. The exact candidate used GCC 15.2.0 with default pass settings; unstripped size 5,816 bytes; final stripped and section-metadata-trimmed ELF 4,144 bytes.

The proposal has not been submitted or approved. The next formal step is to search Guinness's logged-in database and, if no matching title exists, submit a new-title proposal. Only after acceptance should the exact official rules and evidence checklist govern the final candidate and record attempt.
