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

The smallest tested file is a **3,924-byte Linux/i386 ELF32 with an overlapped
program header**. The header region is 64 bytes rather than the ordinary
84-byte ELF32 header+program-header pair. The single `PT_LOAD` program header
starts at file offset 32 and overwrites ELF section-table metadata that the
Linux process loader does not need. This is deliberately non-canonical and
Linux-loader-specific; tools that expect conventional section-header metadata
may report the file as unusual. The exact candidate passed the same terminal
interaction test in [size-matrix CI run 52695277901](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52695277901).

- Size: **3,924 bytes**
- SHA-256: `ded112065e511461debd062e3bda41232c7b4485180fc592b6d10640f4c26b3a`
- Build target: `make terminal-size-i386-overlap` (Makefile reproduction is being checked separately).
- Runtime: Linux i386; x86-64 Linux requires IA32 compatibility. Not a macOS or ARM executable.

The conventional, sectionless ELF32 build remains available and reproducible with
`make terminal-size-i386`: **3,932 bytes**, SHA-256
`51e4f7e14ce94f06e9925213481036ed6d4f2f177e3e9c043c01bad667549bd8`.
Prefer that format when compatibility with standard ELF inspection tools is
more important than the last 8 bytes.

The smallest verified playable terminal artifact is a **3,932-byte ELF32/i386**
executable after stripping and removing non-loadable section metadata. It uses
GCC 15.2.0 with `-m32 -Oz -flto`, a 4-byte internal stack-boundary profile, a compact non-returning Linux exit
path, a reordered two-byte `Move` bitfield (`from:7`, `promote:2`, `to:7`), and a single-load ELF layout.
SHA-256:
`51e4f7e14ce94f06e9925213481036ed6d4f2f177e3e9c043c01bad667549bd8`.
The exact `gcc-i386-stack4-nohlt-lto` candidate passed the terminal interaction
test in [size-matrix run 52693118537](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52693118537).

Build the smallest profile on Debian/Ubuntu x86 with GCC multilib installed:

```sh
sudo apt-get install gcc-multilib
make terminal-size-i386
./mini-shogi-terminal-i386-stripped
```

The i386 executable uses Linux `int 0x80` system calls. On an x86-64 kernel it
requires IA32 compatibility support; it is not a macOS executable and does
not run on ARM Linux without emulation.

The x86-64 alternative remains available through `make terminal-size`:
**4,128 bytes**, SHA-256
`94c71f4a35d0d1df163a903270ed4168276c8479dc170fc57df53f19f3459577`,
verified in [terminal run 52690980719](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52690980719).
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
| i386 ELF32 + 4-byte stack ABI + LTO, GCC 15.2 | **3,932** | smallest verified profile; SHA above |
| x86-64 ELF64 compact process startup + shared-search, GCC 15.2 | 4,128 | compatibility profile |
| Previous x86-64 startup + shared-search, proven capacity | 4,144 | historical profile |
| Shared-search, default GCC pass settings | 4,176 | previous matrix minimum |
| Shared-search, no dominator opts | 4,192 | +64 B vs current |
| Shared-search, no tail merge | 4,192 | +64 B vs current |
| Shared-search, in-place move variant | 4,272 | +144 B vs current |
| Earlier shared-search profile | 4,208 | previous release |
| Trusted generated-move profile | 4,496 | previous release |
| Compact-UI profile | 4,656 | previous release |
| Original compact ELF | 4,816 | previous release |

All matrix candidates were stripped and run through the same interaction test
before being measured. The 3,948-byte ELF32 matrix candidate passed its
interaction test in CI run 52691978632; the 4,128-byte x86-64 Makefile release
was rebuilt, stripped, trimmed and re-tested in CI run 52690980719.

## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The smallest verified
playable baseline is the 3,948-byte Linux i386 ELF; a 4,128-byte x86-64 build
remains available for kernels without i386 compatibility. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.
