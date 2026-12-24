# Small-binary platform and language survey

Updated: 2026-12-24

## Executive conclusion

For a human-versus-computer Shogi program whose primary metric is the complete
program file in bytes, the strongest new target to investigate is **8086 DOS
COM**, followed by **ZX Spectrum Z80**. Linux x86-64 ELF should remain a
correctness/reference build, not the 354-byte competition target.

This is an engineering ranking, not a Guinness eligibility ruling. The
Guinness page currently lists a 354-byte result but does not publish the
machine, file format, runtime dependencies, or complete measurement protocol
on the public record page.

## Platform comparison

| Platform / file format | Public compact-chess example | Advantages | Caveats |
| --- | ---: | --- | --- |
| 8086/8088 DOS COM | LeanChess Barebone DOS: 288 B | Flat binary with no executable header; DOS console services; 16-bit registers and string instructions | 288 B version is a barebone chess implementation; move-input validation and rule coverage must be compared before treating it as equivalent |
| ZX Spectrum Z80 | ChesSkelet predecessor cited at 352 B | ROM keyboard and display routines; 8-bit instructions; tight 256-byte memory-page techniques | ROM calls and machine model must be declared; the 352 B historical measurement is not the same thing as a newly assembled TAP image |
| MS-DOS 80x86 assembly | Super Micro Chess: 455 B simplified, 583 B full FIDE | Demonstrates an assembled DOS implementation and a useful rule-scope comparison | Larger than LeanChess; still much smaller than a normal desktop executable |
| Z80 / 8080 CP/M | Cowgol supports Z80 and 8080 CP/M targets | 8-bit environment; BDOS can provide console I/O; native raw binary/COM-style deployment is possible | No under-354-byte Shogi/chess executable was identified in this survey; 8080 has fewer instructions than Z80 |
| 6502 / 65C02 | Small Atari ROM demos; no comparable under-354-byte chess opponent found here | Zero-page addressing and compact 8-bit code; ROM/KERNAL support on some computers | The chosen machine dictates the I/O and loader costs; Atari 2600 is a controller/TV console, not a convenient keyboard terminal |
| Linux x86-64 ELF | Current MINI-SHOGI freestanding baseline: 5,208 B | Easy to automate and test; no libc or dynamic dependencies | ELF/program headers and Linux syscall interface impose a large fixed floor for a few-hundred-byte target |

### DOS COM details

LeanChess documents a 288-byte Barebone DOS COM build and a 292-byte BIOS build;
the Classic editions are 302 and 306 bytes. The same AI is used across the
four editions, with UI differences. The project identifies the CPU as 8086/
8088 and documents TASM + TLINK /t and DOSBox as its build/test environment.

A DOS COM is a raw binary loaded at offset 0100h, without an MZ-style executable
header or relocation table. This is directly relevant to a byte-count target:
the measured file can consist only of the actual code and initialized data.
The program still depends on DOS/BIOS services, so those services and the
machine model must be disclosed.

The inspected LeanChess source uses DOS/BIOS interrupts for console and display
operations, compact byte-coded pieces, a sentinel-padded board, vector tables,
string instructions, and shared recursive move/evaluation routines. These are
general design lessons only. No LeanChess implementation code is copied into
MINI-SHOGI.

### ZX Spectrum / Z80 details

LeanChess's historical timeline lists ChesSkelet at 352 bytes on ZX Spectrum.
The recovered public ChesSkelet repository now documents separate Tiny and
Full source editions at 233 B and 323 B of occupied code plus initialized
data, respectively. That repository labels itself a source-recovery snapshot;
its notes say the selected sources were not freshly assembled during the
recovery milestone. Therefore the 233 B figure is useful research evidence,
not yet a verified runnable artifact that can be directly compared with a
DOS COM or Guinness measurement.

Spectrum ROM calls can provide keyboard and character output without linking
a general-purpose I/O library. This is a major size advantage, but it makes
the executable dependent on a specific ROM environment.

## Language and toolchain comparison

| Language / toolchain | Best use in this project | Size assessment |
| --- | --- | --- |
| Hand-written 8086 assembly + NASM/FASM/TASM | DOS COM target | First-choice target. No C runtime, no linker-generated CRT, no generic libraries. TASM/TLINK produced the published LeanChess COM editions; NASM/FASM can also emit flat binaries directly. |
| Hand-written Z80 assembly + SjASM/SjASMPlus or z80asm | ZX Spectrum target | First-choice Z80 route. Raw machine code can call documented ROM entry points. Toolchain labels/macros do not occupy output bytes. |
| SDCC C for Z80 | A C baseline and reference implementation | Worth benchmarking, not the expected minimum. Its Z80 port documents `--no-std-crt0` for custom startup code, and notes that unsigned comparisons and `bool` can generate smaller code. A custom CRT can avoid default startup overhead. |
| z88dk C/assembly | Portability across Z80-family machines | Useful library and CRT control; libraries are largely assembly. For a tiny record artifact, include only required routines or bypass the library and use a custom startup. |
| Cowgol | A compact high-level-language comparison for Z80/8080/6502 | Supports several small-CPU backends and global dead-code analysis. Useful as a compiler experiment, but hand assembly remains the likely minimum for a few hundred bytes. |
| Forth / BASIC | Only when the runtime is already built into the target machine | An interpreter/kernel or tokenized program can shift rather than eliminate size. Not the first choice for a standalone binary-size metric. |

## Library and runtime policy

1. Do not link a general C runtime, libc, dynamic loader, or generic I/O library
   into the measured engine.
2. Prefer a raw COM or machine-code image with an explicit entry point.
3. Use OS/ROM calls only where the target machine already provides them, and
   document every call and required machine/ROM version.
4. Keep the engine's own helper routines minimal. Use a compiler only as a
   code generator when the emitted code is inspected and measured.
5. Keep a no-library baseline and compare each helper against hand-written
   assembly. Do not assume a library call is larger: an optimized ROM routine
   or an assembler implementation can be smaller than duplicating its work.
6. Report file bytes, required external runtime, and RAM workspace separately.

The current Linux reference build already uses `-nostdlib`, direct Linux
syscalls, no dynamic dependencies, and no undefined symbols. Its custom
`memcpy`/`memset` shims are not libc; they exist because the compiler emits
structure-copy/initialization calls. A separate benchmark now tests replacing
their byte loops with x86 `REP MOVSB`/`REP STOSB`.

## Identifier and source-minification policy

Short names such as `a`, `b`, or `c` do **not** normally reduce the measured
machine-code size:

- In optimized C, local variable identifiers are compiler inputs, not runtime
  data. The stripped executable contains instructions and required data, not
  the original names.
- In a raw assembly COM/Z80 image, labels and symbol names are resolved by the
  assembler and are not emitted into the output image.
- Short names can reduce source-text character counts, and can reduce debug/
  symbol-table size if those are included. Neither applies to the project's
  stripped executable metric.

Therefore keep meaningful names in the maintained source. If source characters
become a separate record metric, create a separately minified source artifact
and measure that metric independently.

## Recommended project structure

- `reference/`: rules-complete C11 implementation and regression oracle.
- `linux/`: freestanding Linux builds for easy CI and differential testing.
- `dos8086/`: raw DOS COM engine experiment; target the 8086/8088 with no CRT.
- `z80/`: Spectrum ROM-dependent experiment; keep ROM contracts explicit.
- Every tier must state whether it includes drops, promotion, self-check,
  input legality, checkmate, repetition, and game adjudication.

The first compact prototype may omit features, but its name and report must
state those omissions. Never label a no-drop or pseudo-legal prototype as
complete Shogi.

## Sources

- Guinness World Records, “Smallest chess computer program” (354 bytes;
  23 September 2022; public page does not specify target machine or complete
  measurement protocol):
  https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- LeanChess, editions, CPU, build tools, and historical ChesSkelet reference:
  https://leanchess.github.io/
- LeanChess public source (used only for high-level architecture study):
  https://github.com/leanchess/leanchess
- Super Micro Chess, simplified and full-FIDE executable sizes:
  https://smmax.sourceforge.net/
- z88dk supported targets and assembly-oriented library system:
  https://z88dk.org/site/
- SDCC Z80 port optimization notes and custom CRT option:
  https://sourceforge.net/p/sdcc/wiki/z80/
- Cowgol supported targets and global analysis:
  https://cowlark.com/cowgol/
- DOS COM flat-binary format and load address:
  https://wiki.osdev.org/COM
- Ubuntu z80asm assembler manual:
  https://manpages.ubuntu.com/manpages/noble/man1/z80asm.1.html

Last surveyed: 2026-12-24.


## Automated micro-probes — GitHub Actions Run #14

The repository now assembles and checks the target-specific I/O probes:

- DOS COM: **11 file bytes** for one DOS keyboard read, one DOS character
  output, and normal COM termination.
- ZX Spectrum: **7 file bytes** for polling the Spectrum ROM key-input routine,
  echoing the character through `RST 10h`, and returning to BASIC.
- DOS Shogi start-position initialiser: **115 file bytes**, with the 143-byte
  mailbox board and 15-byte hand/side state placed in RAM (158 workspace
  bytes, not part of the COM file). A 16-bit Unicorn emulation checks every
  board cell, sentinel border, hand counter, side-to-move byte, and return to
  DOS.

These are component measurements, not complete playable engines. The
115-byte initialiser is a reusable starting point for the DOS Shogi line, but
it does not yet accept a human move or produce a computer response.

### Identifier-name experiment

CI assembles two byte-identical DOS programs whose labels differ (descriptive
names versus one-letter labels), and compiles two equivalent freestanding C
programs whose local variables differ (descriptive names versus `a`, `b`,
and `c`). After stripping, both pairs are byte-for-byte identical.

This confirms that identifier shortening is not an executable-size
optimization for this project's raw/stripped binary metric. Keep readable
source names; optimize machine instructions, linked data, and runtime
dependencies instead.


## 2026-12-24 — 8086 pseudo-legal board move generator

A separate experimental branch adds `dos8086/shogi_movegen.asm`, a raw DOS COM prototype that initializes the standard position and emits pseudo-legal board moves into RAM. It uses an 11x13 sentinel mailbox and compact descriptor/direction tables for all 14 piece codes. Promoted minors share Gold movement; horse and dragon combine sliding and step directions. The code explicitly targets the 8086 instruction set and does not link a C runtime or libraries.

The intended test matrix covers the initial position, all piece codes for both sides, blockers, enemy captures, and deterministic random boards using an independently written movement model and Unicorn emulation. The initial-position count is **30** pseudo-legal moves: 9 pawns, 2 lances, 4 silvers, 6 golds, 3 king moves, and 6 horizontal rook moves. An earlier draft's 24 count omitted the rook's open horizontal ray.

GitHub Actions Tiny target assembler probes Run #26 (run ID `51558236390`, commit `15c732b91e9902d1692833160c15ded196b500ba`) passed: 69 independent board cases, including all 14 piece codes for both sides and 40 deterministic random boards. The full DOS COM image is **466 bytes**, SHA-256 `1cccab22dc7c77707187e8d746190889b0f23dcf3b348061f2898b534863f6a2`. The source targets the 8086 instruction set and has no C runtime or linked library. The output moves are a RAM list; there is no interactive input/output or computer move selection yet.

The prototype deliberately excludes drops, promotion choices, self-check filtering, uchifuzume, checkmate, and repetition. It is not a complete playable Shogi engine. This byte count is a component milestone, not a Guinness-equivalent measurement.


## 2026-12-24 — 8086 register-allocation and output-loop optimization

The DOS COM move generator now uses a compact side-to-move encoding (0x00/0x10), low-nibble piece classification, shift/CF direction decoding, and a persistent output pointer in DI. STOSW emits source/destination indices directly, removing per-move push/pop and pointer arithmetic.

GitHub Actions Tiny target assembler probes Run #33 (run ID `51559096576`) passed all 69 independent Unicorn test cases. The complete COM image is **388 bytes**, down from 420 bytes (32 bytes / 7.62%). Relative to the initial 466-byte pseudo-legal prototype, this is 78 bytes / 16.74% smaller. SHA-256: `9c449bb6a6322b475f443fc7516e2beb7ee5528e96e9960b821765d5ba0dd25c`.

The image remains a pseudo-legal board-move generator; it is not a complete playable Shogi engine.


## 2026-12-24 — Single output cursor and XLAT lookup

The 8086 generator now keeps DI as the output cursor throughout the complete board scan, removes the out_ptr RAM variable, and preserves only the outer scan registers around each piece routine. The piece descriptor lookup uses XLAT.

GitHub Actions Tiny target assembler probes Run #42 (run ID `51559503325`) passed the 69-case Unicorn differential suite. The complete COM image is **349 bytes**, down from 388 bytes (39 bytes / 10.05%). Relative to the initial 466-byte prototype it is 117 bytes / 25.11% smaller. SHA-256: `2dbf5aebfb980c3d3ab001e2444c549cf6fc91e2ec46eee443a619db7eac8680`.

Although the numeric size is below the published 354-byte chess-program figure, this prototype generates only pseudo-legal Shogi board moves. It is not a playable Shogi engine and the metrics are not equivalent; no Guinness comparison is claimed.


## 2026-12-24 — Symmetric vector negation for White

White-side orientation now negates every movement vector instead of preserving horizontal ±1 offsets through explicit special cases. Because every Shogi piece's left/right movement vectors occur in symmetric pairs, negating the complete vector set reverses forward/backward movement while only swapping left/right members.

GitHub Actions Tiny target assembler probes Run #46 (run ID `51559837295`) passed the same 69-case Unicorn differential suite. The full DOS COM is **339 bytes**, down from 349 bytes (10 bytes / 2.87%) and 127 bytes / 27.25% below the initial 466-byte prototype. SHA-256: `9cc9640bcd2909ef0127e108566a99a45f3a4716889e0dc8b1c13d05272a5d73`.

This remains pseudo-legal board-move generation, not a complete playable Shogi engine; there is no record claim.


## 2026-12-24 — Sign-bit side encoding

Piece ownership is now encoded in bit 7 (0x80). The board scan XORs each piece with the side-to-move mask and uses the 8086 sign flag to reject the other side. Because matching XOR cancels the side bit, the remaining low value is the piece kind. Destination ownership is also classified by XOR and the sign flag, removing the prior mask-and-compare sequence.

GitHub Actions Tiny target assembler probes Run #52 (run ID `51560224028`) passed all 69 Unicorn differential cases. The complete DOS COM is **325 bytes**, 14 bytes / 4.13% below the 339-byte predecessor and 141 bytes / 30.26% below the first 466-byte prototype. SHA-256: `e3406d4e453b484cded52525c0b39bfab65d81fe43390235bf907ef7d45e0641`.

This remains pseudo-legal board-move generation, not a playable Shogi engine. Its being numerically smaller than the published 354-byte chess result is not a like-for-like comparison or a record claim.


## 2026-12-24 — Reuse the masked piece kind

The outer scan now leaves the matched piece kind (1–14) directly in DL after XOR removes the side bit. The piece routine reuses that value and no longer masks the low nibble a second time.

After correcting the mixed-position white pawn fixture to the bit-7 representation, GitHub Actions Tiny target assembler probes Run #62 (run ID `51560488508`) passed all 69 Unicorn differential cases. The full COM is **323 bytes**, 2 bytes / 0.62% below the 325-byte predecessor and 143 bytes / 30.69% below the initial 466-byte prototype. SHA-256: `fc41e6771e4ae5dac773e23908c016df6f4c8e1171dc68e22255dd3903c009f3`.

This is still only pseudo-legal board-move generation and is not a record-comparable playable Shogi program.


## 2026-12-24 — Reuse the precomputed piece index

The board scan now passes the already computed piece-kind-minus-one index in AL directly to XLAT. The side ownership test only changes DL, so there is no need to copy DL into AL or decrement it again.

GitHub Actions Tiny target assembler probes Run #66 (run ID `51561071478`) passed all 69 Unicorn differential cases. The complete DOS COM is **319 bytes**, down 4 bytes / 1.24% from 323 bytes, and 147 bytes / 31.55% below the initial 466-byte prototype. SHA-256: `cacf80566defb98bba48593c289b1f86cee170965fba07fb041791f900fcdad7`.

The artifact remains pseudo-legal board-move generation only and is not a playable Shogi engine or a record-equivalent result.


## 2026-12-24 — Single-instruction zero extension

The 8086 direction lookup now uses CBW rather than XOR AH,AH to zero-extend the table offset. This is safe because the existing offsets are 0–48, so AL is always a nonnegative signed byte.

GitHub Actions Tiny target assembler probes Run #81 (run ID `51562388099`) passed all 69 Unicorn differential cases. The full COM is **318 bytes**, down one byte from 319. SHA-256: `a2d5a680f1b8fa393461ee09dc9f4393af8bd52514a2c82ff1cbd60c5be6cfdd`.

The optimization relies on all direction-list offsets remaining below 128. This is not a complete Shogi engine; it is still pseudo-legal board move generation only.


## 2026-12-24 — Reuse XLAT base for direction-list addressing

After XLAT uses BX as the `piece_offsets` base, the generator now copies BX to SI and adds a direction-list offset measured relative to that same base. This removes a reload of the absolute `directions` label and saves one byte. All offsets are 14–62, keeping CBW valid.

GitHub Actions Tiny target assembler probes Run #86 (run ID `51562764343`) passed all 69 Unicorn tests. The complete COM is **317 bytes**, down from 318 bytes. SHA-256: `5a95a086ed2c520f695d997d896dc765d3b6761e1eb57d83afeb4649f058cfa1`.

A separate page-high-byte experiment was rejected because it failed the initial-position move-count test; this relative-base approach does not rely on page alignment.


## 2026-12-24 — Share Horse/Bishop and Dragon/Rook direction suffixes

The direction table now stores each Horse list as its four step moves followed by Bishop's four sliding moves, and each Dragon list as its four diagonal step moves followed by Rook's four sliding moves. Bishop and Rook lookup entries point into those suffixes, so the duplicated slider directions and separate terminators disappear.

GitHub Actions Tiny target assembler probes Run #91 (run ID `51563167537`) passed the 69-case Unicorn differential suite. Full DOS COM: **307 bytes**, down 10 bytes / 3.15% from 317 bytes. SHA-256: `bfa8eae135efe0b898ae84e895c252899f180a9bb7b85ed68fd81c992447a869`.

This is still pseudo-legal board-move generation, not a complete Shogi opponent.


## 2026-12-24 — Share Silver movement as a King-list suffix

The King direction list is now arranged as three unique orthogonal steps followed by the five Silver directions. The Silver lookup points into that suffix, eliminating its own five direction bytes and terminator. Horse/Bishop and Dragon/Rook suffix sharing remain.

GitHub Actions Tiny target assembler probes Run #96 (run ID `51563487321`) passed all 69 Unicorn differential cases. The full DOS COM is **301 bytes**, down 6 bytes / 1.95% from 307 bytes. SHA-256: `9062c1aad74df4b3d884bacd7298667bd7bfebb1340dbc0705c0759b008207b5`.

This remains pseudo-legal board-move generation only.


## 2026-12-24 — Gold/King suffix-sharing alternative

The direction table was rearranged to place the King's two unique diagonal steps before Gold's six directions. Gold points into the King list's suffix, eliminating the separate Gold list; Silver now has its own list. Horse/Bishop and Dragon/Rook suffix sharing remain.

GitHub Actions Tiny target assembler probes Run #101 (run ID `51563892299`) passed all 69 Unicorn differential cases. The full DOS COM is **300 bytes**, one byte smaller than the Silver/King-shared 301-byte variant. SHA-256: `2ca8249f4d2524e508eee208618cbe4c485844945d416fbe84985c604be73cf2`.

This is still a pseudo-legal move generator and not a playable Shogi engine.


## 2026-12-24 — Zero-pair terminated move list

The separate 16-bit move counter was removed. Moves are now emitted as source/destination byte pairs and terminated by `(0,0)`. All valid source and destination mailbox indices are nonzero, so the pair is unambiguous. A single `xor ax,ax; stosw` at the end replaces the counter initialization and per-move increment.

GitHub Actions Tiny target assembler probes Run #106 (run ID `51564471413`) passed all 69 Unicorn differential cases, and the test parser checks for the terminator.

The full DOS COM is **293 bytes**, down 7 bytes / 2.33% from 300 bytes. SHA-256: `74cc54ea165ff81783cf3fd5a1f79ca02b03f7cba81f79772fe54030cd60c06e`.

This remains pseudo-legal board-move generation only.


## 2026-12-24 — Move state clearing into initial zero-fill

The 15-byte hand/side state block is now zeroed immediately after AX is cleared for the playable-board zero-fill. This removes the later state-clear block and its second `xor ax,ax`.

GitHub Actions Tiny target assembler probes Run #111 (run ID `51565018810`) passed the start-position test and all 69 Unicorn move-generation cases. Full COM: **291 bytes**, down 2 bytes / 0.68% from 293 bytes. SHA-256: `53a2065336a708430821b8cab82b2ab444a1724d890d5a5b47bf9b43fc23cea8`.


## 2026-12-24 — Indexed displacement stores in the start-position initializer

The four initial Rook/Bishop placements now load the board base into SI and use short `[si+disp8]` stores instead of four absolute 16-bit-address stores.

GitHub Actions Tiny target assembler probes Run #116 (run ID `51565473252`) passed the exact start-position/state check and all 69 Unicorn differential cases. The complete COM is **290 bytes**, down one byte from 291. SHA-256: `ff47d56d2802937ab6e1e7e7531c50cadbe7cff581bdc019428e7dd797fe6609`.


## 2026-12-24 — Reuse SF to stop captured rays

After a move is emitted, the generator now uses the sign flag left by the earlier destination classification. Empty squares have SF=0 and continue the ray; enemy captures have SF=1 and terminate it. MOV/STOSW preserve the flags, so the extra destination memory comparison can be removed.

GitHub Actions Tiny target assembler probes Run #121 (run ID `51565921449`) passed all 69 Unicorn cases, including friendly blockers and enemy captures. Full DOS COM: **287 bytes**, down 3 bytes / 1.03% from 290 bytes. SHA-256: `b48effdaad67d1051e71b5b0df7a0cb4493469252cddf49dc80cd17607d9996c`.


## 2026-12-24 — Shorter source-square side-bit addressing

The orientation test now initializes BX from BP first, then checks `[bx]` instead of `[bp]`. This uses the shorter 8086 zero-displacement addressing form and then advances BX by the movement delta.

GitHub Actions Tiny target assembler probes Run #126 (run ID `51566323014`) passed all 69 Unicorn differential cases. Full DOS COM: **286 bytes**, down one byte from 287. SHA-256: `3b8215804283ab7462e4e486c5cdcb077de671fa8c8ed01df844b199221456f8`.


## 2026-12-24 — One-byte XCHG for direction-register transfer

The direction delta now moves from AX to DX with `xchg ax,dx`, a one-byte 8086 instruction, rather than `mov dx,ax`. AX's previous contents are dead and are overwritten before use.

GitHub Actions Tiny target assembler probes Run #131 (run ID `51566705003`) passed all 69 Unicorn differential cases. Full DOS COM: **285 bytes**, down one byte from 286. SHA-256: `b481d8c51b54f2cdc4d2ab262cd98de0b9cc0b82fdb8cae0aa544e9a8a0f7569`.


## 2026-12-24 — LODSB direction-table traversal

The direction-table loop now uses `lodsb` instead of `mov al,[si]` plus `inc si`. CLD is executed at entry, so SI increments in the required forward direction. SI is preserved around the piece generator.

GitHub Actions Tiny target assembler probes Run #136 (run ID `51567091360`) passed the 69-case Unicorn suite. Full DOS COM: **283 bytes**, down 2 bytes / 0.70% from 285 bytes. SHA-256: `a42a7985de65c229259500651a072ae284c3c04a6d7f9d55c54faa266583fd1e`.


## 2026-12-24 — LOOP-based ray countdown

The ray walker now advances BX and uses 8086 `loop .ray` to decrement the 1-or-9 step count in CX, replacing separate DEC CL, JZ and JMP instructions. The outer scan count is 143 or less, so CH is zero when the piece routine is called; the routine saves CX and sets only CL.

GitHub Actions Tiny target assembler probes Run #141 (run ID `51567522504`) passed all 69 Unicorn differential cases. Full DOS COM: **279 bytes**, down 4 bytes / 1.41% from 283 bytes. SHA-256: `974c774938097daeb81f4e8cf191368f27eda38599055b288c75ecdaf0ea182a`.

This relies on keeping the outer scan count below 256. The program remains a pseudo-legal move generator only.


## 2026-12-24 — Capture the source pointer before LODSB

The board scan now copies SI to BP before LODSB, while SI still points at the current mailbox square. Previously, it copied the incremented SI after LODSB and then decremented BP. Moving the copy earlier removes DEC BP.

GitHub Actions Tiny target assembler probes Run #150 (run ID `51568737923`) passed the exact start-position check and all 69 Unicorn move-generation cases. Full DOS COM: **278 bytes**, down 1 byte / 0.36% from 279 bytes. SHA-256: `506956dfdbe30f252c9cd2fe6f64871a41b4572a48010ce2592f864d283c0c2a`.

Nearby rejected alternatives were also recorded: INC/DEC square classification had no net size change, while SBB-based ray-length selection increased the image to 280 bytes.


## 2026-12-24 — XOR-first piece scan

The outer scan now XORs the loaded square directly in AL with the side-to-move byte. A matching side cancels bit 7, leaving the piece kind in AL for the XLAT lookup; an opposing side is skipped by the sign flag. Empty/sentinel values that reach the range check are rejected after decrement. The redundant temporary copy to DL and low-nibble mask are removed.

GitHub Actions Tiny target assembler probes Run #155 (run ID `51569069975`) passed the start-position test and all 69 Unicorn differential cases. The full DOS COM is **274 bytes**, down 4 bytes / 1.44% from 278 bytes. SHA-256: `0e9c7f7a61e480abe8fa0d38706521c9d6bba30cc67d660fee600481722a2d4c`.

This is still only pseudo-legal move generation, not a playable Shogi program.


## 2026-12-24 — XCHG/LEA direction-list pointer construction

The piece routine now uses `xchg ax,si; lea si,[bx+si]` to add the selected relative direction-list offset to the table base. SI's previous value was already saved, so it can be exchanged freely. This is shorter than `mov si,bx; add si,ax`.

GitHub Actions Tiny target assembler probes Run #160 (run ID `51569408623`) passed the exact initial-position check and all 69 Unicorn differential cases. The full DOS COM is **273 bytes**, down one byte from 274. SHA-256: `b6e79741684131ee43e388328087749fc4c8b5e288fe013d75eec0454b863cf8`.


## 2026-12-24 — Reuse CX for the zero move-list terminator

The outer scan counter has reached zero after its final LOOP. The output terminator can therefore be written by exchanging AX with CX and executing STOSW, replacing XOR AX,AX plus STOSW.

GitHub Actions Tiny target assembler probes Run #165 (run ID `51569768406`) passed the exact initial-position test and all 69 Unicorn cases. The complete DOS COM is **272 bytes**, down one byte from 273. SHA-256: `092361df12a669f3a97d2a9874d1e3b745d08d7c7c6bc456bd0f19ea1c2f2f22`.


## 2026-12-24 — Zero-index dispatch for empty and sentinel cells

The side-XOR scan now masks AL to its low nibble and uses a 16-byte piece-offset table. Entries 0 and 15 both contain zero: an empty Black-side square maps to 0, while a White-side sentinel maps to 15. Both enter a zero-terminated direction list and return no moves. Opposite-side pieces and the remaining empty/sentinel cases are still rejected by the sign flag.

GitHub Actions Tiny target assembler probes Run #170 (run ID `51570094432`) passed the start-position test and all 69 Unicorn differential cases. The full DOS COM is **270 bytes**, down 2 bytes / 0.74% from 272. SHA-256: `0ae724e4a66ab61a04c6c1c819f5fa7f8131ed30a8f767b89362c95ebad8b3ea`.


## 2026-12-24 — 0x0f mailbox sentinel encoding

Mailbox sentinels now use 0x0f rather than 0xff. This value lets the side-XOR scan map a Black-side sentinel to lookup index 15, whose table entry is zero; a White-side sentinel becomes 0x8f and is skipped by the sign check. Empty cells similarly map to zero entry 0 or are skipped. Valid own pieces become 1–14 and index their movement lists directly. The scan's AND AL,0x0f is removed. The ray walker compares against the new 0x0f sentinel.

GitHub Actions Tiny target assembler probes Run #175 (run ID `51570484179`) passed the exact initial-position test and all 69 Unicorn differential cases. Full DOS COM: **268 bytes**, down 2 bytes / 0.74% from 270. SHA-256: `013c9d3866d1a36649d0c734aa037daaf2c1218aa860b50a67df8c78616336e8`.
