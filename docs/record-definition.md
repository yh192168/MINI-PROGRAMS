# Record and program definition (provisional)

**Status:** Draft for engineering discussion. This is not a Guinness World Records-approved title or set of rules.

## 1. Proposed record title

"Smallest executable computer program that can play standard Japanese Shogi"

The title wording is provisional. Guinness World Records must review and approve the title, eligibility criteria, evidence requirements, and measurement method before any attempt can be represented as an official record attempt.

### Existing related title and approval risk

As checked on 2026-12-23, the Guinness World Records public page for **Smallest chess computer program** lists Alejandro García and a result of **354 bytes**, achieved on 23 September 2022: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme. The page also states that records can change daily and are not immediately published online, so 354 bytes must be described as the result currently displayed on that page, not guaranteed to be the live target.

The public GWR page does not explain what exactly the 354-byte figure counts: for example, source text, assembled machine-code image, executable file, or code plus data. The current MINI-SHOGI benchmark counts the stripped executable file length for specific ELF and Mach-O builds. These are engineering measurements only and **must not be compared numerically with the published 354-byte figure as if they used the same measurement rule**. An official GWR guideline is needed to define the measured artifact, permitted platform, included data/runtime, and verification procedure.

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


## 10. Competitive research: compact chess programs and the proposed Shogi distinction

Research checked on 2026-12-23:

### Guinness-listed chess example

The public Guinness World Records page for **Smallest chess computer program** lists Alejandro García, **354 bytes**, achieved on 23 September 2022 in Boadilla del Monte, Spain:

- https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme

The public page supplies the number and achievement date, but does not publish the target CPU, executable format, exact artifact measured, supported chess rules, or measurement procedure. The displayed 354-byte result is therefore a verified public listing, not enough information to define a directly comparable engineering benchmark.

### Independent compact-chess projects

These are useful technical references, but their authors' published sizes and feature scopes are not Guinness measurements:

- **LeanChess** publishes a 288-byte DOS COM edition, 292-byte BIOS edition, and larger editions. Its own feature list explicitly says the 288-byte class omits input validation, the pawn's two-square advance, promotion, en passant, castling, checkmate/stalemate detection, repetition, and the fifty-move rule. It is an excellent example of platform-specific 8086 assembly and UI minimisation, but it is not a full-rules chess benchmark. Source: https://leanchess.github.io/
- **Toledo Atomchess** documents 352-byte COM / 356-byte bootable editions, and a 326-byte HACK version. The author states that the small Atomchess version omits promotion, castling, and en passant; the separate Atomchess Reloaded implementation supports full chess moves and is substantially larger. Source: https://github.com/nanochess/Toledo-Atomchess
- **Super Micro Chess Engine** publishes both very small simplified variants and a 583-byte assembly version described by its author as supporting full FIDE rules. It also documents a compact C-source branch. These are author-published engineering claims, not independently verified Guinness results. Source: https://smmax.sourceforge.net/

The important lesson is not to copy a headline byte count. Tiny chess projects obtain much of their size by narrowing rule coverage, simplifying input validation, using a bare COM/BIOS target, or removing UI. MINI-SHOGI must report those dimensions separately and must not claim a full Shogi implementation for a reduced-scope profile.

### Why a Shogi-specific title may be materially distinct

Shogi is not merely chess played on a differently sized board. Standard Shogi has a 9×9 board, captured pieces change ownership and enter the capturer's hand, pieces can be dropped back onto the board, promotion has different conditions, and the rules include Shogi-specific drop restrictions such as nifu and uchifuzume.

The proposed distinction from the existing chess title is therefore the **game and its required rule system**, not merely a different processor or operating system. The record definition should require a program to generate legal moves for standard Shogi, including captures, hand management, drops, promotions, self-check prevention, nifu, dead-rank restrictions, and uchifuzume. It should be independently tested against a reference implementation. This argument improves the clarity of the proposal but does not guarantee that GWR will regard it as sufficiently different from its existing chess title.

### Recommended proposal wording for GWR review

"Smallest standalone computer program capable of playing standard Japanese Shogi"

Proposed single measurement: the byte length of the complete, independently runnable program artifact that satisfies the official Shogi-rule and interaction requirements. The application must ask GWR to define whether the measured artifact is a raw executable, a DOS-style COM image, an ELF/Mach-O file, or another format; which runtime/platform dependencies count; and whether the program must adjudicate repetition and other game endings itself.

The submission should make clear that the program is a player, not merely a move table or a stateless helper: it starts from the standard initial position, accepts an opponent's legal move, updates its own game state, and returns a legal reply. Every required rule and every omitted feature must be disclosed. A smaller snapshot-service profile may be reported as a secondary engineering experiment, but it must never be presented as the standalone record candidate.

### GWR approval and evidence are gating requirements

GWR's current published title criteria include measurability, breakability, standardisability, verifiability, one clear variable, and being substantially different from an existing title. Its FAQ says that similar suggestions may be redirected to an existing title. The Shogi-specific rules argument above is a proposal rationale only; GWR alone decides whether to approve the title.

Application route: https://www.guinnessworldrecords.com/contact/application-enquiry

Do not perform or advertise an official record attempt before the application is accepted and the title-specific Record Guidelines have been issued. Those guidelines determine the exact executable, test cases, measurement method, and evidence required. The general evidence guidance currently calls for a cover letter and at least two witnesses; GWR's title-specific instructions take precedence.

References:
- GWR chess program listing: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- GWR title criteria and FAQ: https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title and https://www.guinnessworldrecords.com/records/faqs
- GWR measurement guidance: https://www.guinnessworldrecords.com/records/how-are-records-measured
- GWR evidence guide: https://www.guinnessworldrecords.com/records/how-to-collect-and-submit-evidence

## Current engineering candidate snapshot (2026-12-23)

The smallest currently verified standalone player artifact in this branch is 3,457 bytes: a statically linked Linux i386 ELF32 executable with one PT_LOAD segment and no section-header table. It runs a custom two-byte move/drop protocol, stores the current position in-process, and returns legal replies. SHA-256: aa4e92ffb546fbdfe23076e246c4236e35137e7d26a6997c82ab120ec253fd83. Its Ubuntu CI test launches the exact no-section-header file and passes the protocol test.

This is an engineering candidate, not a claim that the title requirements are already met. It currently starts as Black only, uses a custom protocol rather than USI, and delegates clocks, repetition, resignation/agreement and tournament adjudication to an external GUI/referee. A separate 4,856-byte reduced-scope i386 USI executable is available. The 3,048-byte snapshot service is stateless and is not a standalone player. A record attempt should not be submitted as a complete standard-Shogi implementation until the exact required scope is confirmed and every required feature is covered.

### Proposed clarification to GWR

Ask GWR to determine in writing:

1. Whether a Shogi-specific title is sufficiently distinct from the existing smallest-chess-program title.
2. Whether the measured artifact must be a complete stand-alone application, or whether a documented player protocol plus a separate display/referee is acceptable.
3. Whether all standard Shogi rules and game-end adjudication must be implemented inside the counted file, including repetition and perpetual-check adjudication, entering-king declarations and impasse.
4. Whether the byte count includes the complete runnable file in its native executable format, the startup/runtime code, any external files, and any dependencies. The 3,457-byte current artifact is a Linux ELF executable, not a DOS COM file or source-code listing.
5. Which architecture, OS/emulator, input/output interface, opponent test suite, independent witnesses and evidence files are required.

A separate 16-bit DOS COM experiment is being added because COM is a headerless single-segment executable format used by historical tiny-game projects. It must be independently built and run under a DOS emulator before any COM size is reported. Its count, if successful, will be a separate format-specific benchmark and will not be compared to the Linux ELF number as though they were identical measurement conditions.

## Updated candidate and proposed claim boundaries (2026-12-23)

The current measured candidates are:

| Candidate | Bytes | What the referee must do |
|---|---:|---|
| Strict Linux i386 ELF32 player | **3,457** | May manage clocks, history and tournament adjudication, but the player independently validates incoming board moves and drops. |
| Referee-assisted Linux i386 ELF32 player | **3,105** | Must validate every incoming opponent board move and drop before sending it to the engine; must manage the game history and tournament rules outside the engine. |
| Stateless snapshot helper | 3,048 | Must supply a complete 96-byte valid position on each request; not a standalone player. |

The strict 3,457-byte player is the safer baseline for a proposal that expects the counted program itself to reject illegal opponent moves. The 3,105-byte profile is a separate, explicitly narrower referee-assisted candidate. It is only suitable if GWR's written guidelines allow the legality checker to be external to the counted artifact. The 3,048-byte snapshot helper is not a standalone player and is not the proposed record attempt.

All three are experimental engineering benchmarks. The current 3,457/3,105 byte player interface begins as Black, uses a custom binary move protocol, and outsources clocks, repetition/perpetual-check history and tournament adjudication to an external referee. Neither profile should be described as a complete tournament arbiter. The full reference engine remains the place to preserve and test the full rules.

### Proposed title text

**"Smallest standalone computer program capable of playing standard Japanese Shogi"**

This is a proposal, not an approved title. A stronger definition might require the counted artifact to accept an opponent's move, maintain its own position, and return a legal move for the other side. Before implementation is frozen, ask GWR whether its title requires all incoming-move validation and all game-ending rules to live inside the measured file, or whether a separate referee is allowed.

### Chess precedent and title distinctness

The public GWR chess listing records a 354-byte program by Alejandro García on 23 September 2022. Its public page does not reveal the complete technical measurement conditions, so the number is precedent—not a direct byte target for MINI-SHOGI.

The proposal's distinction should be standard Shogi's actual rules: 9×9 board, captured pieces entering the capturer's hand, drops, mandatory/optional promotion conditions, nifu, dead-rank restrictions and uchifuzume. A Shogi title is plausibly a distinct game-specific record, but GWR may decide it is too similar to its chess title. The applicant must not assume approval merely because Shogi is a different game.

### Evidence and repeatability plan

After GWR provides title-specific Record Guidelines, prepare:

1. The exact final executable with SHA-256 hash, raw byte count, build script and compiler/linker versions.
2. Source code and a clean, reproducible build environment; a third party should be able to rebuild and verify the same byte count.
3. A published test protocol covering the initial position, legal and illegal board moves, promotion, every drop piece, hand counts, captures, nifu, dead-rank drops, uchifuzume, self-check, checkmate/stalemate, repetition/perpetual check and any other rules GWR requires.
4. Full input/output transcripts and unedited video showing the exact program being launched and completing prescribed games/tests.
5. Independent witnesses and whatever application-specific forms GWR requires.

The current tests do not yet establish all of those points for the 3,105-byte referee-assisted candidate; in particular, its external referee contract must itself be independently verified. This is why the exact title guidelines must come before a final record attempt. A parent/guardian should help with formal application administration and the witness arrangements.

Official GWR Japanese guidance:
- Title criteria: https://www.guinnessworldrecords.jp/records/what-makes-a-guinness-world-records-record-title
- FAQ and proposal process: https://www.guinnessworldrecords.jp/records/faqs
- Application process: https://www.guinnessworldrecords.jp/records/the-application-process
