# Othello DOS COM v1 - RAM-input move selector

## Executable
- CPU: Intel 8086 instruction set only.
- Format: flat DOS COM, assembled with NASM -f bin, org 100h.
- No DOS file input, C runtime, dynamic loader, or external library.

## Caller contract
- DS and SS point to the COM program's segment (the normal DOS COM startup arrangement; BP-based board reads use SS).
- The caller places a 10x10 mailbox board at DS:1000h.
- Border cells (row/column 0 and 9) are 0Fh.
- The 8x8 playable area uses 00h for empty, 01h for side-to-move, and 02h for opponent.
- The input is a normalized position: side-to-move is always code 1.
- The program checks all eight rays. The mailbox border stops rays without per-step row/column checks.
- The first legal square in row-major order is returned at DS:1200h.
- Output is one byte: 0-63 = move index, 64 = PASS, 65 = END.
- The COM terminates through DOS INT 20h.

## Scope
This is a position-to-move selector, not a complete playable game. It does not apply flips, retain match history, render a board, or read files. The caller normalizes the side-to-move and supplies the mailbox. This is deliberately comparable in style - not yet in exact functionality - to the Shogi 145-byte RAM-input pseudo-legal generator.

## Verification
The DOS image is executed in a 16-bit x86 emulator with poisoned general-purpose registers, DF=1, and independent Othello rules oracle positions. The measured file includes the complete flat COM image; the emulator and test harness are not part of it.
