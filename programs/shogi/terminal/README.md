# MINI-SHOGI terminal player

A text-only, human-versus-computer Shogi game. No GUI, terminal UI library,
C runtime, dynamic library, or external engine is used.

Build on Linux x86-64 with GCC 15.2 or a compatible GCC release:

```sh
make terminal-build
./mini-shogi-terminal
```

You play Black. Enter moves in USI square notation, for example `7g7f`,
or drops such as `P*7f`. Add `+` to choose promotion. Enter `q` to quit.
The computer plays White and selects the first legal action; it does not
search or evaluate strategy. The compact board and hands are plain ASCII.

The smallest tested file is a **3,792-byte Linux/i386 ELF32 with an
overlapped program header**, built with GCC 15.2, `-march=i386`,
`-fpack-struct`, and the terminal parser's passed-input-length path. It
combines the 64-byte overlapped header region (rather than the ordinary
84-byte ELF32 header+program-header pair), reordered two-byte `Move` bitfields
(`from:7, promote:2, to:7`), algebraic mailbox-to-board indexing, bitwise
piece-glyph conversion with direct lookup for reachable piece codes, reuse of the same glyph-name table for drop parsing, direct reuse of the generated Move for matched human input, and bounded hand-count formatting. The parser reuses
the input length returned by the line reader instead of scanning for NUL a
second time. The line reader now uses `n < cap - 1` for its storage bound,
which is 4 bytes smaller than the previous `n + 1 < cap` condition. The hand-count bound is valid for the standard-start-only
terminal profile: piece conservation keeps each hand-kind count below 20.
The single `PT_LOAD` program header starts at file offset 32 and overwrites
ELF section-table metadata not needed by the Linux process loader. This is
deliberately non-canonical and Linux-loader-specific; tools expecting
conventional ELF metadata may report it as unusual.

- Size: **3,792 bytes**
- SHA-256: `d6f83a48609653961d73bbc24893118b7bfbcf5ba7729ec2c48e166acc3c40a7`
- Reproduction: `make terminal-size-i386-overlap`
- Verification: Makefile build, packed executable, terminal interaction test,
  and independent size matrix passed in [CI run 52775094420](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52775094420). The same run passed the hand-count, glyph mapping, and all-seven-drop parser tests.
- Runtime: Linux i386; x86-64 Linux requires IA32 compatibility. Not a macOS or ARM executable.

The conventional, sectionless ELF32 build remains available and reproducible with
`make terminal-size-i386`: **3,836 bytes**, SHA-256
`10fbf17db12de24718914e250188576467d36a7f9f4ede4f9ce2a4200773ffa4`
Prefer that format when compatibility with standard ELF inspection tools is
more important than the last 16 bytes.


Build the smallest Linux/i386 profile on Debian/Ubuntu x86 with GCC multilib installed:

```sh
sudo apt-get install gcc-multilib
make terminal-size-i386-overlap
./mini-shogi-terminal-i386-overlap
```

The minimum profile is compiled with `-march=i386`, uses Linux `int 0x80` system calls, and does not require instructions newer than the original i386 ISA. On an x86-64 kernel it
requires IA32 compatibility support; it is not a macOS executable and does
not run on ARM Linux without emulation.

The x86-64 alternative remains available through `make terminal-size`:
**4,128 bytes**, SHA-256
`0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2`,
verified in [terminal run 52733299895](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52733299895).
It uses `terminal/start_compact.S`, which relies on the System V AMD64 ABI's
16-byte process-entry stack alignment, omits unneeded RBP initialization,
and loads the exit syscall number into AL because `tiny_terminal_main`
returns zero. The terminal-only `MINI_SHOGI_ASSUME_MOVE_CAPACITY` flag remains
guarded by the documented 523-slot capacity proof.

The normal `make terminal-build` target intentionally remains the x86-64
build for systems without multilib. Use the explicit i386 target when minimum
file size is the priority.

The terminal uses one first-legal-action search routine for two purposes:
it checks for a human-side legal action on a temporary position copy and
selects/applies the computer's first legal action on the live position.
This replaces a separate legal-move-existence search loop. Move generation,
promotion and mandatory-promotion checks, king safety, hand inventory,
drops, nifu, dead-rank restrictions and pawn-drop-mate checks remain active.

The 523-slot generator buffer is proven sufficient: board pseudo-legal destinations are bounded by the full physical piece inventory at 308 (18 pawns×6 + 4 lances×8 + 4 knights×6 + 4 silvers×6 + 4 golds×6 + 2 bishops×20 + 2 rooks×20 + 2 kings×8). Drop candidates are at most 523 (72 pawn + 72 lance + 63 knight + 79 each silver, gold, bishop and rook); the existing rules test explicitly reaches and asserts the 523 maximum. The terminal preconditions also guarantee valid positions and non-null output arrays, so negative generator returns are impossible. The normal generator API and reference builds keep all defensive checks.

The terminal-only build also prechecks human board-move source/destination
pairs against the pseudo-legal generator before using the trusted generated
move path. The normal reference engine does not enable the terminal-only
trusted path. The extended tests reject pseudo-illegal `7g7e`, an unavailable
promotion `7g7f+`, and a pawn drop `P*7f` when no pawn is held, then verify
legal `7g7f`, a computer reply, board/hands and clean exit.

The compact profile starts only from the standard position. It does not load
arbitrary SFEN positions, track repetition/perpetual-check history, or
adjudicate every tournament ending. It is a minimal playable opponent, not
a strong engine or a complete tournament arbiter. It requires the Linux
kernel; it is not a bare-metal executable.

## Recent size comparison

| Profile | Bytes | Result |
|---|---:|---|
| i386 overlapped-header ELF32 + generated-Move reuse | **3,792** | smallest tested Linux-specific profile; SHA above |
| Conventional i386 ELF32 + `-march=i386 -fpack-struct`, GCC 15.2 | 3,840 | conventional ELF metadata fallback; SHA above |
| x86-64 ELF64 compact process startup + shared-search, GCC 15.2 | 4,128 | compatibility profile |
| Previous x86-64 startup + shared-search, proven capacity | 4,144 | historical profile |
| Shared-search, default GCC pass settings | 4,176 | previous matrix minimum |
| Shared-search, no dominator opts | 4,192 | historical x86-64 variant |
| Shared-search, no tail merge | 4,192 | historical x86-64 variant |
| Shared-search, in-place move variant | 4,272 | historical x86-64 variant |
| Earlier shared-search profile | 4,208 | previous release |
| Trusted generated-move profile | 4,496 | previous release |
| Compact-UI profile | 4,656 | previous release |
| Original compact ELF | 4,816 | previous release |

All matrix candidates were stripped and run through the same interaction test
before being measured. The 3,836-byte conventional ELF32 and 3,820-byte overlapped ELF32
candidates both passed Makefile build and interaction tests in CI run 52767498127;
the size matrix independently selected 3,820 bytes. The C11 Ubuntu/macOS test
workflow also passed all 20 jobs in [run 52767498072](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52767498072). The 4,128-byte x86-64 Makefile release
was rebuilt, stripped, trimmed and re-tested in CI run 52733299895.

## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The smallest verified
playable file is the 3,792-byte Linux/i386 overlapped ELF32; a 3,808-byte
conventional ELF32 and a 4,128-byte x86-64 build
remains available for kernels without i386 compatibility. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.
