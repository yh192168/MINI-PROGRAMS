# DOS COM Shogi experiments

These 8086 flat-binary files are size experiments. Read every byte count
together with the program's actual rule and interaction contract.

## Current smallest interaction prototype: 288 bytes

- Source: `shogi_tiny_game_v4.asm`
- Format: DOS COM, 8086
- Assembler: NASM 3.01
- Build: `nasm -f bin programs/shogi/dos8086/shogi_tiny_game_v4.asm -o shogi-tiny-game-v4.com`
- Size: **288 bytes**
- SHA-256: `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73`
- CI evidence: [run 52041176135](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041176135)

NASM `-Ox` produces the same 288-byte executable and the same SHA-256.

The candidate uses file-row coordinate input, for example `2625`, and prints
computer moves in the same coordinate order. It replaces the earlier
two-instruction coordinate swaps with a representation that matches the
mailbox layout, and uses a sign-bit test for occupied squares. The human types
four digits for source file, source row, destination file, and destination row.
The computer prints a deterministic reply. Ctrl-C terminates the program.
It maintains its board internally and has no companion engine or external
board-state helper.

**This is not standard Shogi.** Human moves are trusted and are not validated.
Captured pieces are discarded. Promotion, drops, hands, captured-piece
demotion, sliding-piece range, king safety, checkmate and repetition are not
implemented. The computer chooses the first available one-step pseudo-legal
destination. Therefore, the 288-byte result does **not** meet the standard
Shogi 300-byte objective and must not be presented as a smallest-standard-
Shogi record.

The v4 tests execute both normal and `-Ox` binaries under Unicorn. They enter
two human moves, check the deterministic computer replies, verify the board
state for both sides, and test Ctrl-C termination. The tests cover only the
explicitly reduced behavior described above.

## Input-checked variant: 292 bytes

- Source: `shogi_tiny_game_v5.asm`
- Format: DOS COM, 8086
- Assembler: NASM 3.01
- Size: **292 bytes** (normal and `-Ox`)
- CI evidence: [run 52041374858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041374858)

This version rejects an input whose source square is empty and re-prompts
without making a computer move. Its CI test attempts an empty-source move,
then two valid turns, and checks the expected two computer replies and final
board contents. This is a small input-sanity check, not full move validation.

## Previous measured versions

| Source | Size | Change |
|---|---:|---|
| `shogi_tiny_game.asm` | 299 B | First tested trusted-input interaction prototype |
| `shogi_tiny_game_v2.asm` | 295 B | Initialization falls through from entry |
| `shogi_tiny_game_v3.asm` | 293 B | Reuses registers and LEA for direction address calculation |
| `shogi_tiny_game_v4.asm` | **288 B** | File-row coordinates and compact occupancy test; smallest size |
| `shogi_tiny_game_v5.asm` | 292 B | Rejects empty source squares; stronger input sanity check |

v1 SHA-256: `514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31`  
v2 SHA-256: `29f577f1e8eaf15d0ea9278cbcbe82e4c7964b1e917daec97476c75c4beef07f`  
v3 SHA-256: `5adba2145fcdd55dde2d336fa2759daef8a40e06b57d815f6c42ca027e25d88f`

## Other component and prototype sizes

| Source | Size | Contract |
|---|---:|---|
| `shogi_movegen.asm` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| `shogi_ram_movegen.asm` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| `shogi_minimal_game.asm` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |

The verified human-playable standard-rule-oriented terminal baseline remains
the separate 4,816-byte freestanding Linux x86-64 executable described in
`programs/shogi/terminal/README.md`.
