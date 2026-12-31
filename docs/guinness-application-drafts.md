# Guinness World Records — application drafts for Othello and Shogi

**Status: draft only.** No application has been submitted, no title has been approved, and neither result is a Guinness-certified record. These are two independent proposals; their byte counts must never be combined or ranked against each other.

## Why two proposals?

Each proposal concerns a different game with its own rules, implementation and benchmark. A single record must have one clear variable. The proposed variable for each game is the byte length of one complete runnable game executable. Guinness decides whether either title is sufficiently distinct from its existing records and defines the official measurement boundary.

Guinness's public criteria include objective measurability, repeatability, standardisation, verifiability, one clear variable and sufficient distinction from existing titles. A public web search is not a substitute for checking the complete, logged-in record database.

## Proposal A — Othello / Reversi

### Proposed title (wording subject to GWR approval)

**Smallest executable computer program for a complete human-versus-computer game of Othello (Reversi).**

### Application description

The proposed record measures the size, in bytes, of one executable file that plays a complete human-versus-computer game of Othello/Reversi from the standard 8×8 initial position. The player enters one byte per square using the documented mapping (`'0'` through `'o'`, 64 square codes) in a text-only DOS interface. The board is emitted as direct CP437-compatible console bytes. The computer selects a legal move using a deterministic first-legal-move policy. The game applies all required flips in eight directions, rejects illegal moves, handles forced passes, ends when neither side has a legal move, and reports the final result. No graphical interface or strong AI search is required by this proposed engineering contract.

### Reproduced candidate

- Release: **190 bytes**, flat Intel 8086 DOS COM, v46.
- SHA-256: `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`.
- Source: `programs/othello/dos8086/othello_game_v46.asm`.
- Build: `programs/othello/dos8086/build-game-v46.sh`; NASM `-f bin`.
- Original full-game verification: [GitHub Actions run 52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467); the integrated branch adds a dedicated reproducible workflow.
- Tests: all 256 possible input byte values, 64 square encodings, AAM/AAD mapping, CP437 output assumptions, and four complete DOSBox games; both winners, draw, forced pass, final-board and pass-count comparison, and illegal input rejection.

The 440-byte test-only image includes file-input/result-dump instrumentation. It is not the 190-byte release and is not part of the size claim.

### Runtime and boundary disclosure

The measured file is the 190-byte COM image, including its executable instructions and embedded mapping/output data. It uses a one-byte square input code and compact direct console output. It runs under a DOS COM environment and uses DOS services. The DOS COM startup/runtime assumptions are not included as executable bytes and must be disclosed. DOSBox is used for automated verification, but is not included in the measured file. The executable is not a bare-metal program and must not be described as independent of DOS. Guinness must decide whether this operating-system/runtime profile and its file boundary are eligible.

The 47-byte and smaller Othello move selectors, and the 30-byte inline fragment, are not complete playable games and are excluded.

The 190-byte candidate supersedes the earlier 224-byte v32 coordinate-input game. The complete-game selector/fragments at 30–47 bytes are excluded because they are not independently playable programs.

## Proposal B — Japanese Shogi

### Proposed title (wording subject to GWR approval)

**Smallest executable computer program that plays Japanese Shogi from the standard initial position.**

### Application description

The proposed record measures the size, in bytes, of one runnable program that starts from the standard Japanese Shogi initial position and supports a text-only human-versus-computer game. The player enters moves and drops using a documented USI-style notation. The program maintains the board and both players' hands, applies captures and promotion, validates legal piece movement, checks king safety, and returns a deterministic first-legal-action response. Human board moves are checked against generated pseudo-legal moves before the compact terminal profile uses a trusted generated-move application path for computer candidates. A graphical interface or strong search engine is not part of the proposed engineering contract.

### Reproduced candidate

- Release candidate: **3,904 bytes**, stripped and metadata-trimmed one-load Linux i386 ELF32 ET_EXEC.
- SHA-256: `853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f`.
- The previous **4,144-byte Linux x86-64** candidate remains available as a native 64-bit alternative; SHA-256 `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`.
- Source: `programs/shogi/terminal/tiny_terminal.c` with the shared rules engine.
- Compiler/build: GCC 15.2.0; `-m32 -march=i386 -Oz -flto -fjump-tables`; freestanding, `-nostdinc`, no C library, multilib libc headers, runtime library or dynamic loader; direct Linux i386 `int 0x80` system calls.
- Independent interaction and ELF32/size verification: [GitHub Actions run 52891853558](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52891853558). Native x86-64 alternative: [run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778).

The 10-profile i386 compiler/ABI matrix measured `-Os`, no-LTO, inlining,
frame-pointer, `-mregparm=3`, dominator/tail-merge, and jump-table options.
The selected `-fjump-tables` build emits an indexed dispatch table for the
piece-kind `switch` in `src/movegen.c`, removing enough conditional-branch
code to save 40 bytes against the 3,944-byte no-jump-table profile. All
matrix candidates passed the same terminal interaction tests after ELF
minimization.

### Known scope limitations

The 3,904-byte i386 profile uses a terminal-only 523-slot move-generator bound: board pseudo-legal candidates are bounded at 308 and drop candidates at 523. The existing rules test constructs the maximum 523-drop case. The terminal preconditions guarantee valid game positions and non-null generator output arrays; the general-purpose reference generators retain their defensive count checks. This compact profile starts only from the standard initial position. It does not load arbitrary SFEN positions, track repetition/perpetual-check history, or fully adjudicate every tournament ending (including full impasse conditions). These omissions are explicit. The 145-byte and other tiny Shogi programs in the repository are move generators, not complete playable games, and are excluded.

The 3,904-byte i386 candidate supersedes the 3,944-byte no-jump-table i386 baseline and the 4,144-byte x86-64 version as the smallest measured playable build; the x86-64 candidate remains the native 64-bit alternative. The i386 candidate is ELF32 ET_EXEC with one PT_LOAD segment and no undefined symbols, libc, multilib runtime or dynamic loader. Its test suite passed before stripping, after stripping and after metadata trimming in [CI run 52890894155](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52890894155). The i386 image requires a Linux kernel with i386 syscall ABI support (or IA-32 compatibility on x86-64). Guinness must determine whether this kernel dependency and architecture scope are eligible. Do not describe the candidate as bare metal or runtime-independent.

Because tournament-ending adjudication is not complete in this compact profile, the title wording and rules scope are especially subject to Guinness review. If Guinness requires full tournament Shogi, this candidate must be expanded and remeasured before an attempt.

## Proposed single-variable measurement

For each accepted title separately:

1. Measure the exact final runnable executable file, in bytes, using the boundary and platform rules specified by Guinness.
2. Include all executable code and embedded data in that file. Disclose any OS, loader, firmware, runtime, external data or service dependency.
3. Do not count source-code length, compressed ZIP size, object-file size or test harness size as the executable size.
4. Rebuild and test the exact measured artifact; retain its SHA-256 and source revision.
5. Do not compare Othello's DOS COM bytes directly against Shogi's Linux ELF bytes. The games and runtime profiles are separate title proposals and any cross-platform comparison must follow the official GWR rules.

The above is our proposed methodology, not an official GWR measurement rule.

## Evidence package already available

- Public source code and versioned development logs.
- Reproducible build scripts and CI workflows.
- Exact release hashes and file sizes.
- Independent reference-rule test implementations.
- Complete-game or interaction test output.
- Runtime, OS, ISA, executable-format and compiler/assembler disclosures.
- Historical candidate versions retained for comparison.

If Guinness accepts either title, collect any extra items in the title-specific evidence checklist. This may include continuous video, independent witnesses, additional test positions, or a different executable build procedure; do not assume these are sufficient or complete until official guidelines arrive.

## Application procedure

1. Search Guinness's logged-in record database for the closest existing titles, including computer-program and board-game software categories.
2. If no matching title is available, submit each candidate as a **separate new-title proposal** through the official Guinness application process.
3. Provide the description, what/where/why/how, exact candidate data, source and reproducible evidence, and disclose the limitations above.
4. Wait for Guinness to accept or reject the title and issue its specific Record Guidelines and evidence checklist.
5. Only then freeze the record contract and produce the final attempt/evidence set.

Official references:
- [Guinness criteria for a record title](https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title)
- [Guinness FAQs, including title approval and similarity to existing records](https://www.guinnessworldrecords.com/records/faqs)
- [How Guinness measures records and issues title-specific guidelines](https://www.guinnessworldrecords.com/records/how-are-records-measured)
- [Official application process in Japanese](https://www.guinnessworldrecords.jp/records/the-application-process)
- [Individual application process](https://www.guinnessworldrecords.com/contact/application-enquiry)

**Current status:** both projects are reproducible engineering candidates. Neither has been submitted, approved or certified by Guinness World Records.


## Applicant age, review and evidence notes (official guidance checked 2026-12-27)

The Japanese GWR application page says an applicant should log in/register, search the record database, and use the new-title proposal action when no matching title exists. If the proposal is accepted, GWR sends the title-specific Record Guidelines and next-step information. The published standard review time is up to 20 weeks; it may take longer when application volume is high. Do not attempt a formal record measurement until the official guidelines arrive.

The Japanese FAQ states that children can submit record ideas, including new-title proposals. GWR also applies age restrictions to some titles: under-16 participants cannot attempt categories it considers unsuitable for minors. The general FAQ says a person under 13 needs a parent or guardian to create an account and submit on their behalf. The age policy is title-specific; GWR decides whether a software-program record has any age restriction. Check the notice displayed in the account for each proposed title before submitting, and involve a parent/guardian in reviewing the application and evidence plan.

The Japanese evidence guidance states that a cover letter is required for every record submission and ordinarily requires certificates from **two independent witnesses**. It may require expert witnesses depending on the title. The accepted title's own guidelines and evidence guide take precedence over this general overview. For a software-size record, ask GWR whether the witnesses must observe the build, the measurement, the functional demonstration, or all three, and whether screen recording / source review / reproducible builds are additionally required.

Official Japanese references:
- Application process: https://www.guinnessworldrecords.jp/records/the-application-process
- Frequently asked questions (including children and age restrictions): https://www.guinnessworldrecords.jp/records/faqs
- Evidence collection and submission (cover letter and two independent witnesses): https://www.guinnessworldrecords.jp/records/how-to-collect-and-submit-evidence
- Record acceptance criteria: https://www.guinnessworldrecords.jp/records/what-makes-a-guinness-world-records-record-title

These are general published procedures. The application must not claim that a proposed Othello or Shogi title is accepted, that the current binaries satisfy official GWR rules, or that the evidence package is complete until GWR issues the title-specific guidelines.
