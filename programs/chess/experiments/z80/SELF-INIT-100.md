# 100-byte self-initializing Z80 terminal board editor

**Experimental size-target component**

This image is exactly **100 bytes** in the pinned machine-code manifest. It initializes and displays a standard chess starting position, accepts a source and destination square as two character codes, moves one byte in a 64-square RAM board, and repeats.

**It is not a chess game.** It does not validate legal moves, track turns, implement chess-specific rules, determine checkmate/draws, or select a computer reply. It is a self-initializing text board editor and move demonstrator.

## Exact 100-byte payload

Expected binary SHA-256:

`e0eeb99ff376e315d4992ef4ab4d4081d100a3f032f36cd354fdcf37133839bd`

Build source: `text-loop-100.asm`.

The 100-byte count includes the instruction stream and its 16-byte piece-pattern table. It excludes the ZX Spectrum ROM and its keyboard/display routines, RAM used for the 64-byte board, the loader/BASIC command used to start the image, and the external Z80 CPU hardware. No chess engine or other external software library is called.

## Board and starting position

The program creates a 64-byte board at RAM address `0x9000`. Squares are stored linearly: a1=0, b1=1, …, h1=7, a2=8, and h8=63. Empty squares are period characters.

It fills all squares with periods, copies the 16 white starting pieces from its embedded pattern, and creates the black pieces by toggling the ASCII case bit (XOR 0x20). The resulting starting position is:

```
RNBQKBNR
PPPPPPPP
........
........
........
........
pppppppp
rnbqkbnr
```

The display prints one row at a time using carriage return (CR) after each eight squares. No rank/file labels, borders, prompt text, score, or other GUI decoration are present.

## Two-character square input

Input is a deliberately compact symbol code, not algebraic notation or UCI. A square index `n` is entered as the Spectrum keyboard character whose ROM character code is `33+n`, for n=0..63. For example, a1 maps to code 33 (!), e2 to code 45 (-), e4 to code 61 (=), and h8 to code 96.

Enter the source-square symbol, followed by the destination-square symbol. The image subtracts 33 by adding 0xDF to each character code and uses the resulting value as a linear board index. Thus e2e4 is entered as the two keys corresponding to '-' then '='.

The Spectrum keyboard has normal, Caps Shift, Symbol Shift, and Extended-mode mappings. Some values in this 64-character range require Symbol Shift or Extended mode. The image itself does not display a mapping legend or switch keyboard modes. The exact physical-key sequence must be verified on a real Spectrum keyboard; Z80Ex tests provide already-decoded character codes through LAST_K and do not test the physical keyboard matrix.

## Platform and runtime assumptions

- CPU/computer: Sinclair ZX Spectrum 48K-compatible Z80 system.
- Load address: decimal 30000 (0x7530).
- Load the flat image into memory at 30000 (for a Spectrum tape block, the loader/header is a separate wrapper), then start from BASIC with `RANDOMIZE USR 30000`.
- Keyboard: ZX Spectrum ROM keyboard scan updates LAST_K at decimal address 23560 (0x5C08).
- Text output: ROM PRINT-A routine at RST 16 (0x0010).
- ROM calls must preserve BC, DE and HL as expected by the Spectrum PRINT-A entry.
- Maskable ROM keyboard interrupts must remain enabled.
- The keyboard must be in L/C alpha mode with Caps Lock off and decode the intended direct character codes; this image does not initialize the K-mode or Caps Lock flags.
- RAM at 0x9000..0x903F is overwritten by the program during initialization.

The ROM/firmware services and physical keyboard are external runtime dependencies. They are not counted in the 100-byte image; this is an engineering measurement, not an official Guinness measurement definition.

## What is deliberately not implemented

- legal-move validation or piece ownership checks;
- side-to-move and turn enforcement;
- pawn movement rules, double-step, promotion, en passant;
- castling;
- king safety, check, checkmate, stalemate;
- repetition, 50/75-move rules or other draw adjudication;
- computer move generation or opponent search;
- score, clocks, resignation, or a game-end screen.

A player can move any source byte to any destination byte. For example, this can move an empty square, move the opponent's piece, or move a rook like a knight. That is why this component must not be labelled as playable chess.

## Verification

The C harness `test_text_loop_100.c`:
- poisons board RAM before every test to prove the image initializes the starting position itself;
- uses the standard 8×8 initial position as an independent oracle;
- provides delayed input through a LAST_K test double;
- captures the Spectrum PRINT-A calls;
- compares both 72-byte screen frames and the final 64-byte RAM board;
- executes all 64×64 = **4,096** source/destination combinations.

The separate Python `verify_self_init.py` interpreter implements only the Z80 opcodes used by this image. It repeats the 4,096 cases and checks both rendered boards and RAM state. It models RST 16 as PRINT-A followed by RET and LAST_K as a delayed test keyboard. It is not a full Z80, Spectrum ROM, or physical keyboard emulator.

The GitHub Actions workflow assembles the source with Debian z80asm, checks the complete 100-byte image against the expected byte string and SHA-256, then runs the Z80Ex and independent subset-interpreter tests. The workflow result is the authority for the current committed source; a locally simulated byte string is not a substitute for a successful assembler run.
