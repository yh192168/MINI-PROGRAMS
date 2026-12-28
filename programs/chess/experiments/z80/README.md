# Z80 experiment probes

These are engineering probes, **not chess programs or record candidates**. They isolate the cost of ROM-assisted keyboard input, output, and coordinate parsing on a Sinclair ZX Spectrum 48K target.

## Measured payloads

| Probe | Size | Behavior | SHA-256 |
|---|---:|---|---|
| `rom-echo.asm` | **12 B** | Repeatedly reads one key from LAST_K and echoes it with RST 16 | `aa3a855d31796a2eaf09952478c38c24e1874878c62b871cc00ecf6ce2335827` |
| `move-echo.asm` | **16 B** | Reads and echoes four characters | `81ddec00c614600908694dd71a9e325b5fa6536d223382fe7fbb22ecc8d0cff5` |
| `uci-input.asm` | **43 B** | Reads four lowercase UCI coordinate characters and returns source/target square indices in D/E | `6c654d1b33b070cd1b03ca405f577c20b23e409c7fe2191c6cab508fdf519105` |
| `apply-move.asm` | **10 B** | Copies one source byte to target on the caller-preloaded 64-byte RAM board | `aeea6ac53d0aff6b86ec0e9aa11bd34ec8e8ada12a8d959d61814f1e31075ae5` |
| `move-loop.asm` | **57 B** | Reads coordinates, updates a RAM board, and repeats | `abccc1a9da984f064054bc29dde3b98dbfaf501227f3fcb70e8b397bfd93692b`

These exact payloads are built with Debian `z80asm` and their byte strings are checked in GitHub Actions. The 12 B and 16 B probes are I/O demonstrations only. The 43 B parser does not echo, validate coordinates, display the board, maintain chess state, check move legality, or choose an opponent reply.

## Coordinate parser contract

`uci-input.asm` accepts four characters in the form `a1h8` (lowercase files `a`–`h`, ranks `1`–`8`). It returns:
- D = `rank(source) * 8 + file(source)`
- E = `rank(target) * 8 + file(target)`

The square numbering is a1=0 through h8=63. No move legality is implied.

The parser uses LAST_K at decimal address 23560. The ZX Spectrum system-variable reference describes LAST_K as storing the newly pressed key. The echo probes use ROM routine RST 16 for character output. The ROM is an explicit runtime dependency and is not part of the payload byte count; official record measurement rules have not been obtained, so this is an engineering-only comparison.

## Emulator verification

`test_uci_input.c` runs the assembled 43 B payload on the Z80Ex CPU emulator. The test harness simulates the LAST_K byte becoming available after the program clears it, then checks all 64×64 = 4,096 possible source/target coordinate pairs. It is verification code and its size is not part of the 43 B program. The coordinate parser passed all 4,096 combinations in [GitHub Actions run #52045770978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52045770978). The 10-byte board-copy routine and 57-byte integrated move loop also passed all 4,096 square pairs in [run #52046514813](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52046514813). The 84-byte ASCII board loop passed its end-to-end test in [run #52047163505](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047163505), including all 144 display-character calls and the `e2e4` board update. The harness mocks LAST_K key availability; it does not emulate the Spectrum's keyboard scanner, ROM startup mode, or physical keyboard.

## Build

From the repository root:

```sh
sudo apt-get install z80asm libz80ex-dev
mkdir -p build/chess-z80
z80asm -o build/chess-z80/rom-echo.bin programs/chess/experiments/z80/rom-echo.asm
z80asm -o build/chess-z80/move-echo.bin programs/chess/experiments/z80/move-echo.asm
z80asm -o build/chess-z80/uci-input.bin programs/chess/experiments/z80/uci-input.asm
cc -std=c11 -O2 -Wall -Wextra -Werror programs/chess/experiments/z80/test_uci_input.c -lz80ex -o build/chess-z80/test-uci-input
build/chess-z80/test-uci-input build/chess-z80/uci-input.bin
```

For the original 12-byte echo loop, load at address 30000 and execute `RANDOMIZE USR 30000`. This probe reads a single key, prints it, and repeats.


## Compact terminal board editors

| Image | Bytes | Input / runtime contract | Scope |
|---|---:|---|---|
| `text-loop-40.asm` | **40 B** | Two ASCII square-symbol keys; requires L/C mode, Caps Lock off, Spectrum IM1 keyboard interrupts | Displays and edits a preloaded 72-byte board |
| `text-loop-48.asm` | **48 B** | Same two-key protocol; explicitly clears K-mode and Caps Lock flags through IY-relative ROM system-variable addresses | Safer launch profile; still only displays and edits a preloaded board |

The square symbol is ASCII 33 + (9 × rank + file); e2e4 is entered as `.@`. Three of the 64 square symbols ([, backslash and ]) require Spectrum Extended mode. The complete character/keyboard mapping and runtime assumptions are documented in [SQUARE-SYMBOL.md](SQUARE-SYMBOL.md).

The 40 B and 48 B images are **not chess games**. They do not initialize a starting position, validate legal moves, track turns, implement special moves, or play a computer reply. Their 72-byte board is preloaded by the test harness. The 48 B image additionally assumes IY=0x5C3A and maskable interrupts enabled.

The active GitHub Actions workflow now focuses on the 40 B and 48 B variants plus the earlier 12/16/43/10/57/84 B baselines. It verifies exact binary bytes and executes both square-symbol candidates under Z80Ex with delayed LAST_K test input.


## Independent interpreter check

`verify_square_symbol.py` is a small, separate Python interpreter for just the Z80 instructions used by the 40 B and 48 B candidates. It models Spectrum RST 16 as a PRINT-A operation followed by RET and provides delayed ASCII bytes through a LAST_K test double. It runs all 4,096 source/destination pairs, compares both 72-byte board renderings, checks final RAM contents, and verifies K-mode/Caps Lock flag clearing for the 48 B image.

This is not a full Z80, Spectrum ROM, keyboard-matrix or display emulator. It is an independent cross-check alongside the Z80Ex-based C tests. GitHub Actions runs both implementations over the assembled candidate binaries.
