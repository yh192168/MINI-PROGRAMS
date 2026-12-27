# Chess

Status: readable 0x88 reference engine plus a verified **3,536-byte freestanding Linux x86-64 executable candidate**.

**Stretch target: a playable chess computer program in 100 bytes or fewer.** The current FEN-to-UCI ELF is retained as a rules/reference baseline. See [the 100-byte target and platform research](100-byte-target.md).

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

## Current minimum candidate

| Candidate | Complete ELF bytes | Compiler flags | SHA-256 |
|---|---:|---|---|
| **Freestanding FEN → UCI, stripped ELF** | **3,536** | GCC 15.2.0, `-Oz -flto -fno-ipa-cp`, `CHESS_TINY_PROFILE` | `b1a87bbf33280fe47460f03a42aca4f5d8ad915349a68647da3f016524da291c` |
| `-Oz -flto -fno-inline-small-functions` | 3,776 | GCC 15.2.0 | `28a36c35c6ffca2d50c5a786097e8a6eea9dc9659a7e7c43e045910ba3e34aaa` |
| `-Oz -flto` | 3,792 | GCC 15.2.0 | `63c9d742c0ed3d267ab82a967c5cb976348d80ac35c062b0d067be6d534a1660` |
| `-Os -flto` | 3,872 | GCC 15.2.0 | `2f21d98c40c765413db28e06e7b321b27655e6aa8ef9f076237e1ceba6f87f54` |
| `-Oz -flto -fno-tree-switch-conversion` | 3,808 | GCC 15.2.0 | `875a1f94bae6ac4be9aa31aada66405240900f78f179d80305647d2e857c293c` |
| `-Oz -flto -fno-ipa-cp` is smallest across the 18 tested compiler variants. | | | |

All values count the **complete loadable ELF image**, including its ELF header and program header. The post-link minimizer removes the unused ELF section-header table while retaining the single `PT_LOAD` segment required by the Linux loader. It does not remove program code or data.

The selected 3,536-byte image is 176 bytes (4.66%) smaller than the previous 3,776-byte candidate, and 520 bytes (12.62%) smaller than the earlier 4,120-byte `-Oz` ELF before section-header removal.

## Runtime and implementation

The executable uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It is statically linked with no C library, dynamic loader, or undefined external symbols. Its input FEN is read into a bounded 256-byte buffer and parsed in place by the compact CLI profile. The readable reference API keeps the const-input, atomic-parse behavior and its external-argument guards; the tiny profile omits checks that are unreachable through its fixed CLI call path.

The optimized build is not a separate chess implementation: it shares the reference move-generation code. The deterministic opponent returns the first legal UCI move. It does not search for a strategically strong move.

## Verification

GitHub Actions run [#51913886395](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913886395) passed the reference engine tests and all 22 size variants, including four combined IPA/tree-optimization profiles. The tiny executable was compared with the reference over **8 valid FEN positions**, including en passant, and both programs rejected **7 invalid FEN inputs**. Each compact variant passed the protocol comparison and had no undefined external symbols.

The reference suite includes:
- initial-position perft depth 4: 197,281 nodes;
- Kiwipete perft depth 3: 97,862 nodes;
- castling, en passant, all four promotions, checkmate and stalemate;
- atomic rejection of malformed FEN and invalid/overflowing move applications.

## Build and test

From the repository root:

```sh
make -C programs chess-build
make -C programs test
make -C programs size
```

The shared size script emits the selected compact executable to `programs/build/size/chess-linux-x86_64` and records its exact byte count and SHA-256. The Chess-specific workflow measures multiple compiler configurations and uploads the executable candidates. The shared size benchmark now uses the 3,536-byte `-fno-ipa-cp` configuration.

## Scope limits

The engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter. The 3,536-byte figure is a reproducible engineering candidate, not an official record.


## 100-byte Z80 experiments

The active experimental branch contains two small Sinclair ZX Spectrum / Z80 terminal board editors:

| Image | Bytes | Scope |
|---|---:|---|
| `text-loop-40.asm` | **40 B** | Reads two compact square symbols, moves one board byte and displays the 72-byte board |
| `text-loop-48.asm` | **48 B** | Same board editor, but clears the Spectrum K-mode and Caps Lock flags before input |

These images require a preloaded 72-byte board at RAM address `0x9000`, Spectrum ROM keyboard scanning through LAST_K, and ROM character output through RST 16. The 48-byte image also assumes the standard Spectrum IY base at `0x5C3A` and normal maskable interrupts. Three of the compact input symbols use Spectrum Extended mode. See [the input mapping and runtime assumptions](experiments/z80/SQUARE-SYMBOL.md).

**Neither image is a chess game.** They do not initialize the starting position, check legal moves, enforce turns, implement chess rules, determine game endings, or play a computer reply. The exact assembly and Z80Ex tests are maintained on the `chess-100b` experimental branch; the current workflow has not yet completed. The 100-byte target remains an experimental goal, not an achieved or Guinness-certified record.


### 100-byte self-initializing Z80 prototype

The experimental branch now includes a **100-byte flat Z80 image** that initializes a standard starting position in a 64-byte RAM board, prints the 8×8 ASCII board, accepts two direct square-symbol keys, moves one byte, and redraws. The 16-byte piece table is included in the 100-byte payload. Its expected SHA-256 is `e0eeb99ff376e315d4992ef4ab4d4081d100a3f032f36cd354fdcf37133839bd`.

See [the exact 100-byte profile and runtime contract](experiments/z80/SELF-INIT-100.md), [assembly source](experiments/z80/text-loop-100.asm), and [exhaustive Z80Ex test](experiments/z80/test_text_loop_100.c).

**This is not a 100-byte chess game.** It permits arbitrary source/destination byte transfers; it has no legal-move validation, turn tracking, special rules, check/mate/draw adjudication, or computer opponent. It relies on Spectrum ROM keyboard/display services and on the expected keyboard character mode. The assembler and full Z80Ex run for the exact source revision are pending; the 100-byte figure is currently an expected, independently simulated binary image, not yet a successful CI build.
