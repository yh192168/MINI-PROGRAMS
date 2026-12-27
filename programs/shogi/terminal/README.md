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

The current verified one-load ELF is **4,176 bytes** after stripping and
removing non-loadable section metadata. It uses GCC 15.2.0 on Ubuntu 26.04,
Linux x86-64. The release SHA-256 is
`e577a0d8a5bec8ddc66a2cc396dba03f33c5292d3281d9e3ddbbd3bf0ad67bc0`.
GitHub Actions [terminal run 52065245299](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52065245299)
passed the exact terminal interaction tests. The tested size matrix selected
`gcc-one-load-shared-search-default`, also 4,176 bytes with the same hash.
The normal Makefile release target now uses these default GCC pass settings.

The terminal uses one first-legal-action search routine for two purposes:
it checks for a human-side legal action on a temporary position copy and
selects/applies the computer's first legal action on the live position.
This replaces a separate legal-move-existence search loop. Move generation,
promotion and mandatory-promotion checks, king safety, hand inventory,
drops, nifu, dead-rank restrictions and pawn-drop-mate checks remain active.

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
before being measured. The 4,176-byte normal release is tested again by CI.

## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The 4,176-byte Linux
ELF is the verified playable baseline. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.
