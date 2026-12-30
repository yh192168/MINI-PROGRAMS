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

The current verified one-load ELF is **4,128 bytes** after stripping and
removing non-loadable section metadata. It uses GCC 15.2.0 on Ubuntu 26.04,
Linux x86-64. The release SHA-256 is
`94c71f4a35d0d1df163a903270ed4168276c8479dc170fc57df53f19f3459577`.
GitHub Actions [terminal run 52690980719](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52690980719)
passed the exact terminal interaction tests; [size-matrix run 52690824272](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52690824272)
also assembled and tested the same 4,128-byte candidate. The matrix-selected
profile is `gcc-compact-start`.

The Makefile uses `terminal/start_compact.S`. This omits a redundant stack
realignment because the System V AMD64 ABI guarantees 16-byte alignment at
process entry. The call then gives the C function the ABI-required entry
alignment. It also omits RBP initialization because this build has no frame
pointers or unwind tables, and uses a byte-sized syscall-number load because
`tiny_terminal_main` returns zero. These changes are tested by the same
post-strip interaction tests. The terminal-only `MINI_SHOGI_ASSUME_MOVE_CAPACITY`
flag remains guarded by the documented 523-slot capacity proof.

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
| Compact process startup + shared-search, GCC 15.2 | **4,128** | current release; SHA above |
| Previous startup + shared-search, proven capacity | 4,144 | previous release |
| Shared-search, default GCC pass settings | 4,176 | previous matrix minimum |
| Shared-search, no dominator opts | 4,192 | +64 B vs current |
| Shared-search, no tail merge | 4,192 | +64 B vs current |
| Shared-search, in-place move variant | 4,272 | +144 B vs current |
| Earlier shared-search profile | 4,208 | previous release |
| Trusted generated-move profile | 4,496 | previous release |
| Compact-UI profile | 4,656 | previous release |
| Original compact ELF | 4,816 | previous release |

All matrix candidates were stripped and run through the same interaction test
before being measured. The 4,128-byte Makefile release was rebuilt, stripped,
trimmed and re-tested by CI run 52690980719.

## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The 4,128-byte Linux
ELF is the verified playable baseline. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.
