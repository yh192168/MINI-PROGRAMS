# Prior art and transferable size-reduction techniques

Research snapshot: 2026-12-30. This document compares published size claims and identifies implementation patterns that may be evaluated in MINI-SHOGI. It does not reproduce third-party source code.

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

## Current MINI-SHOGI size baseline

The latest verified freestanding measurement is 13,000 bytes on Linux x86-64 (GCC 15.2.0), using the 9×9 mailbox/sentinel move generator. The previous relative-direction-table version was 13,024 bytes and the original 81-square version was 13,056 bytes. It is a statically linked ELF executable with no libc dependency. It supports only standard-start move replay and legal move selection; it omits arbitrary SFEN input, in-process repetition history, move-number tracking, and entering-king/impasse adjudication.

The dynamically linked full-SFEN reference build is 18,192 bytes on Linux x86-64 and 34,272 bytes on macOS arm64 in the same recent measurement family. These platforms are reported separately because their executable formats and ABIs differ.

GitHub Actions Run #282 verified the relative-direction table optimization at 13,024 bytes. Run #294 verified the mailbox/sentinel version at 13,000 bytes. The mailbox version passed the freestanding protocol test before and after stripping, and the full move/history/rule/USI suites passed with the mailbox macro enabled on both Ubuntu and macOS. The mailbox path removes 56 bytes from the original 13,056-byte freestanding candidate without removing a supported move rule in its stated standard-start-only scope.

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


## 2026-12-30 update: instruction-set sizecoding notes

LeanChess's author documents a useful 80186-specific lesson: `PUSHA` can
replace eight individual register pushes, while `POPA` restores the saved
register set more compactly than a long sequence of individual pops. The
author reports that two applications reduced the program by at least 18 bytes
and that enabling the 80186 instruction set yielded a further one-byte saving.
This is a concrete result from a 288-byte DOS COM chess program, not a promise
that the same instruction helps every small routine.

For the present 81-byte Shogi selector, the nested scan only saves and restores
one register (`CX`). A single `PUSH CX` plus `POP CX` is already two one-byte
instructions; replacing that pair with `PUSHA` plus `POPA` is also two bytes
and saves no space. The 80186 technique becomes attractive only if a different
register allocation creates several live values that must be saved together.
Keep the strict-8086 candidate as a baseline, and measure an 80186 variant
separately rather than assuming that a newer CPU is always smaller.

NASM's jump-size documentation also matters: explicit `SHORT` and `NEAR`
qualifiers can force encodings, while an unqualified jump lets the assembler
select an appropriate form. The measured object is still the final byte image,
so every candidate is assembled, hashed, and run through the same oracle.

References:
- LeanChess, “The Book of Lean” (80186 `PUSHA/POPA` notes): https://leanchess.github.io/
- NASM manual, “Optimizing jump lengths and sizes”: https://www.nasm.us/doc/nasm04.html


## 2026-12-30 update: separate the two Knight jumps from adjacent masks

The 10-bit mask selector stored nine 16-bit masks (18 bytes). Inspection
showed that two of the ten direction offsets are Knight jumps and are only
used by the Knight; all other pieces use the remaining eight adjacent
directions.

A tested DOS COM variant stores one byte per piece for the eight adjacent
directions (9 bytes), then appends the two Knight offsets to the shared
direction table. The Knight path sets bits 8 and 9 in DH; non-Knight pieces
clear DH and use DL. The existing ten-step shift/LODSB loop is shared. The
result is a 77-byte component, two bytes smaller than the 79-byte version.

This is a measured compression of the data model, not a claim that arbitrary
bit packing is always beneficial. The extra dispatch and decoding code is
included in the final byte count. Both ordinary and NASM `-Ox` builds pass
the same 71-case independent oracle. The result is still a narrowly scoped
component, not a playable Shogi game.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659972318
SHA-256: `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c`.


## 2026-12-30 update: compare before flag-preserving instructions

The 77-byte eight-bit-mask selector compared the piece code in SI with
`cmp si,3` (three bytes). Since the original piece code was still in AL
before `CBW`, the comparison can be moved earlier and encoded as
`cmp al,3` (two bytes). `CBW`, `XCHG` and `MOV` preserve the flags, so
the conditional branch can remain after the indexed mask load. The high
byte is cleared before the comparison, avoiding a later flag-clobbering
instruction. This gives a measured one-byte reduction to 76 B.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52660454967
NASM 3.01 ordinary and `-Ox` binaries are both 76 bytes, byte-identical,
and pass the independent 71-case oracle.
SHA-256: `a98d1210ec2bcc0381a9c4d763d5e8e949a4a41d997c9153d3eecc40d509b020`.


## 2026-12-30 update: unify Pawn and Lance in a one-step component ABI

For the first-move selector, Pawn and Lance have identical one-step movement
masks. A compact caller-side encoding can map both original piece codes to a
shared class. That removes one duplicate mask-table entry.

This optimization changes the component input ABI: callers must map
Pawn/Lance to class 1, Knight to 2, Silver to 3, Gold to 4, Bishop to 5,
Rook to 6, and King to 7. Side remains encoded in bit 7; empty and sentinel
values are unchanged. It should not be compared as an unchanged-input ABI
against the 76-byte candidate. The complete component image measures 75 bytes,
and both ordinary and NASM `-Ox` variants pass the independent 71-case oracle.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703
SHA-256: `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`.


## 2026-12-30 update: XLAT lookup and caller-preloaded ABI

The 8086/8088 documentation confirms that `XLAT` is a one-byte table lookup:
the AL value is used as an unsigned index from DS:BX, the selected byte is
loaded back into AL, and flags are unaffected. In this selector, the compact
piece class in AL indexes the mask table; `XCHG AX,DX` transfers the looked-up
mask into DX while preserving the earlier comparison flags. This saves bytes
relative to forming an index register and loading from an absolute indexed
address. See the Intel manuals and the official instruction reference:
- Intel 8086 Family Users Manual, XLAT description and one-byte length:
  https://bitsavers.trailing-edge.com/components/intel/8086/9800722-03_The_8086_Family_Users_Manual_Oct79.pdf
- Intel instruction reference, XLAT operation and flags:
  https://intel.github.io/SDM/instruction/XLAT-XLATB.html

The 64-byte version kept a dummy mask at index zero for the 00h sentinel.
The 63-byte version changes the source skip from `JS` to `JLE` after
`OR AL,AL`, which excludes both negative values and zero. The dummy byte is
removed, and BX is biased to one byte before the table so class 1 still reads
the first real entry. That makes the 63-byte version a narrower callable ABI:
BX, BP, DI, CX and DF must already be initialized by the caller. The exact
63-byte result, including initialized tables, passes 71 independent oracle
cases in both standard and NASM `-Ox` builds.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52663894986
SHA-256: `d5f83ecfdfef74cdbeb8675cfa652108b60e7dbf6d508f2acea1f4710ba3bbb2`.

## 2026-12-30 update: 8086 versus Z80 research implications

Zilog's official Z80 manual documents two-byte `DJNZ`, block instructions
such as two-byte `LDIR`, and the extra register-pair operations available to
the Z80. Size-coding references also note that on some Z80 targets, `DJNZ`
is one byte smaller than `DEC B; JR NZ`, while `CPL` and `ADD A,A` can
replace longer equivalents. These are useful candidates for a separate
Z80 build, but they do not guarantee a smaller Shogi selector: the Z80 has
different memory-indirect restrictions, and computing signed 16-bit mailbox
targets or looking up a mask still costs bytes.
- ZiLOG, Z80 CPU User's Manual: https://www.zilog.com/docs/z80/z80cpu_um.pdf
- CPCWiki, Z80 optimization notes: https://cpcwiki.eu/index.php/Z80

The 48K ZX Spectrum is a possible Z80 host because its 16 KB ROM includes
keyboard, character-output and screen routines that machine-code programs can
call. Those are external ROM services, not bytes inside the program, and
must be declared as platform dependencies rather than silently counted as
free logic. A source-checked ROM reference lists the relevant fixed routines
and register contracts:
https://code198x.com/vault/reference/zx-spectrum-rom-disassembly/

The Guinness World Records public page lists the current published
"Smallest chess computer program" measurement as 354 bytes by Alejandro
García on 23 September 2022, but the public page does not disclose the target
machine or a complete byte-counting methodology. Do not assume that the
record is specifically a ZX Spectrum executable or compare it directly with
the 63-byte preloaded COM Shogi payload. Any Guinness proposal needs its own
approved category, scope, platform and measurement rules.
Public record page: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme


## 2026-12-30 update: reuse source-read flags as a piece discriminator

The 61-byte selector moves Knight to compact class zero. The source scan
already executes `OR AL,AL`, which sets ZF for class zero. The following
`CBW`, `XLAT`, and `XCHG` instructions preserve those flags, so a later
`JNZ` can select the Knight's special directions without the extra
`CMP AL,2`. This is a direct application of flag-liveness analysis:
the earlier condition result remains available after instructions that do
not modify flags.

The same ABI collapses empty squares and all White pieces to `80h`, because
the routine only scans Black sources and needs only an occupancy distinction
for destinations. Sentinels use `FFh`; a sign-bit-only target test is not
sufficient because it would accept sentinels too. The verified code instead
uses `CMP byte [DI],80h / JE` to accept only the shared empty/White value.
This reinforces a central size-coding rule: simplify the data contract only
when the omitted distinction is genuinely unused by the measured routine,
and verify the resulting binary against a richer independent reference.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568
SHA-256: `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65`.



## 2026-12-30 measured Z80 result and instruction-level explanation

A strict-base-Z80 single-source vector-list selector is now measured at
**21 bytes including all initialized vector data**. The binary has 11 bytes
of code and ten bytes of direction data: eight adjacent directions in one
shared sequence and the two Knight jumps in a separate sequence. Pawn/Lance,
Silver, Gold, Bishop, Rook and King each select a contiguous slice of the
shared sequence; only Knight needs the second table.

The Z80 loop is:
LD A,(DE); INC DE; ADD A,C; LD L,A; LD A,(HL); CP 80h; RET Z; DJNZ; RET.
Zilog's official UM008011-0816 manual, page 278, documents that DJNZ
decrements B, branches while B remains nonzero, and has no condition bits
affected. The selector therefore compares a candidate byte with 80h, then
uses RET Z to return a found target. If the candidate is blocked, DJNZ
continues the loop without destroying the Z flag. This removes a separate
status-setting instruction from the successful path.

Verification: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077
SHA-256: a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e.
The test uses the shared pure-Python mailbox oracle and the z80==1.2.0
assembler/emulator. It is still a selected-source routine; source selection,
board setup, loader, text I/O, promotions, hands/drops, sliding rays, king
safety and game adjudication are outside the 21-byte image.

Official instruction reference:
https://www.zilog.com/docs/z80/um0080.pdf#page=292

## 2026-12-30 8086 selected-source helper results

Two additional strict-8086 profiles were measured. Neither scans the board
for a source piece:

- **27 B generic direction-mask helper**: includes a ten-byte vector table;
  caller supplies the ten-bit direction mask and source square. It returns
  target in BX and uses CX as its result count. Its ADD BL,AL requires
  source and target to remain in the same 256-byte page.
- **45 B piece-aware single-source helper**: includes seven mask bytes and
  ten direction bytes; caller supplies the source and piece class.

The 27-byte and 45-byte images both passed ordinary and NASM -Ox builds
against the 71-case independent oracle:
- 27 B: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52667698024
  SHA-256 1f1b9af7b6173412e5d568e353ac9c1c17931a020dcf061fc20e586bbea1897a.
- 45 B: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52666568010
  SHA-256 4b75a0d3f224fabe608b504b7d7532a16f37cf1a6ac60207a6e409cf3ac5ddaf.

A contract-by-contract comparison is maintained in
[the microcomponent size matrix](microcomponent-size-matrix.md).

## Prior-art compatibility note: LeanChess and the 8086 baseline

The LeanChess project page advertises a 288-byte DOS chess program for IBM PC
AT compatibles. Its public assembly source starts with .model tiny and .186,
and uses PUSHA/POPA instructions. Those instructions are 80186-and-later,
so its 288-byte result is not a strict 8086 instruction-set baseline. Its
source also uses BIOS/DOS services and a sentinel-style board, compact
direction data and string operations. These are transferable techniques,
but the CPU requirement and platform service calls remain part of the
comparison contract.

Sources:
- LeanChess size/platform claim: https://leanchess.github.io/
- LeanChess source (LC.ASM, .186, PUSHA/POPA):
  https://github.com/leanchess/leanchess/blob/master/LC.ASM

The Guinness World Records public page still displays a 354-byte result for
"Smallest chess computer program" by Alejandro García, dated 23 September
2022. The public entry does not publish a complete byte-counting contract.
It is a useful record-category reference, not a comparable baseline for
21/27/45-byte subroutines:
https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme


## 2026-12-30 extended cross-architecture and Shogi-program survey

### Shared movement tables: a directly relevant historical precedent

The reconstructed ZX81 1K Chess image is reported as 672 bytes of code,
390 instructions, 24 bytes of lookup tables and 45 bytes of working memory.
Its disassembly analysis documents a deliberate ordering of the King's move
table so the same sequence could be reused for the Queen, Rooks, Bishops and
Black Pawns. This is the same general strategy used by the 20-byte Z80
selector: define a superset of offsets in a useful order, then let each piece
reference a contiguous slice rather than storing a separate list.

This is a transferable data-layout idea, not a direct byte-count comparison.
The 1K Chess implementation is a complete game-like chess program on the
ZX81 platform, while the 20-byte image is only a selected-source subroutine.
The reconstruction author also notes a checkmate-reporting discrepancy in
the emulator port, so feature coverage should be checked independently before
treating it as a fully compliant chess baseline.

Sources:
- https://marquisdegeek.com/code_zxchess
- https://github.com/MarquisdeGeek/1kzxchess

### Measured Intel 8080 port

The same zero-empty vector-list design was assembled and tested on Intel 8080.
It measures **22 bytes**: 12 bytes of code and the same 10 bytes of direction
data. The 71-case independent oracle passed under an I8080 CPU model.

The two-byte difference from the 20-byte Z80 implementation comes from the
loop instruction sequence. Z80 has `DJNZ`, which decrements B and performs a
relative branch in two bytes. Intel 8080 instead needs `DCR B` (one byte)
plus `JNZ address` (three bytes). The data representation is unchanged, so
this comparison isolates the loop-encoding cost in the measured routine.

- 20-byte Z80: [run 52671906430](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52671906430)
  SHA-256 `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`.
- 22-byte Intel 8080: [run 52674336090](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52674336090)
  SHA-256 `5174d3aefde6c642a70a3faa7568155fd08d1ca4e157701de4beed57bf772da1`.

The 8080 routine is a genuine subroutine: the test harness places a return
address on the stack and the RET instruction returns to its caller. The image
uses ORG 0100h only to establish the flat binary's assembly origin; it does
not imply DOS/CP/M BDOS services or a platform-specific executable wrapper.

### Game Boy SM83 and the measured 21-byte helper

Pan Docs documents the Game Boy SM83 instruction set as variable length.
The direct SM83 port uses `DEC B; JR NZ,selector` in place of `DJNZ`. It
was assembled and linked to **21 bytes** with SDCC 4.5.0. This is an actual
SM83-target code/data image, not an instruction-length estimate. Its oracle
execution test uses the Z80 emulator for the shared base-opcode subset; it is
not a full Game Boy boot test.

The 21-byte loop is one byte larger than Z80 because `DEC B` (one byte) and
`JR NZ` (two bytes) replace the two-byte `DJNZ`. SM83 `DEC B` updates Z, so
B=0, not Z alone, is the no-candidate status after exhausting the directions.
The shared 10-byte data table is unchanged.

Verification: [CI run 52679561877](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52679561877).
SHA-256: `6b01c894961d04971bf1fa8be4d1232a22539103dd765b2a8faa5a3f79c2bedc`.


A complete public Game Boy Shogi project provides a separate scale reference.
Its build uses SDCC's `-msm83 --std-c11 --opt-code-size` target and generates
a fixed 32,768-byte, no-MBC Game Boy ROM. The project's development log
classifies a recent final ROM as 20,265 bytes of Shogi engine, 4,928 bytes of
screen tiles, 3,901 bytes of opening-book data, 3,034 bytes of UI/main-loop
code, 498 bytes of header/startup, and 142 bytes free. It reports 4,416 bytes
of static WRAM. The ROM is padded to 32 KiB by the build's `makebin -p -s
32768` step, so the distributed file length is not the same thing as the
amount of linked code.

This is a useful complete-program comparator: it contains a human-vs-AI game,
board interface and Japanese piece graphics, while the 20-byte selector does
none of those jobs. It demonstrates why the record metric must explicitly
state whether cartridge headers, padding, UI assets, board setup, runtime
libraries and OS/ROM services count.

Sources:
- Pan Docs CPU instruction set: https://gbdev.io/pandocs/CPU_Instruction_Set.html
- Game Boy Shogi project: https://github.com/select766/gameboy-shogi
- Its development and ROM-size record: https://github.com/select766/gameboy-shogi/blob/main/docs/development.md
- Its SDCC build rules: https://github.com/select766/gameboy-shogi/blob/main/Makefile

### 6502 and CP/M: what the search did and did not establish

A published 6502 chess program for the KIM-1 reports 909 bytes of loaded RAM,
split into 717 bytes of code and 192 bytes of data. It includes search,
make-move and display work, so it is a complete-program scale reference rather
than a comparable move-selector payload. The base 6502 also uses a decrement
plus conditional branch for counted loops; it has no single instruction that
matches Z80 DJNZ. A 6502 Shogi port has not yet been assembled or measured in
this repository, so no size ranking is claimed.

CP/M 2.2 offers console services through BDOS, entered with CALL 0005h, and
loads transient commands at 0100h. These facilities may remove keyboard and
display routines from a small application, but the BDOS/CCP environment is an
external execution dependency. Such services cannot be treated as free unless
the record rules explicitly allow the declared operating-system service to be
excluded from the measured artifact. The Z80 20-byte routine itself does not
call CP/M and is not a CP/M application.

Sources:
- 6502 KIM-1 chess project: https://github.com/maksimKorzh/6502-chess
- CP/M 2.2 system-call convention: https://www.cpm.z80.de/manuals/archive/cpm22htm/ch5.htm
- 8080/8085 Assembly Language Programming Manual:
  https://altairclone.com/downloads/manuals/8080%208085%20Assembly%20Language%20Programming%20Manual.pdf

### Standard Shogi legality reference

The current `lighttransport/tinyshogi` project is a clean-room C11 9×9 engine
that publicly describes orthodox promotion, drops, nifu, dead-rank drops,
uchifuzume, check/checkmate, fourfold repetition and perpetual-check detection.
It also publishes a machine-checked Lean 4 rules specification and C
implementation proofs. It is not presented as a byte-minimal engine, so its
repository size must not be mistaken for a compiled executable size. It is a
useful rules-coverage comparator when expanding this project's small
components into a valid standalone game.

Source: https://github.com/lighttransport/tinyshogi


### Conflicting small-Chess byte claims: keep official and community figures separate

A current check of the Guinness public entry on 2026-12-30 still shows
**354 bytes**, attributed to Alejandro García and dated 23 September 2022.
The public page says that records change daily and are not immediately
published online; therefore 354 B is the currently displayed public figure,
not a guarantee that it is the live internal target.

A separate ChesSkelet discussion has several different figures:
- The 2019 Code Golf post says 352 bytes for code and data.
- A 2019 demo post describes an early 377-byte version.
- A June 2024 TalkChess post, quoting correspondence with Alex García, calls
  the Z80 program 269 bytes; the accompanying JavaScript port README describes
  an initial 268-byte Z80 source.
  
These are community statements and do not disclose a common reproducible
measurement method in the sources checked. They may refer to different
revisions or different counted artifacts. They must **not** replace the
officially displayed 354-byte figure or be treated as proof that the official
record is 269 bytes. The important engineering lesson is to record source
bytes, assembled code/data image, loader/platform dependencies and complete
runnable file separately.

Sources:
- Current Guinness public entry: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- ChesSkelet JavaScript port and its reference to a 268-byte Z80 source:
  https://github.com/maksimKorzh/chesskelet-js
- 2024 forum post referring to 269 bytes:
  https://talkchess.com/viewtopic.php?t=83927
- 2019 Code Golf post with 352-byte code/data figure:
  https://codegolf.stackexchange.com/questions/45179/smallest-chess-program/45513
- 2019 377-byte demo announcement:
  https://www.pouet.net/prod.php?which=64962




## 2026-12-30 additional standard-Shogi implementation survey

### YaneuraOu mini: a compact-code reference, not a byte-size reference

The public YaneuraOu mini README describes an educational USI engine with
about 2,500 lines of code. The inspected WCSC28 fork documents a Windows
Release build, a separate Python extension module, submodules, and external
evaluation/model data. It is therefore useful as an example of a relatively
small *source-code* engine, but the published line count is not an executable
byte count and the complete distribution has additional components.

Sources:
- https://github.com/select766/neneshogi_wcsc28_YaneuraOu
- https://github.com/yaneurao/YaneuraOu

### C++17 bitboard/NNUE engine: external evaluation data changes the metric

The current `koduma/shogiAI` README describes a C++17 USI engine with a
128-bit bitboard, legal move generation, promotions, drops, check/mate, nifu,
pawn-drop-mate prevention, iterative deepening, Lazy SMP and a neural-network
evaluator. Its network uses external `nn.bin` and `progress.bin` files.
The README gives build commands but does not publish a reproducible final
executable size. It is therefore not a size baseline, but it illustrates an
important accounting issue: the engine executable alone does not contain all
of the evaluator data required for the intended play strength.

Source: https://github.com/koduma/shogiAI

### Mini Shogi is a different ruleset and must not enter the standard-Shogi comparison

The Rust/Macroquad `getzen/Mini_Shogi` project is explicitly a simplified
introduction to Shogi and uses a minimax opponent. It is a useful learning
project, but a 5×5 Mini Shogi implementation cannot be compared with this
project's standard 9×9 Shogi scope. A small executable is not evidence of
standard-rule coverage unless the board dimensions, pieces, drops, promotion
and terminal rules are equivalent.

Source: https://github.com/getzen/Mini_Shogi

### Comparison checklist for future complete-game candidates

For every proposed compact Shogi engine, record separately:
- source-line count and source bytes;
- linked code bytes and static data bytes;
- executable/container/ROM file length, including headers and padding;
- external evaluator, opening book, network, ROM and operating-system assets;
- implemented rules, board variant, protocol and multi-ply interaction;
- reproducible toolchain versions and independent legal-move/game tests.

This avoids treating a 2,500-line C source, a 21-byte move helper, a 32 KiB
cartridge ROM, and a freestanding Linux ELF as interchangeable size results.


## Additional compact-game prior art checked on 2026-12-30

### LeanChess: 288-byte DOS chess executable

LeanChess reports a 288-byte chess-playing program for IBM PC AT-compatible systems. This is a particularly useful executable-size reference because it is a runnable chess program rather than only a move-generation helper. Its own description and platform assumptions must be retained when comparing it with Shogi.

Source: https://leanchess.github.io/

### Super Micro Chess: 455-byte and 583-byte DOS builds

Super Micro Chess reports a 455-byte simplified x86 DOS executable and a 583-byte full-FIDE-rules executable. It also reports compact C source variants and a ZX81 1K implementation. The difference between its simplified and full-rule binaries is a useful reminder that rule coverage changes the byte count materially.

Source: https://smmax.sourceforge.net/

### 1K ZX Chess: 672-byte Z80-era program

The 1K ZX Chess program is documented as a 672-byte ZX81 chess game. It demonstrates that a constrained 8-bit environment can support a complete interactive game, but the original implementation omits several chess rules. Its 672-byte size is therefore a historical reference, not a directly comparable standard-Shogi target.

Sources:
- https://the8bitzine.github.io/2021/09/1k-zx-chess-a-tiny-game/
- https://joeyrobert.org/chessprogramming-wiki/1K%20ZX%20Chess.html
- https://www.fosdem.org/2022/schedule/event/retro_chess/

### Micro-Max: compact source with a different optimization objective

Micro-Max was designed around strength per source-code character, rather than minimum executable-file length. Its published compact source and search techniques are relevant for algorithmic compression, but source characters, compiled executable bytes and external runtime assets must remain separate metrics.

Sources:
- https://www.game-ai-forum.org/icga-tournaments/program.php?id=518
- https://64logic.com/micro-max/

### Consequence for MINI-SHOGI

These references support keeping two parallel goals:

1. A complete, runnable, text-only Shogi game, measured as one precisely defined executable artifact.
2. Narrow assembly components, used to study instruction density and calling-convention trade-offs.

A component result such as the verified 20 B vector-list selectors or 9 B precomputed-target scanner cannot be substituted for the complete-game measurement. The best next complete-game work remains reducing duplicated rule logic, input/output overhead and executable-format overhead while rerunning the complete rule/protocol suite against the exact measured binary.


## Further research checked on 2026-12-30

### Z80 sizecoding techniques: specific ideas and relevance

The SMS Power Z80 programming guide documents several relevant size techniques:
- Prefer `DJNZ` for 8-bit loop counters because it combines decrement and relative branch.
- Use `XOR A` rather than `LD A,0` when a register must be zeroed.
- Use `ADD A,A` for a one-bit left shift when equivalent.
- Consider 256-byte-aligned lookup tables so an index can be placed directly in L while H selects the page.
- Replace a `CALL helper; RET` tail with `JP helper` when the caller does not need to resume afterward.

The current 20-byte Z80 direction-list selector already uses `DJNZ` and a same-page board lookup (H is the board page; L is the indexed square). Its `OR A` tests a value that was just loaded, so there is no separate `CP 0` to remove. A page-aligned *direction table* is not currently used because the table is only ten bytes and the source-relative target calculation is a one-byte `ADD A,C`; changing that layout needs a measured whole-image comparison, not an assumption that table alignment is always smaller.

Source: https://www.smspower.org/Development/Z80ProgrammingTechniques

### tinyshogi: current standard-Shogi C11 implementation

The public `lighttransport/tinyshogi` README describes a clean-room C11 standard 9×9 engine with CLI/USI interfaces, promotion, drops, nifu, dead-rank drops, uchifuzume, check/checkmate, fourfold repetition/perpetual-check handling and entering-king declaration. It also describes a Lean 4 rules formalization and multiple build systems.

This is valuable as a modern rules/verification reference and a reminder that standard Shogi has substantially more behavior than the one-step selector experiments. The README does not publish a measured executable-file byte count, so it is not a binary-size benchmark. It is also a much larger search engine than the deterministic first-legal-action policy used by MINI-SHOGI.

Source: https://github.com/lighttransport/tinyshogi

### Petit Shogi: exclude variant-rule executables from the standard-Shogi byte table

The Mini Shogi Computer Association page describes Petit Shogi's separate engine and shows a 5×5 position. That is a different board variant from standard 9×9 Shogi. Its executable should not enter the standard-Shogi size comparison unless a separate Mini Shogi category is intentionally created.

Source: https://sites.google.com/view/minishogi/engines/petit-shogi

### Current implications

1. Keep measuring the complete executable separately from helper routines.
2. Use the independent move oracle for every architecture-specific helper.
3. Evaluate each Z80 coding idiom only against the assembled byte count and the full caller-plus-data contract.
4. Preserve a modern standard-rule C11 implementation as a correctness reference; do not mistake its feature scope or README claims for a size result.


### LeanChess source-level review: when 80186 PUSHA/POPA actually helps

I inspected the public `leanchess/leanchess/LC.ASM` source, not only its published size table. The source uses the `.186` assembler target and has nested search/move routines that preserve broad general-register state with `PUSHA`/`POPA`. This explains why the 80186 extension is useful there: one-byte whole-register save/restore instructions replace several individual stack operations.

This does **not** imply that replacing every `PUSH`/`POP` in MINI-SHOGI will help. The 61-byte and 75-byte selector profiles preserve only a small number of registers around their inner loop. A single `PUSH CX`/`POP CX` pair already costs two bytes, the same as `PUSHA`/`POPA`, while the whole-register form would also restore registers that the selector intentionally returns as move outputs. The compact 74-byte DF=0 variant is therefore not a PUSHA/POPA port; its only predicted reduction is the explicit one-byte `CLD` under a narrower entry-state contract.

LeanChess's source is also a useful example of padded-board representation, byte-sized piece classes, vector tables and a deliberately tiny UI. Its own feature list explicitly omits several chess rules, so its 288-byte figure is a compact-playable benchmark with a narrower contract, not a full-FIDE comparison.

Source code: https://github.com/leanchess/leanchess/blob/master/LC.ASM

### Z80 technique audit against the current selectors

The SMS Power guide's size tips were checked against the 20-byte and 9-byte selector designs:

| Technique | Existing state | Decision |
|---|---|---|
| `DJNZ` for an 8-bit counter | Already used in both helpers | No change |
| `OR A` / `AND A` rather than `CP 0` | 20-byte and 9-byte helpers already use `OR A` | No change |
| 256-byte page indexing via H:L | Already used for the board page; the helper sets L to the target low byte | Preserve ABI |
| `JP` instead of `CALL ...; RET` | No redundant call/return pair in either helper | No change |
| `XOR A` instead of `LD A,0` | Neither hot path requires a separate zero-load | No change |
| Shadow registers / extra registers | Would require another caller-state convention | Not yet justified |

The 9-byte precomputed-target scanner is smaller only because its caller has already expanded geometry into low-byte target addresses. Applying table alignment or another loop idiom cannot remove that contract cost; the caller's list builder and storage must be counted in any combined comparison.

Source: https://www.smspower.org/Development/Z80ProgrammingTechniques

### SM83 auto-increment load as a size optimization

The SM83/Game Boy CPU provides `LD A,(HL+)` (opcode `2A`), which reads a byte through HL and increments HL in the same one-byte instruction. The current 21-byte SM83 selector used separate `LD A,(DE)` and `INC DE` instructions to walk the direction list. Reassigning the board page to D and the target low byte to E permits a shorter access path:

```asm
ld a,(hl+)
add a,c
ld e,a
ld a,(de)
```

The full loop assembled to **20 bytes**: ten bytes of code plus the same ten-byte direction table. The exact image SHA-256 is `35c27ca419f3c9219ef6f4861428fda5b7a9751d888b72a60ad57fbafa0294d4`; 71 oracle cases passed in [GitHub Actions run 52689583139](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52689583139). This confirms a one-byte improvement over the earlier 21-byte SM83 helper. The official GBDK toolchain documentation identifies `sdasgb` as the Game Boy assembler and `-msm83` as the SDCC target; the opcode table identifies `LD A,(HL+)` as opcode `2A`. <Cite refs={["turn112110search6","turn112110search4","turn112110search36"]} />

Source references:
- https://gbdk.org/docs/api/docs_toolchain_settings.html
- https://fileformats.org/code/program/z80/sm83/


## ELF32 versus ELF64 for the complete terminal executable

The complete-game build now has a controlled Linux i386 comparison. In the one-`PT_LOAD` design:

| Container | ELF header | One program header | Fixed header total |
|---|---:|---:|---:|
| ELF64 x86-64 | 64 B | 56 B | 120 B |
| ELF32 i386 | 52 B | 32 B | 84 B |

ELF32 saves 36 fixed bytes before machine-code differences. The measured program-size effect is larger because the i386 compiler also uses 32-bit pointers and registers and emits a smaller code/data image for this workload.

The exact same text-only Shogi interaction test was run against the final stripped/trimmed ELF32 binary. Results:

- i386, GCC 15.2, `-m32 -Oz`: 4,365 B.
- i386, GCC 15.2, `-m32 -march=i386 -Oz -flto -fpack-struct` with 4-byte internal stack boundary, nonreturning exit stub, reordered two-byte `Move` bitfields, algebraic mailbox index, direct valid-piece glyph lookup, shared glyph/drop name table, generated-Move reuse in the input parser, bounded hand-count formatting, passed input length, and reduced line-buffer bound check: **3,808 B** in conventional sectionless ELF32; **3,788 B** with the Linux/i386 overlapped-header container.
- x86-64, GCC 15.2, compact startup: 4,128 B.

The conventional 3,808 B ELF32 result is 320 bytes (7.75%) smaller than the 4,128 B ELF64 profile. Its ELF header reports `ET_EXEC`, `EM_386`, one `PT_LOAD`, and no section-header table. SHA-256: `2c3af731d14abd0f07d722f65b51767f4c20a48ff0b4261b9e054c521bb4715b`; the conventional i386 Makefile build, strip, trim and interaction test passed in [run 52776100585](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100585). The two-byte `Move` layout still retains a two-bit promotion field (`from:7`, `promote:2`, `to:7`), preserving validation of out-of-range promotion values.

### Linux/i386 overlapped-header container

A further container-format experiment places the single 32-byte `PT_LOAD` program header at file offset 32, overlapping the ELF section-table metadata fields that Linux's process loader does not need when no section table exists. The load segment begins at file offset 52 and virtual address `0x00200034`; the packed file keeps the first 64 bytes as the ELF/program-header region. This is a non-canonical Linux/i386 executable format, not a portable ELF optimization.

The current integrated candidate is **3,788 B**, combining:
- the Linux/i386 overlapped-header container (64-byte header region);
- GCC `-march=i386`, which restricts instruction selection to the original i386 ISA;
- `-fpack-struct`, applied consistently to every C translation unit in the freestanding terminal link. In this build it removes 4 bytes from the already-minimized 3,844-byte profile; the flag changes internal structure alignment, so all linked units must use the same setting and the binary must not be mixed with objects built under the normal structure ABI;
- the reordered 2-byte `Move` layout (`from:7, promote:2, to:7`);
- the algebraic mailbox index `target - 2*(target/11) - 19`, equivalent to the prior row/file conversion for playable mailbox destinations;
- bitwise ASCII case conversion for valid piece codes, using `c | ((p & WHITE_BIT) << 1)` instead of a conditional add, with direct `names[k]` lookup instead of an invalid-kind fallback;
- shared piece-name storage for drop input parsing: the seven drop letters are checked against `names[k + 1]`, reusing the board glyph table instead of a second `PLNSGBR` constant.
- bounded hand-count formatting for the standard-start-only profile. Every physical Shogi piece of a given kind is conserved by legal moves and drops, so no hand can contain 20 or more pawns or another piece kind. The formatter prints a fixed tens digit of `1` for counts from 10 through 18 and avoids general division/remainder operations;
- passed input length from `line()` to `apply_human()`, avoiding a second scan of the NUL-terminated input;
- direct reuse of the generated pseudo-legal `Move` in the human input parser. Once the generated candidate matches the parsed `from` and `to`, the terminal writes only its promotion bit and passes that candidate directly to `position_apply_legal_move()`, avoiding construction of a separate two-byte `Move` object;
- the line-buffer bound check `n < cap - 1`, replacing the equivalent `n + 1 < cap` expression and saving another 4 bytes.

The hand-count optimization is guarded by `MINI_SHOGI_HAND_COUNTS_LT20`; its test exercised every value from 0 through 18 and matched the exact expected hand output. It must not be enabled for a build that accepts arbitrary externally supplied positions or broken piece inventories. Input and reply buffers are both six bytes, enough for a maximum five-character USI action plus NUL; separate tests reject 6-, 7-, and 8-character inputs. The bitwise glyph path relies on the terminal's reachable piece-code invariant: empty is exactly 0; Black pieces are 1..14; White pieces are 17..30. The unused code 16 is not created by standard-start play.

- SHA-256: `2911daa8b466477719835337b7ab7be467b25858949dc5bedc56e57cf3c3dec5`.
- Makefile: `make terminal-size-i386-overlap` built, packed, and executed the 3,788-byte file; the matrix selected the same candidate in [CI run 52776100585](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100585).
- The same CI run's `terminal-hand-bound-test` passed all 19 counts (0..18), `terminal-glyph-test` checked every reachable piece code, and `terminal-drop-parser-test` successfully parsed and applied all seven legal drop-piece letters.
- Compared with conventional 3,808 B ELF32, this saves **20 B**. Compared with 4,128 B ELF64, it saves **340 B (8.24%)**.

The `PT_LOAD` header uses the overlapped `e_shoff`/section-header metadata fields, so general-purpose ELF tools may reject, warn about, or misreport the file. The process loader was tested on Linux/i386-compatible CI runners. Keep the conventional 3,808 B ELF32 profile as the cleaner interoperability option; 3,788 B is the current measured minimum-size artifact.

This is an executable-format / target-ABI optimization rather than a Shogi rule simplification. The trade-off is runtime compatibility: on x86-64 Linux, the kernel must provide IA32 compatibility. The x86-64 binary remains the fallback. The local analysis container used for artifact inspection did not support execution of ELF32, so the actual runtime pass comes from the GitHub Actions x86-64 Linux runner, not a local run.


### i386 instruction-set and GCC option audit

The same overlapped ELF32 candidate was rebuilt under several i386 code-generation controls. Each candidate went through the same packer and terminal interaction test:

| Variant | Final bytes | Result |
|---|---:|---|
| GCC \`-m32 -Oz -flto\` (default i386 target) | 3,872 | Prior baseline |
| GCC \`-m32 -march=i386 -Oz -flto\` | **3,860** | Selected minimum; test passed |
| GCC \`-Os -flto\` | 3,984 | Larger |
| \`-flto-partition=one\` | 3,860 | Same image/hash as current baseline |
| \`-fno-tree-dominator-opts\` | 3,880 | Larger |
| \`-fno-ipa-cp\` | 3,956 | Larger |
| \`-fno-inline-small-functions\` | 3,860 | Same byte count, different hash |
| \`-fpack-struct=1\` | 3,932 | Larger |
| function/jump/loop/label alignment set to 1 | 3,860 | Same image/hash |
| batched 99-byte board output | 3,876 | Larger |

\`-march=i386\` is a real code-size improvement for this source and compiler: it changes instruction selection and register allocation and reduces the final file by **12 bytes** compared with the previous default \`-m32\` target. It also declares a stricter CPU baseline than the compiler's default i386 multilib target, so consumers should not assume the binary is tuned for newer CPUs.


| \`-mtune=i386\` with \`-march=i386\` | 3,860 | Same image/hash |
| \`-mtune=i486\` with \`-march=i386\` | 3,860 | Same length, different hash |
| \`-mtune=pentium\` with \`-march=i386\` | 3,888 | Larger |
| \`-mtune=i686\` with \`-march=i386\` | 3,912 | Larger |
| \`-mno-align-stringops\` with \`-march=i386\` | 3,860 | Same image/hash |

The board batching experiment allocates a 99-byte temporary row buffer and emits the entire board in one syscall; despite fewer output calls, the additional storage/code increases the final file by 16 bytes relative to 3,860 B. The ordinary 11-byte row loop remains smaller.

CI for the selected \`-march=i386\` profile: [run 52733299895](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52733299895). The C11 cross-platform rule workflow passed all 20 jobs in [run 52733299945](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52733299945).


### Final packed-structure pass

A final GCC profile added `-fpack-struct` to the existing `-march=i386`, `-Oz`, and LTO configuration. It reduced the previously verified 3,844-byte overlapped ELF by **4 bytes**. The same setting was added to `TERMINAL_I386_FLAGS`, so the regular Makefile targets apply it consistently to all C translation units.

- Linux/i386 overlapped-header ELF32: **3,840 B**, SHA-256 `7991e97888ce7e2c8f5305bcba4dabf0ceec138cba6f756fe5bcc3da6a86aa3d`.
- Conventional sectionless ELF32: **3,860 B**, SHA-256 `9081d971fa5c2f3d390a47bf46a1eff47fbe2ef0f9f852debdc2397e156a4760`.
- x86-64 ELF64: **4,128 B**, SHA-256 `0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2`.

The terminal Makefile job rebuilt and tested both i386 formats, ran the 0..18 hand-count test, and reproduced the 3,840-byte packed ELF. The independent size matrix chose the same 3,840-byte candidate and identical hash in [CI run 52765274202](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52765274202). The cross-platform C11 workflow passed all 20 jobs on Ubuntu and macOS in [run 52765274197](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52765274197).

`-fpack-struct` changes structure alignment and therefore the internal C ABI. It is safe here because the terminal's position, move-generator, and I/O source files are compiled and linked together with the same option. Do not link these objects against separately compiled code that expects the default structure layout.


### Parser-length handoff

The terminal line reader already returns the number of accepted characters. The compact parser previously ignored that value and scanned the NUL-terminated buffer again before deciding whether the input was a drop, ordinary move, or promoted move. A terminal-only compile option, MINI_SHOGI_PASS_INPUT_LENGTH, now passes the known length directly into apply_human. The parser still checks the same input characters and retains the same six-byte buffer and rejection behavior for overlong inputs.

- Size: **3,824 B**, down 16 bytes from the 3,840-byte packed-structure profile.
- SHA-256: cf7d66c2b5e0455ef80ad397c33cc1c1cfaa4b41bde879092af8deb9f1a7db43.
- Makefile and size matrix selected the same candidate in [CI run 52767498127](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52767498127).
- The Makefile terminal test still rejects the 6-, 7-, and 8-character inputs; the separate 0..18 hand-count test also passed.
- All 20 Ubuntu/macOS C11 jobs passed in [run 52767498072](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52767498072).

The related fixed-length reply-output shortcut was not adopted. It measured 3,852 B alone and 3,836 B combined with passed input length, both larger than the 3,824-byte parser-length handoff alone.

The line-buffer expression was then changed from `n + 1 < cap` to `n < cap - 1`. The two compile-time alternatives (`n < cap - 1` and the terminal-specific `n < 5`) both measured 3,820 B and generated the same SHA-256. The dynamic-cap expression was selected because it keeps the capacity relationship explicit. The terminal line-reader test continued to reject overlong inputs and the hand-count test passed. Makefile and size matrix agreed in [CI run 52770139208](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52770139208); all 20 C11 Ubuntu/macOS jobs passed in [run 52770139115](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52770139115).

An unsigned-offset square-range alternative was also measured: it reached 3,836 B, 12 B larger than the accepted parser-length + line-bound version, so the signed character checks remain enabled.


### Shared glyph and drop-name table

The terminal previously held two equivalent name tables: the board glyph table (with a leading dot for EMPTY) and the seven drop-input letters "PLNSGBR". The parser now checks a drop letter against `names[k + 1]`, reusing the existing glyph table and removing the duplicate seven-character constant. This did not change the accepted drop syntax.

The optimized glyph function also indexes `names[k]` directly, without an out-of-range fallback. This is guarded by `MINI_SHOGI_VALID_GLYPH_CODES`; it is valid only for the standard-start terminal profile, where the reachable piece codes are exactly EMPTY=0, Black=1..14, and White=17..30. The dedicated glyph test calls the actual function for all these values. The parser test sets up legal positions and successfully parses/applies `P*5e`, `L*5e`, `N*5e`, `S*5e`, `G*5e`, `B*5e`, and `R*5e`, as well as rejecting an unknown piece letter and invalid coordinates.

- Size: **3,796 B**, down 8 bytes from the 3,804-byte direct-glyph-only profile.
- SHA-256: `ca940c1ff7094ef3904557812360dec64f9151b1fd80cddd66af9ca5318c0f25`.
- Makefile and independent size matrix agreed in [CI run 52772995108](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52772995108); all three terminal-specific tests passed.
- All 20 Ubuntu/macOS C11 jobs passed in [run 52772995169](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52772995169).

This is another standard-start terminal-specific precondition, not a replacement for validation in a generic engine that can accept arbitrary external positions or piece codes.

### Reuse the generated Move during human input

After converting the user's four- or five-character move into 0..80 square indices, the terminal already generates the pseudo-legal candidate array to confirm the source/destination pair. Previously, it then rebuilt a separate `Move` structure from the parsed coordinates and passed that new value to the legal-move function.

The terminal-only `MINI_SHOGI_USE_GENERATED_MOVE_INPUT` path now modifies the matching generated candidate's promotion field and passes that same candidate directly to `position_apply_legal_move()`. This is valid because the array was just produced by `generate_pseudo_legal()`, and the human input still has to match both coordinates exactly. Promotion eligibility, mandatory promotion, king safety, and the existing legal-move checks remain in the shared apply path.

- Size: **3,792 B**, 4 bytes below the 3,796-byte shared-name build.
- SHA-256: `d6f83a48609653961d73bbc24893118b7bfbcf5ba7729ec2c48e166acc3c40a7`.
- The Makefile build, terminal interaction suite, hand-count test, glyph test, and seven-piece drop parser test passed; the independent size matrix selected the same candidate in [CI run 52775094420](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52775094420).
- All 20 Ubuntu/macOS C11 jobs passed in [run 52775094383](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52775094383).

The resulting conventional sectionless ELF32 is **3,808 B**, SHA-256 `1255cba5236acb16ebd135bbf9e867ab40a0c79656c044764032460f632d9930`. The overlapped-header image remains 16 bytes smaller.



### Final human-Move candidate reuse pass

The human parser first generates pseudo-legal moves to verify that the submitted source/destination pair is possible. Previously it constructed a separate `Move` after finding a matching candidate. The terminal-only `MINI_SHOGI_USE_GENERATED_MOVE_INPUT` path now sets the promotion bit on the matched generated candidate and passes it directly to `position_apply_legal_move()`. This removes the separate temporary Move setup while retaining the same coordinate match and legal-move validation.

The standard input, promotion, and drop interaction tests remained green. The current Makefile terminal run and independent size matrix agree on **3,788 B**:
- SHA-256: `2911daa8b466477719835337b7ab7be467b25858949dc5bedc56e57cf3c3dec5`.
- CI: [terminal and matrix run 52776100585](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100585).
- The cross-platform C11 workflow passed all 20 jobs in [run 52776100452](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100452).
- Conventional sectionless ELF32: **3,808 B**, SHA-256 `2c3af731d14abd0f07d722f65b51767f4c20a48ff0b4261b9e054c521bb4715b`.

The alternative switch-based drop parser was rejected: it measured **3,828 B**, compared with the 3,788 B shared-name search path. The seven valid drop letters and invalid-letter/coordinate cases remained covered by the dedicated parser test.
