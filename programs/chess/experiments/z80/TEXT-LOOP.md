# Z80 84-byte text-board move loop

**Experimental terminal component, not a legal chess game.**

Target: Sinclair ZX Spectrum 48K Z80, loaded at decimal address 30000 and started from BASIC with `RANDOMIZE USR 30000`.

## Behavior

1. Display the 64-byte board at `0x9000..0x903F` as eight lines of eight ASCII characters. A zero byte is printed as a dot. The display order is a1 through h8 (rank 1 first).
2. Read four lowercase coordinate characters such as `e2e4` from the Spectrum LAST_K system variable at decimal address 23560.
3. Move the byte at the source square to the destination square and clear the source.
4. Return to the top and display the updated board.

The display uses the Spectrum ROM's one-byte `RST 16` PRINT-A entry. The ROM routine preserves all registers except AF, so the B loop counter and HL board pointer survive the character output call. The ROM is an explicit runtime dependency.

## Measurement

The build is pinned in `.github/workflows/chess-z80.yml` and is designed to produce an 84-byte flat Z80 image. The exact byte sequence and SHA-256 will be recorded when the assembler/verification workflow passes.

The 64-byte board must already be present in RAM at `0x9000`; this program does not initialize the standard chess position or embed its starting layout. The test harness supplies a standard starting ASCII board before execution. The 84-byte figure is therefore only the code image, not a self-contained game package.

## Rule exclusions

This is a terminal board editor, not a playable chess implementation:
- no piece ownership or turn checks;
- no legal-move geometry or sliding-piece path checks;
- no king-safety, check, checkmate, or stalemate handling;
- no pawn rules, promotion, castling, or en passant;
- no computer opponent;
- no initial position setup.

It is useful for measuring the minimum text output + move input + raw state-update path. It is not a Guinness record candidate.

## Verification model

`test_text_loop.c` seeds a known ASCII board and supplies the keystrokes `e2e4` by mocking LAST_K. It replaces the ROM routine at address 16 with a RET stub and captures A at every RST 16 entry. It checks the entire initial board output, the entire updated board output, and the resulting 64-byte RAM board. It validates the intended ROM call interface and program control flow, but does not emulate the Spectrum ULA or actual keyboard scanning.

## Build

```sh
sudo apt-get install z80asm libz80ex-dev
mkdir -p build/chess-z80
z80asm -o build/chess-z80/text-loop.bin programs/chess/experiments/z80/text-loop.asm
cc -std=c11 -O2 -Wall -Wextra -Werror programs/chess/experiments/z80/test_text_loop.c -lz80ex -o build/chess-z80/test-text-loop
build/chess-z80/test-text-loop build/chess-z80/text-loop.bin
```
