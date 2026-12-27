# Chess — 100-byte target

**Target: a playable chess computer program in 100 bytes or fewer.**  
This is an experimental engineering target, not a Guinness-approved title or a certified record.

## Measurement target

The target is the exact uncompressed, runnable machine-code image: **100 bytes maximum**, including the program's code and embedded data. Source-code character count, compressed archives, and a move-selector fragment are not substitutes for the runnable image.

The candidate must accept a human move, maintain a board position, make a computer reply, and continue a game. A function that only chooses a move from caller-prepared RAM, prints a fixed response, or delegates chess logic to an undisclosed external program does not qualify as the playable-game candidate.

Every platform service must be documented. If firmware or an operating system supplies keyboard input, screen output, loading, or other functionality, the exact calls and platform assumptions will be listed separately. Guinness's official guidelines may define a different measurement method; this proposed metric must not be represented as approved until those guidelines are received.

## Prior-art baseline as of 2026-12-27

A public Z80 project, [ChesSkelet](https://github.com/reeagbo/Chesskelet), now has a selected Tiny source with an upstream-reported **233 occupied bytes** (189 bytes code + 44 bytes initialized data). It also preserves 256-byte and 257-byte two-ply sources. These are occupied-size reports, not a freshly rebuilt contiguous executable in this repository: the upstream recovery notes explicitly say no fresh assembly or emulator run was performed for that recovery milestone, and the repo does not assign a new licence.



For a directly reproducible executable comparison, the MIT-licensed DOS COM project [AttoChess](https://github.com/Nicholas-afk/AttoChess) remains our verified **272-byte contiguous binary** baseline: Intel 80186, NASM 3.02, interactive board display/input, and four-ply search. It omits castling, en passant, promotion, full check/checkmate adjudication, and complete move validation. This repository successfully rebuilt and fingerprint-verified its exact binary; the separate Unicorn runtime-regression workflow remains distinct.



The 100-byte target is **133 bytes below the published 233-byte ChesSkelet Tiny occupied-size report**, or 172 bytes below the reproducible 272-byte AttoChess binary. These are different evidence and rule profiles, not an apples-to-apples score comparison. See [the experiment notebook](experiments/100-byte-notebook.md) for the detailed evidence boundary, architecture notes, hashes, and citations. The 100-byte target remains a stretch goal, not a size result already achieved.

## Platform direction

The first experimental target is **Z80 machine code on a Sinclair ZX Spectrum-class environment**. Z80 is an 8-bit architecture with compact instructions, and the published ChesSkelet line of work provides a relevant small-program baseline. ROM input/output calls may be tested, but their use will be explicit and no external chess engine or library will be assumed.

The comparison set remains open until reproducible builds have been measured:

- Z80 flat binary with documented ROM services.
- 8086 DOS COM, using the existing LeanChess 288-byte program as a size and technique reference.
- The current Linux x86-64 ELF candidate, retained as a rules/reference oracle rather than the 100-byte delivery format.

The 6502/KIM-1 path is also worth benchmarking if the Z80 route stalls, but the 924-byte Microchess implementation is a much larger starting point.

## Known comparison points

| Program | Reported size | Notes |
|---|---:|---|
| **ChesSkelet Tiny selected source** | **233 B reported occupied** | Z80; 189 B code + 44 B initialized data according to the upstream recovery repository. No fresh build in this repository; no new licence assigned. |
| ChesSkelet two-ply sources | 256 B / 257 B reported occupied | Z80; historical reference/optimized pair, not freshly reassembled here. |
| Guinness public record listing | **354 B** | Lists Alejandro García; achieved 23 September 2022. The public page may lag later attempts. |
| ChesSkelet Z80 | **268–269 B** | The author's 2024-era work is described this way by a collaborator; this is a public prior-art claim, not a verified update to the Guinness listing. |
| LeanChess Barebone | **288 B** | DOS COM, IBM PC AT; omits input validation, pawn double-step, promotion, en passant, castling, checkmate/stalemate detection, repetition, and 50-move rules. |
| MINI-PROGRAMS Linux candidate | **3,536 B** | Freestanding Linux x86-64 FEN-to-legal-UCI program; useful for differential testing, not the same interface or runtime profile. |

References:
- [Guinness World Records — Smallest chess computer program](https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme)
- [ChesSkelet JS port and its note about the 268-byte Z80 original](https://github.com/maksimKorzh/chesskelet-js)
- [2024 discussion attributing the 269-byte Z80 program to Alex García](https://talkchess.com/viewtopic.php?t=83927)
- [LeanChess — source, sizes, platform, and documented omissions](https://leanchess.github.io/)

The Guinness page currently displays 354 bytes. The upstream ChesSkelet recovery repository now reports 233 occupied bytes for Tiny, while earlier public posts mention 268/269 bytes. The 233-byte source is not freshly rebuilt here and the 268/269 claims refer to older material. These are different evidence levels; none updates the official Guinness listing. We will not call any unofficial size an official Guinness record.

## Correctness boundary

The 100-byte goal is a stretch target. It must not be reached by silently relabeling an incomplete move selector as a complete chess game.

The project keeps separate profiles:

1. **Playable size experiment:** human input, board state, computer reply, and a repeatable game loop. Every omitted chess rule is declared.
2. **Legal-chess reference:** the existing readable engine and tests, covering orthodox movement, check filtering, castling, en passant, promotion, checkmate, and stalemate.
3. **Full-rules profile:** draw history and adjudication are tracked separately; these are not currently part of the 3,536-byte candidate.

Where a reduced-rules profile is tested, its limitations will be explicit. The project will also test whether the computer can complete games against a random opponent that chooses from legal moves; this is a useful community benchmark, not a claim about Guinness's unpublished acceptance rules.

## Reproducibility requirements

For every candidate, record:

- exact source revision and assembler/toolchain version;
- full build command and flags;
- exact binary byte count and SHA-256;
- disassembly and binary format / load address;
- CPU, machine, firmware or OS calls, and runtime assumptions;
- input/output protocol and a captured example game;
- automated tests and known rule omissions;
- independent rebuild instructions.

The readable reference and independent tests must remain larger than the size candidate when necessary. Test infrastructure is not part of the runtime payload, but runtime dependencies are never hidden.

## Target

**100 bytes maximum.** The current 3,536-byte Linux candidate is retained unchanged until the alternative target has a reproducible build and a verified interactive game. No 100-byte candidate exists yet.
