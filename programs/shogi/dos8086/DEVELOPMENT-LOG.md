# DOS 8086 Shogi size experiments

## 2026-12-27 — 299-byte trusted-input interaction prototype

The DOS COM candidate `shogi_tiny_game.asm` assembled to **299 bytes** with
NASM 3.01 for 8086. SHA-256:

`514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31`

GitHub Actions [run 52039732595](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52039732595)
passed. The workflow assembled the binary, ran it under Unicorn, checked two
typed human moves, checked two computer replies, and inspected the resulting
internal board state. The test also exercises Ctrl-C termination.

### Size reductions

- Replaced decimal digit multiplication with 8086 `AAD` after parsing two
  ASCII digits.
- Reused the input buffer's CR/LF and static DOS string terminator for the
  computer's move output.
- Used a sign test to combine the empty-square and opponent-piece cases.
- Inlined the compact output routine.
- Reused the already-zeroed high byte of BX when clearing a source square.

### Exact behavior boundary

This is a reduced Shogi-like interaction experiment, not a standard-Shogi
engine. Human moves are trusted rather than validated. Captures disappear;
there are no promotion choices, drops, hands, sliding-piece range, king-safety
checks, checkmate, or repetition handling. The computer chooses the first
available one-step pseudo-legal destination. The result is therefore a
299-byte runnable artifact for this reduced contract, **not** a 299-byte
standard-Shogi game and not a Guinness record claim.

## 2026-12-27 — 295-byte fall-through initialization variant

Added `shogi_tiny_game_v2.asm`. The initialization code was moved directly
after the DOS COM entry point. Removing the separate `call init` and the
matching `ret` removes four bytes. The game loop and behavior remain
unchanged.

GitHub Actions [run 52040337880](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040337880)
passed for both the original and v2 candidate, including NASM `-Ox` builds.

| Candidate | NASM flags | Size | SHA-256 |
|---|---|---:|---|
| `shogi_tiny_game.asm` | `-f bin` | 299 B | `514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31` |
| `shogi_tiny_game.asm` | `-Ox -f bin` | 299 B | same |
| `shogi_tiny_game_v2.asm` | `-f bin` | **295 B** | `29f577f1e8eaf15d0ea9278cbcbe82e4c7964b1e917daec97476c75c4beef07f` |
| `shogi_tiny_game_v2.asm` | `-Ox -f bin` | **295 B** | same |

Both v2 binaries passed the same two-turn interaction and internal-board checks.
This is still the reduced-rule prototype described above; standard Shogi
remains far beyond this 295-byte implementation.


## 2026-12-27 — 293-byte LEA-based variant

Added `shogi_tiny_game_v3.asm` on top of the 295-byte fall-through
initialization version. The move generator now transfers the signed direction
offset into DI and calculates the candidate square with `lea bx,[bp+di]`.
This replaces the previous three-instruction address calculation and saves
two bytes.

GitHub Actions [run 52040681934](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040681934)
passed both the regular and `-Ox` builds and ran the exact binaries through
the two-turn interaction and internal-board tests.

| Candidate | NASM flags | Size | SHA-256 |
|---|---|---:|---|
| `shogi_tiny_game_v2.asm` | `-f bin` | 295 B | `29f577f1e8eaf15d0ea9278cbcbe82e4c7964b1e917daec97476c75c4beef07f` |
| `shogi_tiny_game_v2.asm` | `-Ox -f bin` | 295 B | same |
| `shogi_tiny_game_v3.asm` | `-f bin` | **293 B** | `5adba2145fcdd55dde2d336fa2759daef8a40e06b57d815f6c42ca027e25d88f` |
| `shogi_tiny_game_v3.asm` | `-Ox -f bin` | **293 B** | same |

The move output and internal board state matched the expected reduced-rule
test. This remains a deliberately reduced Shogi-like prototype, not a
standard-Shogi implementation. Its size is not evidence that the 300-byte
standard-Shogi target has been achieved.


## 2026-12-27 — 288-byte coordinate/occupancy variant

Added \`shogi_tiny_game_v4.asm\` from the 293-byte v3 candidate.

- Switched the text coordinate order to file-row so the parsed byte order
  matches the mailbox square calculation and output conversion.
- Removed the two \`xchg al,ah\` operations from coordinate parsing/formatting.
- Replaced the load/or/conditional-sign move-target test with a direct
  high-bit test.
- Kept the same two-turn input/reply/internal-board verification contract.

GitHub Actions [run 52041176135](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041176135)
passed both regular and NASM \`-Ox\` builds and tests.

| Candidate | NASM flags | Size | SHA-256 |
|---|---|---:|---|
| \`shogi_tiny_game_v3.asm\` | \`-f bin\` | 293 B | \`5adba2145fcdd55dde2d336fa2759daef8a40e06b57d815f6c42ca027e25d88f\` |
| \`shogi_tiny_game_v4.asm\` | \`-f bin\` | **288 B** | \`5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73\` |
| \`shogi_tiny_game_v4.asm\` | \`-Ox -f bin\` | **288 B** | same |

This is a 5-byte reduction over v3 and 12 bytes below the 300-byte threshold.
The behavior limitations remain unchanged: it is a trusted-input, one-step,
reduced-rule Shogi-like experiment, not a standard-Shogi game. The standard
300-byte objective remains unachieved.


## 2026-12-27 — 292-byte empty-source rejection variant

Added \`shogi_tiny_game_v5.asm\` on top of v4. The shared move-application
routine now checks that the source square contains a piece and reports failure
through carry. The human input loop re-prompts on that failure, so an empty
source square does not trigger a computer response or alter the position.

GitHub Actions [run 52041374858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041374858)
passed both NASM regular and \`-Ox\` builds and both emulator tests.

- v5 size: **292 bytes** in both builds.
- The test first attempts an empty source square, then performs two normal
  human turns and checks the two expected computer replies and board state.
- This is only empty-source rejection. It does not validate piece ownership,
  movement geometry, friendly-occupied destinations, check, promotion, drops,
  or other standard Shogi rules.

The 288-byte v4 remains the smallest measured prototype. The v5 is a
slightly larger input-sanity variant; neither is standard Shogi.
