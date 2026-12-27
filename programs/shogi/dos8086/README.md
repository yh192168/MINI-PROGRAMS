# DOS COM Shogi experiments

These 8086 flat-binary files are size experiments. Read every byte count
together with the program's actual rule and interaction contract.

## Current smallest interaction prototype: 293 bytes

- Source: `shogi_tiny_game_v3.asm`
- Format: DOS COM, 8086
- Assembler: NASM 3.01
- Build: `nasm -f bin programs/shogi/dos8086/shogi_tiny_game_v3.asm -o shogi-tiny-game-v3.com`
- Size: **293 bytes**
- SHA-256: `5adba2145fcdd55dde2d336fa2759daef8a40e06b57d815f6c42ca027e25d88f`
- CI: [run 52040681934](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040681934)

NASM `-Ox` produces the same 293-byte executable and the same hash.

The v3 candidate includes two source-level reductions: v2 moved initial-position
setup directly after the COM entry point, removing the separate initialization
call and return (4 bytes); v3 keeps the signed move offset in DI and uses
`lea bx,[bp+di]` instead of a three-instruction address calculation (2 bytes).

The human types four digits: source row, source file, destination row,
destination file. For example, `6252` moves from row 6/file 2 to row 5/file 2.
The computer prints a deterministic reply. Ctrl-C terminates the program.
The executable maintains its board internally and has no companion engine or
external board-state helper.

**This is not standard Shogi.** Human moves are trusted and are not validated.
Captured pieces are discarded. Promotion, drops, hands, captured-piece
demotion, sliding-piece range, king safety, checkmate and repetition are not
implemented. The computer chooses the first available one-step pseudo-legal
destination. Therefore, the 293-byte result does **not** meet the standard
Shogi 300-byte objective and must not be presented as a smallest-standard-
Shogi record.

The v3 tests run both the normal and `-Ox` binaries under Unicorn. They input
two human moves, check the two deterministic computer replies, verify the
resulting board state for both sides, and test Ctrl-C termination. This verifies
only the explicitly reduced behavior above.

## Previous measured versions

| Source | Size | Change |
|---|---:|---|
| `shogi_tiny_game.asm` | 299 B | First tested trusted-input interaction prototype |
| `shogi_tiny_game_v2.asm` | 295 B | Initialization falls through from the entry point |
| `shogi_tiny_game_v3.asm` | **293 B** | Uses DI plus LEA for move destination calculation |

v1 hash: `514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31`  
v2 hash: `29f577f1e8eaf15d0ea9278cbcbe82e4c7964b1e917daec97476c75c4beef07f`

## Other component and prototype sizes

| Source | Size | Contract |
|---|---:|---|
| `shogi_movegen.asm` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| `shogi_ram_movegen.asm` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| `shogi_minimal_game.asm` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |

The verified human-playable standard-rule-oriented terminal baseline remains
the separate 4,816-byte freestanding Linux x86-64 executable described in
`programs/shogi/terminal/README.md`.
