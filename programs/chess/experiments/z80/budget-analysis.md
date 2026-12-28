# 100-byte feasibility notes

## First measured component: keyboard and text output

The Z80 experiment in z80/rom-echo.asm uses the Sinclair ZX Spectrum ROM:
- LAST_K polling at decimal address 23560;
- RST 16 for printing the typed character;
- 12 bytes of machine code, if the pinned assembler check passes.

This is only a one-character echo loop. It does not read four move coordinates, draw a board, store chess state, validate moves, or select a computer response.

## Measured coordinate input component

The 43-byte `uci-input.asm` routine reads four coordinate characters from LAST_K and converts them to two 0–63 square indices. Its binary hash is `6c654d1b33b070cd1b03ca405f577c20b23e409c7fe2191c6cab508fdf519105`. It consumes **43% of the entire 100-byte budget** before any board display, state storage, legality checking, move application, or computer reply. The assembled parser was executed in the Z80Ex emulator and passed all 4,096 source/target square pairs in [GitHub Actions run #52045770978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52045770978). The harness supplies test key bytes through a LAST_K mock; it does not emulate the Spectrum ROM keyboard scanner.

This makes a 100-byte *interactive human-vs-computer game* an extreme stretch target. It is not a proof of impossibility: a different input representation, platform service, or record-approved game contract could change the budget. No runtime service is treated as free; Spectrum ROM dependence remains disclosed.

## Published move-generation component

The older 352-byte ChesSkelet Z80 source published on Code Golf Stack Exchange marks its shared move-list generator as 92 bytes plus a 9-byte add-to-list path. That one routine family is already larger than the 100-byte target. This figure refers to that source listing, not a proven lower bound for all possible chess algorithms.

Reference: https://codegolf.stackexchange.com/questions/45179/smallest-chess-program/45544

## Consequence

A simple byte-cutting port of the 352-byte ChesSkelet design is unlikely to reach 100 bytes. It will require a different representation or a much narrower externally agreed contract. The remaining experiments will compare:
1. changing how moves are enumerated and encoded;
2. making the environment supply more work, while counting and disclosing the ROM dependency;
3. a no-search deterministic legal-move responder versus the current weak-search model;
4. whether a two-player terminal board can be smaller than a human-vs-computer game.

A smaller profile is not called the target game unless it passes the exact behavior contract. The 100-byte target remains unchanged.

## End-to-end terminal baseline

The **84-byte** `text-loop.asm` binary includes ASCII board output, four-key coordinate input, state mutation, and a redraw loop. Exact SHA-256: `b56ab580656260dd770d3830faad51f19ad5e9f891516879df5730903a6c3dc2`. [GitHub Actions run #52047163505](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047163505) verified the byte sequence and passed the emulator test: 144 display calls, two matching board renderings, and a correct e2e4 state update.

The 84-byte figure still relies on a preloaded RAM board. It has 16 bytes left in a 100-byte budget, with no legal-move enforcement, chess-specific state/rules, or computer response. The target cannot be called achieved by this component.
