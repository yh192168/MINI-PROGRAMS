# Prior art and transferable size-reduction techniques

Research snapshot: 2026-12-23. This document compares published size claims and identifies implementation patterns that may be evaluated in MINI-SHOGI. It does not reproduce third-party source code.

## Comparable small chess programs

| Project | Published size | What is counted | Important scope |
|---|---:|---|---|
| LeanChess Barebone DOS | 288 bytes | DOS COM executable | 16-bit x86 assembly; compact UI and engine |
| LeanChess Barebone BIOS | 292 bytes | BIOS COM executable | 16-bit x86 assembly |
| LeanChess Classic DOS / BIOS | 302 / 306 bytes | COM executable | Same AI with a different UI |
| Toledo Atomchess | 352 bytes COM; 356 bytes boot sector | Assembled x86 machine code | Basic piece movement; no promotion, castling, or en passant; human moves are not validated |
| Toledo Atomchess HACK | 326 bytes COM; 330 bytes boot sector | Assembled x86 machine code | Also removes randomization, shortest-mate preference, and the normal two-square pawn advance |
| Toledo Atomchess Reloaded | 754 bytes COM; 779 bytes bootable image | Assembled x86 machine code / boot image | Validates human moves and adds castling, en passant, and promotion to queen |
| Super Micro Chess, simplified | 678 characters | C source text | Simplified chess rules |
| Super Micro Chess, full FIDE | 760 characters | C source text | Full FIDE rules |
| Super Micro Chess assembler editions | 455 / 583 bytes | DOS executable | Simplified / full FIDE versions |
| H. G. Muller Micro-Max | Under 1,200 characters | C source text | Engine, interface, and legal-move checking in one compact source |
| MINI-SHOGI freestanding mailbox profile | 13,000 bytes | Stripped ELF executable | Linux x86-64 only; 9×9 sentinel mailbox; standard starting position only; no libc, arbitrary SFEN, history, or move-number adjudication |

These figures are not directly interchangeable. They mix source characters, DOS COM files, BIOS boot images, and Linux ELF executable length. Their instruction sets, calling conventions, platform services, user interfaces, and rule coverage differ.

The Guinness World Records page currently displays 354 bytes for its “Smallest chess computer program” title, achieved on 23 September 2022. The public page does not explain the full byte-counting procedure. MINI-SHOGI must not claim equivalence with that measurement until Guinness supplies applicable guidelines.

## Published Shogi projects and comparison limits

The search for existing Shogi implementations found several useful reference projects, but no public executable-size result measured on the same basis as this repository's ELF files.

| Project | Shogi scope | Public size evidence |
|---|---|---|
| Petit Shogi / `ssp.exe` | 5×5 Petit Shogi, not standard 9×9 | The MSCA archive describes the program and its game variant, but does not publish an executable byte count. |
| GNU Shogi 1.1E, Classic Macintosh 68K | Full 9×9 board, drops, promotions, opening book, clocks | A preserved Info-Mac archive is listed as 331,193 bytes. That is the BinHex archive size, not the executable size. |
| `lighttransport/tinyshogi` | Clean-room C11 standard 9×9 engine; promotion, drops, nifu, dead-rank drops, uchifuzume, mate, repetition, perpetual-check and an entering-king profile | The public repository describes its rule scope and build process but does not publish a stripped executable-size measurement. |
| GPSFish Minimal | C++11 Shogi engine implementation for 64-bit Windows with SSE/SSE2 requirements | The public project page describes the build requirements but does not publish a comparable executable-size figure. |

The Petit Shogi program is a 5×5 variant and therefore is not a directly comparable standard-Shogi engine. GNU Shogi's 331,193-byte figure is an archive container, not the program image. The other two projects are useful implementation/rules references, but their public pages do not provide a byte count that can be compared to MINI-SHOGI's stripped ELF measurement.

No public Shogi-specific Guinness size title surfaced in this search. That is not proof that GWR has no unpublished or non-indexed related title: its FAQ says the full catalogue contains over 50,000 titles and is searchable during the application process. A proposed Shogi title must be assessed by GWR for distinctness from the existing chess-program title.

References:
- MSCA, Petit Shogi: https://www.shogi.net/mcsc/mini.html
- Systemless, GNU Shogi 1.1E archive record: https://systemless.org/gnu-shogi-11e/
- lighttransport/tinyshogi: https://github.com/lighttransport/tinyshogi
- GPSFish Minimal: https://github.com/2n0x/GPSFish-minimal
- Guinness FAQ: https://www.guinnessworldrecords.com/records/faqs

## Techniques found in the predecessor projects

### 1. Sentinel or mailbox board

Toledo Atomchess uses an 0x88-style padded board and a FRONTIER marker. LeanChess also places border cells around its board. A generated move that reaches a border marker is rejected; a sliding move stops when it reaches one. This avoids repeating coordinate-range logic for every individual step.

The exact 0x88 layout is specific to an 8×8 board and must not be copied verbatim for 9×9 Shogi. A Shogi adaptation needs a stride and enough top/bottom guard rows for the two-rank knight jump. MINI-SHOGI now has an 11-column mailbox with two guard rows above and below the nine playable rows (143 cells total). The existing 81-square Position remains unchanged; the padded board is built locally inside the pseudo-legal generator, and generated moves are converted back to the standard 0–80 square indices. On Linux x86-64, this version measured 13,000 stripped bytes compared with 13,024 bytes for the relative-direction 81-square generator. Both were tested against the same move, history, rule, and protocol suites. The mailbox is 24 bytes smaller in the freestanding candidate; the original representation remains the default reference path.

### 2. Piece-type movement tables

Atomchess and LeanChess store movement vectors in compact tables and select the vector sequence from the piece type. MINI-SHOGI already uses shared step/slide helpers and compact int8 direction tables. Its new experimental MINI_SHOGI_RELATIVE_DIRECTIONS path shares the Gold/Silver direction tables by mirroring their row direction for the opposite player.

The experiment is kept behind a compile-time option until it proves both:
- all move-generation and legal-move tests pass;
- the stripped Linux freestanding executable is smaller.

The move table must preserve Shogi-specific movement: lance rays, knight jumps, promoted minors, horse/dragon additions, promotion choices, and drop legality.

### 3. Scope-specific builds rather than silent rule removal

Atomchess documents exactly which features are removed to reach its smallest version. Its 326-byte HACK edition deliberately drops features beyond the basic 352-byte COM edition; its fuller Reloaded edition is substantially larger. Super Micro Chess similarly publishes separate simplified and full-FIDE results.

MINI-SHOGI follows the same reporting discipline but does not silently remove required rules from the reference engine. It reports separate named candidates:
- full-SFEN reference engine;
- standard-start reduced-input player;
- freestanding Linux standard-start player.

Each candidate must state which rules, input forms, and runtime facilities it does not support. A smaller restricted profile is not presented as a smaller full-rule engine.

### 4. Freestanding entry point and platform services

The historical DOS COM and boot-sector projects avoid a conventional operating-system runtime and use the platform's BIOS/DOS services directly. MINI-SHOGI applies the same high-level idea on Linux x86-64: _start plus direct read/write/exit syscalls, no C runtime, no dynamic loader, and no undefined symbols.

This is intentionally platform-specific. It is a valid engineering profile only when the Linux x86-64 execution environment is part of the declared measurement scope. It is not a portable replacement for the C11 reference engine.

### 5. Independent rules validation

The modern lighttransport/tinyshogi project is a useful Shogi rules reference rather than a size competitor. Its public repository describes a clean-room C11 9×9 engine, orthodox move legality, repetition/perpetual-check handling, and a Lean 4 formal specification with proofs for parts of its C implementation. It does not publish a directly comparable stripped executable-size result.

MINI-SHOGI should borrow the validation principle, not its large search/evaluation architecture: maintain explicit rule fixtures, add independent position/move transcripts, and avoid accepting a byte reduction unless the same rule tests still pass.

## Current MINI-SHOGI size baseline (2026-12-23)

The 13,000-byte x86-64 mailbox program described in the earlier development stage is a historical baseline, not the current minimum. The current experiments use several separately named contracts and must not be mixed into one unqualified number:

| Candidate | Verified bytes | Main scope |
|---|---:|---|
| Linux i386 ELF32, strict input | **3,457** | Standalone two-byte Shogi player; engine validates incoming board moves and drops. |
| Linux i386 ELF32, referee validates incoming board moves and drops | **3,105** | Standalone player process, but input legality is delegated to an external referee. |
| Linux i386 ELF32, trusted 96-byte snapshot service | 3,048 | Stateless move helper; caller provides the complete position on each request. Not standalone. |
| Linux i386 freestanding USI | 4,856 | Reduced-scope standard-start USI player; no arbitrary SFEN, in-process repetition history, or move-counter tracking. |
| Linux x86-64 freestanding USI | 5,272 | Same reduced-scope text protocol family. |
| DOS 16-bit COM, IA-16 GCC -O1 | 6,498 | Runs under DOSBox and passes protocol smoke tests; larger than the i386 ELF candidates. |

All ELF sizes refer to the final runnable file after symbol stripping and removal of the ELF section-header table, using the custom one-`PT_LOAD` linker script. The SHA-256 hashes, exact compiler/linker flags, profile tests and limitations are in [docs/size-measurement.md](size-measurement.md). The 3,105-byte profile assumes the external referee has already validated every incoming opponent board move and drop; it is not equivalent to the strict 3,457-byte candidate. The 3,048-byte helper is stateless and must never be described as the smallest standalone player.

The 3,457-byte strict-input executable and the 3,105-byte referee-assisted executable both start from the standard position and use a custom two-byte protocol. The current interface starts as Black and delegates clocks, repetition and tournament adjudication to an external GUI/referee. It is not a complete tournament arbiter. Full-SFEN engine functionality and the full rule/history suite are maintained separately.

Older x86-64 freestanding measurements of 13,056 bytes (plain 81-square), 13,024 bytes (relative-direction tables), and 13,000 bytes (mailbox) remain useful historical experiments. They showed the initial effect of sentinel/mailbox movement generation; later ABI, linker, and profile-specific work reduced the dedicated freestanding candidates further.

## References

- Guinness World Records, “Smallest chess computer program”: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- Toledo Atomchess project and source: https://github.com/nanochess/Toledo-Atomchess
- Toledo Atomchess design history: https://nanochess.org/chess6.html
- LeanChess project and source: https://github.com/leanchess/leanchess
- LeanChess size overview: https://leanchess.github.io/
- Super Micro Chess: https://smmax.sourceforge.net/
- H. G. Muller, Micro-Max source page: http://home.hccnet.nl/h.g.muller/max-src2.html
- lighttransport/tinyshogi: https://github.com/lighttransport/tinyshogi

The external measurements above are reproduced as published claims, not independently rebuilt measurements. No third-party implementation code is copied into MINI-SHOGI by this survey.


## New prior art and competition review (2026-12-23)

### Guinness: smallest chess computer program

The official Guinness World Records listing states that Alejandro García achieved **354 bytes** for “Smallest chess computer program” on 23 September 2022 in Boadilla del Monte, Spain. The public record page does not specify the exact executable/source artifact counted, CPU/architecture, operating environment, full rule coverage, input/output contract, or byte-measurement procedure. Consequently, the 354-byte public result is a valid historical precedent, but is not a directly comparable engineering benchmark for a Linux ELF32 Shogi player.

Official listing: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme

### Compact chess projects: what they teach and what they omit

- **LeanChess** describes 288-byte DOS COM and 292-byte BIOS editions. Its own feature notes disclose that the smallest build omits input validation, the two-square pawn advance, promotion, en passant, castling, checkmate/stalemate detection, repetition and the fifty-move rule. This is useful evidence for the value of assembly, minimal executable formats and aggressive scope definition, but not a full-rules chess comparison.
- **Toledo Atomchess** documents 352-byte COM / 356-byte bootable editions and a smaller HACK variant. The author documents omitted chess functionality in the very small editions; its more complete Reloaded implementation is a different, larger product.
- **Super Micro Chess** publishes a 583-byte assembly version described by its author as supporting full FIDE rules. This is a useful independent engineering reference, but remains an author-published size claim rather than a Guinness measurement.

Project references:
- LeanChess: https://leanchess.github.io/
- Toledo Atomchess: https://github.com/nanochess/Toledo-Atomchess
- Super Micro Chess: https://smmax.sourceforge.net/

The practical lesson is to report rule coverage and the exact artifact, not merely the smallest headline number. DOS COM, BIOS boot images and Linux ELF files have different headers, loading contracts and available platform services. Their lengths should be treated as separate profiles unless Guinness issues a common measurement rule.

### Shogi engine reference: tinyshogi

The public `lighttransport/tinyshogi` project is a useful modern rules reference: a clean-room C11 Shogi engine for the orthodox 9×9 game. It documents move legality, promotion, drops and Shogi-specific restrictions such as nifu and uchifuzume, together with repetition/perpetual-check handling and a formal Lean 4 specification for parts of the implementation. It does not publish a directly comparable tiny executable size.

Project: https://github.com/lighttransport/tinyshogi

This project is more useful as a reference for independent rule fixtures and adjudication than as a candidate to copy or compare by binary bytes.

### A separate size-and-strength arena: TinyAI

The TinyAI arena is a separate competition for chess and Shogi engines, not a Guinness record. Its published Shogi introduction dated 15 November 2026 says the Shogi ranking had four entries at that time and invites more engine submissions. The arena executes WebAssembly and counts instructions rather than relying on wall-clock speed; its public rules/article describe a 4 MiB WASM binary ceiling, a memory ceiling up to 32 MiB, and a per-move budget of four billion instructions corresponding to its nominal 100 ms reference. More memory reduces the instruction/time budget in Shogi. The companion Japanese introduction describes continuous 24/7 rated games.

References:
- https://tinyai.run/
- https://zenn.dev/tinyairun/articles/46b2c55983debf
- https://zenn.dev/tinyairun/articles/f8814b3de8715f

This suggests a useful second track: measure playing strength under identical deterministic instruction and memory budgets. Guinness would measure an approved record's defined size variable; TinyAI measures competitive engine performance. A 3,105-byte referee-assisted player is not automatically a strong engine, and a strong AI is not automatically a Guinness-size candidate.

### Guinness new-title requirements and proposal strategy

The current Japanese Guinness guidance describes requirements including objective measurability, repeatability/breakability, standardisability, verifiability, a single measurement variable and worldwide relevance. It also says a proposed title that is substantially similar to an existing record can be directed toward the existing title instead. The FAQ says new-title proposals are assessed by the Records Management Team and that specific guidelines are sent after an application is accepted.

Official Japanese sources:
- https://www.guinnessworldrecords.jp/records/what-makes-a-guinness-world-records-record-title
- https://www.guinnessworldrecords.jp/records/faqs
- https://www.guinnessworldrecords.jp/records/the-application-process

For MINI-SHOGI, the novelty argument must be the standard Japanese Shogi game and its distinctive 9×9 board, captured-piece hand, drops, promotion rules and drop restrictions—not merely a different executable format. Guinness alone decides whether this is sufficiently distinct from the 354-byte chess title. The title proposal should explicitly state the measured artifact, architecture, executable format, dependencies, required rules, input/referee contract and evidence process. Do not attempt to claim or advertise an official Guinness record until the title is accepted and its exact Record Guidelines have been followed.


### ChesSkelet: an important distinction between source length and GWR byte count

A public JavaScript port of Alex García's ChesSkelet says the original Z80 assembly source was 268 bytes and highlights its unusual piece encoding as a key compactness technique. A 2024 Computer Chess Club forum post by the port author describes the original as a 269-byte Z80 assembly chess program. The same port's README explains that it was created to preserve the original's behaviour and reports known quirks in the very shallow 1.5-ply play, including cases where it can leave its king in check. The original project site could not be independently retrieved during this review.

This 268/269-byte secondary-source claim is not the official Guinness measurement. Guinness's current public listing states 354 bytes. The 268/269 figures may describe a source/listing variant or a different measured artifact; the public sources do not establish that the byte-counting conditions are identical. Do not silently substitute 268 or 269 for the official 354-byte record.

Sources:
- Port README and its description of the 268-byte original Z80 source / piece encoding: https://github.com/maksimKorzh/chesskelet-js
- 2024 discussion quoting 269 bytes and attributing the original to Alex García: https://talkchess.com/viewtopic.php?t=83927
- Official GWR listing (354 bytes): https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme

Engineering takeaway: compact piece representation can save code and data, but MINI-SHOGI should preserve a separately tested standard-Shogi legality contract. A project that can make plausible moves but occasionally leaves its own king in check is not an equivalent reference for a legal Shogi player.
