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

The current verified one-load ELF is **4,144 bytes** after stripping and
removing non-loadable section metadata. It uses GCC 15.2.0 on Ubuntu 26.04,
Linux x86-64. The release SHA-256 is
`da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`.
GitHub Actions [terminal run 52924667489](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52924667489)
passed the current terminal build and interaction tests. The tested size matrix selected
`gcc-shared-search-proven-capacity`, also 4,144 bytes with the same hash.
The normal Makefile release target now enables the terminal-only `MINI_SHOGI_ASSUME_MOVE_CAPACITY` proof flag; it uses default GCC pass settings.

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
| Shared-search, default GCC pass settings | **4,176** | selected |
| Shared-search, no dominator opts | 4,192 | +16 B |
| Shared-search, no tail merge | 4,192 | +16 B |
| Shared-search, in-place move variant | 4,272 | +96 B |
| Earlier shared-search profile | 4,208 | previous release |
| Trusted generated-move profile | 4,496 | previous release |
| Compact-UI profile | 4,656 | previous release |
| Original compact ELF | 4,816 | previous release |

All matrix candidates were stripped and run through the same interaction test
before being measured. The 4,176-byte default-pass build is a historical comparison; the current selected terminal release is 4,144 bytes, verified by the terminal run above.

## Size target and scope distinction

The smallest verified integrated one-step selector is the 55-byte Z80 raw binary, with caller-supplied mailbox memory and an explicit sentinel guard. It is not a playable game and does not implement full Shogi movement or rules. The historical 100-byte DOS COM selector threshold was met by a separate 91-byte 8086 component; the RAM-input DOS COM generator that emits all pseudo-legal board moves is 145 bytes and remains above 100 bytes. These are different contracts and must not be combined into one size claim.

The current human-playable standard-start Linux x86-64 terminal ELF is **4,144 bytes**. It includes the board, input/output, legal-move filtering, hands/drops and the documented rule checks, so its size is not comparable to a move-selector component. See `../docs/microcomponent-size-matrix.md`, `../docs/100-byte-target.md` and `../docs/record-definition.md`.
