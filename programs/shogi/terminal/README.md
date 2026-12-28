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

The current verified Linux x86-64 one-load ELF is **3,920 bytes** after
stripping and removing non-loadable section metadata. It uses GCC 15.2.0 on
Ubuntu 26.04. SHA-256:
`d6b4b9ccbb7a936ecc87ad7dcb46eb82710b761b780b5f867f49ea64d109d130`.
GitHub Actions run [52080093762](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52080093762)
passed the exact terminal interaction tests.

The separate Linux i386 ELF is **3,400 bytes**, SHA-256:
`8fbef0dc52d35605251c6744d9cf4dfdd6b482d049105ac2e1595814db8bab1c`.
GitHub Actions run [52080093811](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52080093811)
built that exact release and passed the same interaction tests. It uses GCC
15.2.0, `-march=i386`, direct transactional reply application, a shared
move/drop candidate buffer, and the fast glyph mapping and callee-pop (`-mrtd`) internal ABI enabled by the
valid-piece-code invariant. The i386 file is 520 bytes smaller than the
x86-64 file. Its freestanding internal ABI uses a 4-byte stack boundary; all
translation units and the assembly-to-C entry are built and tested together.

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

| Target/profile | Bytes | SHA-256 | Status |
|---|---:|---|---|
| Linux i386, GCC 15.2, direct apply + union buffer + fast glyph + 4-byte stack boundary | **3,400** | `8fbef0dc52d35605251c6744d9cf4dfdd6b482d049105ac2e1595814db8bab1c` | exact release passed |
| Linux x86-64, GCC 15.2, direct apply + union buffer | **3,920** | `d6b4b9ccbb7a936ecc87ad7dcb46eb82710b761b780b5f867f49ea64d109d130` | exact release passed |
| x86-64 matrix, direct apply + union buffer + fast glyph | 3,936 | `135b149c7aba23f7abcace47dbd54d55bd474ae412abb9f78bc42925e7887cf0` | passed; larger than release |
| x86-64 matrix, static shared scratch | 3,984 | `57ac11f954db1ec54caadf85fd5cb0f0a736e0f74d284cd984f07e566c473b31` | passed; rejected |
| Previous x86-64 release | 4,144 | `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2` | historical |

Every selected size is the complete executable file, stripped and with only
non-loadable section metadata removed. The exact file passed the expanded
terminal test (invalid move/drop, range checks, legal move, CPU reply and
clean exit). Matrix-only alternatives are not substituted for release builds.

## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The 3,920-byte x86-64 Linux ELF and 3,400-byte i386 Linux ELF are the current
verified playable builds. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.

## DOS 8086 COM build

The same text-only game also builds as a raw DOS tiny-model COM image using
IA-16 GCC 6.3.0. The uncompressed COM is **4,685 bytes**, SHA-256
`561a8c18d6a7c1505e0936c751b9b10b4a5b1ee0ca8dcf6c35abaf9bd0daad8e`.
GitHub Actions [run 52081971937](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52081971937)
passed three DOSBox-versus-Linux output-parity cases.

UPX 3.96 with its 8086-compatible stub produced a **3,642-byte** self-extracting
COM, SHA-256
`7678c9f346803d85535b2441581e3353172652e7c138ec497a44cbc4abe7c6c1`.
The packed executable passed the UPX integrity test and the same three
behavior-parity cases in [run 52081971914](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52081971914).
The packed DOS COM is still larger than the 3,400-byte Linux i386 ELF.

Linux UPX 4.2.4 declines the minimal ELF files with
`CantPackException: file is too small`; the workflow records this as a
non-packable result while preserving the raw ELF artifacts. DOS COM compression
is therefore a separate successful result, not evidence that Linux ELF packing works.
