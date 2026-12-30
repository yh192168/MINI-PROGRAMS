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

Added `shogi_tiny_game_v4.asm` from the 293-byte v3 candidate.

- Switched the text coordinate order to file-row so the parsed byte order
  matches the mailbox square calculation and output conversion.
- Removed the two `xchg al,ah` operations from coordinate parsing/formatting.
- Replaced the load/or/conditional-sign move-target test with a direct
  high-bit test.
- Kept the same two-turn input/reply/internal-board verification contract.

GitHub Actions [run 52041176135](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041176135)
passed both regular and NASM `-Ox` builds and tests.

| Candidate | NASM flags | Size | SHA-256 |
|---|---|---:|---|
| `shogi_tiny_game_v3.asm` | `-f bin` | 293 B | `5adba2145fcdd55dde2d336fa2759daef8a40e06b57d815f6c42ca027e25d88f` |
| `shogi_tiny_game_v4.asm` | `-f bin` | **288 B** | `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73` |
| `shogi_tiny_game_v4.asm` | `-Ox -f bin` | **288 B** | same |

This is a 5-byte reduction over v3 and 12 bytes below the 300-byte threshold.
The behavior limitations remain unchanged: it is a trusted-input, one-step,
reduced-rule Shogi-like experiment, not a standard-Shogi game. The standard
300-byte objective remains unachieved.


## 2026-12-27 — 292-byte empty-source rejection variant

Added `shogi_tiny_game_v5.asm` on top of v4. The shared move-application
routine now checks that the source square contains a piece and reports failure
through carry. The human input loop re-prompts on that failure, so an empty
source square does not trigger a computer response or alter the position.

GitHub Actions [run 52041374858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041374858)
passed both NASM regular and `-Ox` builds and both emulator tests.

- v5 size: **292 bytes** in both builds.
- The test first attempts an empty source square, then performs two normal
  human turns and checks the two expected computer replies and board state.
- This is only empty-source rejection. It does not validate piece ownership,
  movement geometry, friendly-occupied destinations, check, promotion, drops,
  or other standard Shogi rules.

The 288-byte v4 remains the smallest measured prototype. The v5 is a
slightly larger input-sanity variant; neither is standard Shogi.


## 2026-12-27 — v7 to v13 size and input-check matrix

GitHub Actions [run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001)
assembled every DOS candidate with NASM 3.01, compared ordinary and `-Ox`
builds, ran the independent move-generator tests, then ran each interaction
candidate under Unicorn. All assembly, size assertions, interaction tests and
artifact uploads passed. Every ordinary/`-Ox` pair had the same size and
SHA-256.

### Size measurements

| Source | Size | SHA-256 | Result |
|---|---:|---|---|
| `shogi_tiny_game_v4.asm` | 288 B | `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73` | Smallest candidate |
| `shogi_tiny_game_v5.asm` | 292 B | `7a747add61e84205cf3ae56ebacc957260ee739f2d49e386b351187602955bff` | Empty-source rejection |
| `shogi_tiny_game_v6.asm` | 292 B | `3442f4e13998fcbf77bf4e42ea9fa01f42ccc0d0fff69178f75332e783e78a49` | Register reuse; same size |
| `shogi_tiny_game_v7.asm` | 292 B | `caa1604ef865b1a9a5e9feff962b43a06f2fd47b3981f8911591ad1c194d7a2c` | Direct-memory scan; same size |
| `shogi_tiny_game_v8.asm` | **289 B** | `618dea5239cdc89bbead4641e5838cf6b0e312ba0d00bdd97bde4b82afe94605` | Compact AAD parser; rejects empty sources |
| `shogi_tiny_game_v9.asm` | 303 B | `025b2de6a589b8e43256c2d2b30b73e36b224698fd4f7da18b7ac1f678a38515` | Also rejects friendly-occupied destinations |
| `shogi_tiny_game_v10.asm` | 300 B | `1a166bbaddafed0b8959ed824cbd8595a6d4d02d81bd425125351de6cbf3acc9` | Rejects human attempts to move opponent-side pieces |
| `shogi_tiny_game_v11.asm` | **299 B** | `885e15f1d7fac523325f4731fd1da91a78903257a5eb8fceb3238be0bb53224d` | Same checks as v10, one byte smaller |
| `shogi_tiny_game_v12.asm` | 314 B | `e7183820efeb514a6c3b4ce66c4a55472742d15cdda02c0c460618d85bf5bfc8` | Combines empty-source, side and friendly-destination checks |
| `shogi_tiny_game_v13.asm` | 307 B | `8d56b571cdc086fbee1039faf25dd413d8044e9e0df4a69b983d3de260d1e28a` | Same combined checks, AH-based colour/source handling |

### Implementation details

- v7 replaced the source-square `mov si,bp; lodsb` sequence with a direct
  `mov al,[bp]`. The test suite passed, but the image remained 292 bytes.
- v8 changed the coordinate parser to use `aad` directly on ASCII digits and
  adjust the resulting byte with a constant. It saved three bytes versus v7
  while retaining the empty-source check.
- v9 checks the destination side before applying a move. A same-side occupied
  destination is rejected; an empty square or an opposing piece is allowed.
  The added check costs 14 bytes relative to v8, bringing it to 303 bytes.
- v10 adds a human-source ownership check while keeping empty-source
  rejection. Its DI mode distinguishes human and computer calls. Its
  regression test tries to move an opponent-side piece that the computer's
  first two replies do not touch, then checks that the piece remains.
- v11 changes that mode marker to AH and reduces v10 by one byte. It has the
  same tested behavior and is the smallest verified candidate with both
  empty-source and human-side ownership rejection.
- v12 combines v9's friendly-destination rejection with v10's source-side
  check. It measures 314 bytes.
- v13 keeps the same three input checks but moves the side marker into AH and
  reuses AH to retain the source piece while testing the destination. It
  reduces v12 by seven bytes to 307.

### Test scope and boundary

The v7/v8 tests reject an empty source and check two valid turns. The v9 test
rejects an empty source and a friendly-occupied destination. The v10/v11 tests
reject an empty source and a human attempt to move an opponent-side piece.
The v12/v13 tests exercise all three cases (opponent-side source, friendly
destination, and empty source) before checking two ordinary human turns, two
computer replies, and the final internal board.

These checks are **not full legal-move validation**. Human piece movement
geometry remains trusted; sliding ranges, promotion, drops/hands, nifu,
dead-rank restrictions, king safety, checkmate, uchifuzume and repetition
remain absent. The 288-byte minimum is still the smallest measured artifact;
v8 is the smallest with empty-source rejection; v11 is the smallest with both
empty-source and opponent-side-source rejection. v13 has the broadest of
these small input checks but remains 7 bytes over the 300-byte target and is
not standard Shogi.


## 2026-12-27 — Return to the 100-byte component target

The active objective has been changed back to **100 bytes**. To make that target measurable without hiding the size of a full game, the new experiment is explicitly a caller-board move-selector component, not a human-playable Shogi program.

### First compact selector attempt

- Source: `programs/shogi/dos8086/shogi_first_move_100.asm`
- Build: `nasm -f bin programs/shogi/dos8086/shogi_first_move_100.asm -o build/shogi-first-move-100.com`
- Assembler: NASM 3.01
- Measured size: **95 bytes** (ordinary and `-Ox` output are identical).
- SHA-256 from CI run 52046826101: `8966f563c9ae7fb962378cbf38cdd5754677d4292e050af5787046087b791234`
- Behavior contract: caller-provided 10×13 mailbox, Black side only, one-step movement vectors for unpromoted pieces, one candidate returned in AX. No initialization, text input/output, sliding rays, promotion, drops or king safety.

The 95-byte image assembled, but it is **not accepted**. An independent deterministic-random test found a returned move `(27,47)` that was absent from the reference pseudo-legal move set. That failure means a sub-100-byte image alone is insufficient. A leading mailbox guard was added and the candidate fell from 96 to 95 bytes, but the same random-board mismatch remained. A temporary instruction trace was then added to record BP/BX/SI/AX/CX and the source/destination bytes around the failing square.

One diagnostic run initially stopped because the Unicorn code-hook callback had the wrong Python argument count; the hook signature was corrected. That was a test-harness defect, not evidence about the machine-code candidate. The next run is intended to expose the register trace. It is pending/queued as of this log entry.

### Register-return optimization candidate

A second file, `shogi_first_move_90.asm`, removes the packed AX return sequence. On success it returns the source address in BP, target address in BX and CF=0; if no move exists it returns CF=1. This is an API-level optimization and currently remains **unverified** until its normal and `-Ox` builds pass the same independent 70-case oracle suite.

### Boundary of the 100-byte claim

The component depends on the caller to create and populate the mailbox and to interpret the return ABI. It is not a standalone executable game and must not be described as one. The 288-byte DOS COM interaction prototype and the 4,816-byte Linux terminal game remain separately measured artifacts with different behavior contracts. The new 100-byte target and these playable profiles are not interchangeable.


## 2026-12-27 — Reduced-rule interaction candidate v3: 475 bytes (verified)

This experiment targets the existing 486-byte reduced-rule DOS COM interaction prototype. It does not claim standard Shogi; its rule omissions are listed below.

- Baseline: `shogi_minimal_game.asm`, 486 B.
- v2 removes the materialized pseudo-legal move list and checks/returns candidates in one pass. It assembles to 488 B in both NASM default and `-Ox), and the existing interaction test passes. It is **not selected** because it is 2 B larger than the baseline.
- v3 retains the single-pass candidate check and shortens coordinate conversion using 8086 `AAD`/`AAM` instructions. `LODSW` advances the input pointer over the two coordinate characters, so the old extra `ADD SI,2` is removed.
- v3 release: **475 B** in both NASM default and `-Ox), a reduction of 11 B (2.26%) from the 486 B baseline.
- v3 SHA-256: `4b5b11bd6c8c3ec99f267d5a68b830cf59ec4199c683cbac378057d01f3a4109`.
- Both v3 images passed the same Unicorn DOS interaction test as the baseline in GitHub Actions [run 52087230959](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52087230959), job 161057397918. That workflow later stopped at the separate display candidate's test harness; the v3 test steps themselves completed successfully.

### Contract and limitations

v3 accepts four-character USI-style source/destination coordinates and returns a deterministic first pseudo-legal CPU reply. It implements piece movement vectors and sliding rays, but captured pieces are discarded rather than added to hands. It has no promotion, drops, nifu, dead-rank restrictions, king-safety/check evasion, pawn-drop mate, checkmate adjudication, or repetition. The compact executable also does not print the board. It is a reduced-rule interaction prototype, not a complete standard-Shogi game.

A separate 583-byte display variant was assembled and verified in the follow-up [CI run 52087554978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52087554978), job 161058466719. The test checks the initial ASCII 9×9 board, rank/file labels, piece-side case, board redraw after two legal human moves and CPU replies, and successful exit. The first display test attempt found a test-harness bug: the register constants for `INT 29h` were imported inside the later `INT 21h` branch, making them local variables before assignment. The constants were moved to module scope, and the complete DOS COM probe workflow then passed. The 583-byte file remains a reduced-rule Shogi-like game, not standard Shogi.


## 2026-12-27 — Reduced-rule COM v4–v6 and self-extractor measurement

### Direct 8086 size reductions

- v4 combines the source and destination comparison into one 16-bit compare. The move generator already forms the candidate as `AX = source | (destination << 8)`, and the two human input bytes are adjacent at `src`. Therefore `cmp ax,[src]` replaces separate low-byte and high-byte comparisons.
- v4 measures **469 B**, down from v3's 475 B. NASM default and `-Ox` are byte-identical. SHA-256: `07c0940837b773454b7e7aa1462faf82fd0a8dec1e886cd13115e3516b1ea366`.
- v5 stores the CPU's packed move in one word with `mov [src],ax` instead of two byte writes. It measures **465 B**, 4 B less than v4. SHA-256: `87e017907e803bc6e17ef5b2c82a05440886a135ba1101c627ba6755507d3892`.
- v6 removes the 7-byte output buffer and changes move output to direct DOS character writes with `INT 29h`. This avoids formatting the entire move in RAM and then issuing DOS string output; it measures **458 B**, 7 B less than v5. SHA-256: `bc7e5fed9226ba792f6f551012603026412aa2c75d5fddaf360b82b141ceb970`.
- For each v4, v5 and v6 build, both normal NASM 3.01 and `-Ox` variants are the same size and pass the same Unicorn interaction test. v6 passed in [CI run 52091598454](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52091598454), job 161071471423.

### Self-extracting / self-decompressing experiment

The request to test a self-extracting executable was evaluated against v6, counting the loader, compressed stream, and dictionary in the final COM image.

- Payload: v6 reassembled with `ORG 0x2000` so its absolute data references remain correct after it is expanded to offset 2000h in the COM program's segment.
- Compressor: a deterministic one-level byte-pair encoder reserves six unused byte values as dictionary tokens. It replaces repeated two-byte sequences with one-byte tokens and appends a one-byte end marker.
- Compressed stream: **425 B**.
- Dictionary: **12 B** (six first-byte entries followed by six second-byte entries).
- 8086 loader plus decompressor and transfer: **47 B**.
- Total self-extracting COM: **484 B**, SHA-256 `6d1dafc62d8cfb6adf36dfbc434c39442fea1dadbd653d185d5b8b084b2cc4b7`.
- The 484-byte package is **26 B (5.68%) larger** than the 458-byte direct executable. The pair substitutions save 21 B after the dictionary is counted, but the 47-byte loader costs more than that saving. Therefore this self-extracting image is retained as a measured experiment, **not selected as the size winner**.
- The first loader test exposed a direction-flag issue: the COM test starts with DF set, while the decompressor uses `LODSB` and `STOSB`. Adding `CLD` before expansion fixed it. The CI test now verifies the expanded 458-byte payload byte-for-byte before the normal interaction test runs.
- Both the exact-payload reconstruction test and the normal game interaction test pass in [CI run 52091598454](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52091598454).

The smallest accepted standalone candidate in this reduced-rule interaction series is therefore v6 at **458 bytes**, not the 484-byte self-extractor. Neither version implements full standard Shogi rules; captured pieces are discarded, with no promotion, hands/drops, nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication, or repetition.


## 2026-12-27 — DOS COM reduced-rule candidate v13–v22: 406 bytes

All sizes below are complete flat DOS COM images built with NASM 3.01 for 8086. The exact default and `-Ox` outputs are byte-identical for every listed candidate; every candidate passed the DOS Unicorn interaction suite. The final run is [CI 52094921752](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52094921752), job 161082178831.

| Candidate | Bytes | Delta | Main change |
|---|---:|---:|---|
| v13 | 439 | — | 8-bit mailbox stepping; explicit mailbox-boundary test |
| v14 | 436 | −3 | `XCHG AL,[board+BX]` reads and clears the source square together |
| v15 | 435 | −1 | Stores adjacent input coordinates with `STOSB` |
| v16 | 429 | −6 | Moves both output characters into the shared coordinate formatter |
| v17 | 429 | 0 | Uses a byte row counter; the narrower counter load saves the same byte that the byte-sized DEC costs back |
| v18 | 425 | −4 | Folds the coordinate base offset into the AAD/AAM arithmetic |
| v19 | 415 | −10 | Replaces the long prompt string and DOS string call with a one-character `>` prompt via `INT 29h` |
| v20 | 411 | −4 | Sets `BH=10h` once and accesses mailbox cells through `[BX]`, avoiding repeated `board+` displacements |
| v21 | 411 | 0 | Replaces `LEA SI,[BX+SI]` with `ADD SI,BX`; encoded length is equal, so rejected as a size improvement |
| v22 | **406** | **−5** | Uses `DI` as the CPU-move mode flag instead of testing the memory sentinel `src=FFh` |

### Why v18 saves four bytes

The mailbox index for a coordinate is `20 + 10*(rank-'a') + ('9'-file)`. By subtracting `'_' = 'a'-2` from the rank character, `AAD` directly creates the final mailbox index and the separate `ADD AL,20` disappears. In the reverse conversion, `AAM` on the full mailbox index yields a rank quotient two too large; adding `'_' ` to that quotient produces the rank character directly, eliminating the prior `SUB AL,20` and replacing the later rank-base addition with one adjusted constant. The 8086 byte-level tests include both edge files and a king move, in addition to the two-move interaction and illegal-move rejection cases.

### Why v20 saves four bytes

The mailbox starts at offset 1000h. Setting `BH=10h` and loading the square offset into `BL` makes `BX` the exact DS offset of a mailbox cell. Therefore `XCHG AL,[BX]` and `MOV [BX],AL` replace the longer `[board+BX]` forms at both source and destination. This is valid for the documented DOS COM memory layout, where DS addresses the COM segment and the mailbox remains at 1000h.

### Why v22 saves five bytes

The move generator does not otherwise use `DI`. It is set to zero before human-move validation and incremented to one before CPU move selection. The candidate test uses `TEST DI,DI / JNZ` instead of comparing the absolute `src` byte with FFh. This removes the stored sentinel write and shortens the candidate check. The human-side exact source/destination comparison remains in place.

v22 SHA-256: `51a05d303106326cd8cbb58db00692d8351ae7973b8f7964a8469567e175e43e`.

### Current measured minimum and scope

The smallest accepted DOS COM interaction candidate in this series is v22 at **406 bytes**. This is 33 bytes below v13 (439 B), 52 bytes below v6 (458 B), and 80 bytes below the earlier 486-byte movement-geometry baseline. It is a reduced-rule Shogi-like game, **not standard Shogi**: captured pieces are discarded instead of entering hands; promotion, drops, nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition are not implemented. The more complete standard-rule-oriented terminal profile remains the separate 4,144-byte Linux x86-64 executable.


## 2026-12-27 — DOS COM v40–v42: 344 bytes

The v40–v42 candidates were assembled with NASM 3.01 for 8086 and tested in the DOS interaction harness. Both default and `-Ox` output were measured. Results are from [CI run 52102745371](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52102745371).

| Candidate | Bytes | Delta | Change |
|---|---:|---:|---|
| v40 | 350 | — | Loads the direction-table base directly into SI, removing the AX/SI exchange |
| v41 | 345 | −5 | Reuses the generator's BP/BX source/destination pointers during board update; removes coordinate-to-address recomputation |
| v42 | **344** | **−1** | Skips preserving the human move coordinates in DX, because only the CPU reply is printed |

For v41 and v42, the move generator returns with BP pointing to the source square and BX pointing to the destination square. Applying the move with `XCHG AL,[BP]` followed by `MOV [BX],AL` reuses those already-computed addresses. This is a real reduction in the assembled binary, not a source-line-count estimate.

v42 SHA-256: `e0df06f9081a39d89ce04cb44aa0321eaac46daaab8890c6de4feafe1907efe3`.

The accepted 344-byte profile remains a reduced-rule interaction prototype, not standard Shogi. Captured pieces are discarded; promotion, hands/drops, nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition are not implemented. The v43 coordinate-parser experiment is being measured separately and is not included in this accepted result until its CI interaction tests complete.


## 2026-12-28 — v43 coordinate-parser experiment rejected

The v43 experiment replaced the two-instruction file-coordinate conversion
`sub al,'9' / neg al` with `sub al,'0' / dec al`, expecting a shorter
equivalent mapping. The assumption was incorrect: the original mapping is
`'9' - input`, while the replacement computes `input - '0' - 1`. It reverses
the coordinate direction and therefore changes the selected mailbox column.

GitHub Actions [run 52251360846](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52251360846)
assembled the candidates but failed the independent interaction test:
the two human pawn moves were not applied to the expected source squares.
The candidate is rejected and must not be treated as a valid size improvement.
The v42 image remains the accepted minimum at **344 bytes**. This is a useful
regression result: byte count alone is not sufficient; coordinate semantics
must remain identical.


## 2026-12-28 — v44 rejected; v45 reduces the DOS COM image to 340 bytes

### v44: paired-word initialization rejected

The first attempt changed the top back-rank setup from a byte loop to four
word operations plus a final byte. It looked attractive when counting executed
iterations, but executable size counts the loop body only once. NASM 3.01
measured **349 B** for both default and `-Ox`, 5 B larger than v42. SHA-256:
`9d992c45114410553bf244b27955b9510e5516491574bd01a1115162c511edcf`.
The candidate was rejected; it was not promoted into the passing test matrix.

### v45: mirrored file indexing

The mailbox columns were reflected horizontally. The legal-move vectors are
left/right symmetric, so the direction table did not need to change. The
initial rook and bishop placements were swapped on both sides to preserve the
standard USI coordinates and starting position.

This changed the coordinate transforms:

- Input file: `9 - file` (subtract then negate) became `file - 1` (one
  subtraction), saving 2 bytes in `parse_square`.
- Output file: `NOT remainder; ADD ':'` became `ADD '1'`, saving 2 bytes
  in `format_square`.
- The mirrored file mapping retains the same USI-facing notation; only the
  internal mailbox column numbering changes.

NASM 3.01 measured **340 B** for both the default build and `-Ox`, a 4-byte
reduction from v42's 344 B. Both outputs are byte-identical.

- v45 SHA-256:
  `2951411f4a5632d1b5a4cb1f7fd44533df30342f10ac11cef1e3e74cc5af7307`
- v42 default and `-Ox`: 344 B, SHA-256
  `e0df06f9081a39d89ce04cb44aa0321eaac46daaab8890c6de4feafe1907efe3`.
- v42 optimizer matrix: `-O0` 345 B, `-O1` 390 B, `-O2` 344 B,
  `-Ox` 344 B. Each variant passed the existing interaction tests.
- GitHub Actions [run 52254394284](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52254394284)
  passed the DOS 8086 assembly, size checks, and all interaction tests.

The v45 test additionally checks the mirrored rook/bishop starting squares
and opens the bishop diagonal with `7g7f` before testing `8h7g`. The 340-byte
candidate still remains a reduced-rule prototype, not standard Shogi. Captured
pieces are discarded; promotion, hands/drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition remain unimplemented.


## 2026-12-28 — v46 reaches 336 bytes; v47 size-only experiment rejected

### v46: combine both coordinate bytes in one word operation

Starting from the 340-byte mirrored-file v45, v46 uses 16-bit immediate arithmetic
to adjust both characters loaded by `LODSW`:

- Input: `SUB AX,0x5F31` replaces separate 8-bit subtraction instructions.
- Output: `ADD AX,0x5F31` replaces separate additions to AL and AH.

The ordinary NASM 3.01 build and `-Ox` both measure **336 B**, 4 bytes below v45
and 8 bytes below v42. The two images are byte-identical.

- v46 SHA-256: `967579b796b0c072517abbd0a06bdb48a3bb3ceeff26ae1440582b2453922086`.
- v45 comparison: 340 B, SHA-256
  `2951411f4a5632d1b5a4cb1f7fd44533df30342f10ac11cef1e3e74cc5af7307`.
- v42 optimizer matrix: `-O0` 345 B; `-O1` 390 B; `-O2` and `-Ox` 344 B.
- GitHub Actions [run 52255035673](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52255035673)
  passed the full DOS assembly and interaction matrix, including mirrored
  rook/bishop placement, bishop diagonal movement, invalid coordinate input,
  edge-file moves, and king movement.

### v47: 335-byte CPU-candidate comparison experiment rejected

v47 removed the CPU-side branch that bypasses the human-input move comparison,
and instead attempted to use an untouched mailbox sentinel as the comparison
key. It assembled to **335 B** in both default and `-Ox` modes, but the CPU
then produced no reply. The human-input and CPU-selection paths require
different candidate acceptance behavior; the sentinel does not replace that
conditional path.

GitHub Actions [run 52255408621](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52255408621)
failed the independent interaction test because the expected two CPU replies
were absent. v47 is retained as a rejected experiment and removed from the
active CI matrix. The accepted minimum remains **336 B, v46**.


## 2026-12-28 — v48 reduces the verified Shogi COM image to 332 bytes

v48 merges the two back-rank initialization passes. The prior implementation
read the common nine-byte `back` table once to write the upper side after
OR-ing each piece with `0xC0`, then reset SI and copied the same table to the
lower side. v48 instead copies the lower-side byte with `STOSB`, ORs the
same value with `0xC0`, and writes the upper-side byte through `[BX]` in
the same loop.

This shares the common source traversal and removes four bytes from the
complete executable. It does not change the move engine or coordinate
mapping.

- v48 size: **332 B** in both NASM 3.01 default and `-Ox` builds.
- v48 SHA-256:
  `35867b952b592093f33ccb6db8a93c66e086652d85a13aa29ccbecb6d1024485`.
- v46 comparison: 336 B, SHA-256
  `967579b796b0c072517abbd0a06bdb48a3bb3ceeff26ae1440582b2453922086`.
- GitHub Actions [run 52256556805](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52256556805)
  passed assembly, size assertions, default/`-Ox` interaction tests, and
  the extended mirrored-file test suite.

v48 is the current accepted minimum for this reduced-rule DOS interaction
profile. It remains **not standard Shogi**: captured pieces are discarded;
promotion, hands/drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-28 — v49: 331 bytes; v50: 325 bytes

### v49: combine both pawn ranks in one pass

v49 replaces the separate top-side and bottom-side pawn-row fills with one
loop. It keeps the lower-side pawn byte in AL and the upper-side pawn byte in
AH, writes the lower row with `STOSB`, and copies AH to the upper row through
`[BX]`. The ordinary and `-Ox` binaries both measure **331 B** and are
byte-identical.

- v49 SHA-256:
  `1f3881b69e674a9f80f05838f203b2a22d047bd7151613bbe40517153a3f8ad4`.
- GitHub Actions [run 52257129606](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52257129606)
  passed both v49 interaction tests.

### v50: use DI's post-STOSB position for the opposite row

v50 removes the independent BX pointers from both paired-row initialization
loops. `STOSB` automatically advances DI, so after writing a lower-side byte,
the upper-side location is reached with a fixed negative displacement:

- Back rank: `MOV [DI-81],AL` writes the upper-side back-rank byte.
- Pawn rank: `MOV [DI-41],AH` writes the upper-side pawn byte.

This removes the two BX initializations and the repeated BX increments, saving
6 B versus v49. The negative displacements are signed 8-bit offsets and remain
valid in the strict 8086 instruction set.

- v50 size: **325 B** in both NASM 3.01 default and `-Ox`.
- v50 SHA-256:
  `0c7f67a3b165447db7d9b03c9bad1dcca784732a1e3d37de0eb1c5b233c75ce4`.
- v49 comparison: 331 B, SHA-256
  `1f3881b69e674a9f80f05838f203b2a22d047bd7151613bbe40517153a3f8ad4`.
- GitHub Actions [run 52257518527](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52257518527)
  passed assembly, size measurements, and the default/`-Ox` interaction
  tests for v48, v49, and v50.

v50 is the current accepted minimum for this reduced-rule DOS interaction
profile. It remains **not standard Shogi**: captured pieces are discarded;
promotion, hands/drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-28 — v51 rejected; v52 verifies a 324-byte interaction image

### v51: size assertion corrected; candidate rejected

v51 replaced the exact buffered-input comparison `cmp ax,0x7101` with a
first-character comparison `cmp ah,'q'`. The ordinary NASM 3.01 build and
`-Ox` both remained **325 B**, so the candidate did not improve on v50.
The change also broadened the quit condition to any input beginning with
`q`; it is not behavior-equivalent to the one-character quit command.

- v51 size: **325 B** in both builds.
- v51 SHA-256: `e694f729934321869995c98e7f2902776fcdf1956df975e40fffeac90b4b91fc`.
- The CI assertion now records this as a rejected size-only experiment rather
  than incorrectly requiring a result below 325 B.

### v52: inline short helpers

v52 tests removing the call/return overhead for the coordinate parser and the
board-update helper. Their short instruction bodies are inlined at the two
call sites each. The coordinate conversion remains the same 16-bit
`SUB AX,0x5F31` plus `AAD` mapping; move generation and the exact quit test
are otherwise retained.

The lookup table must keep its leading zero byte: `generate` initializes
`SI` to `directions-1`, then adds the encoded piece-kind offset. Removing
that byte changes the table base and makes the ray loop read invalid board
addresses. The final v52 source preserves the sentinel, and the emulator
checks that all mailbox accesses remain inside the allocated 130-byte board.

The old generic reduced-game test assumed a different mailbox coordinate
indexing scheme. A new dedicated compact-game test derives the mailbox
indices directly from the parser (`7g` = 86, `7f` = 76, `2g` = 81,
`2f` = 71), then verifies the board updates and interaction paths.

- v52 size: **324 B** in NASM 3.01 default and `-Ox`.
- Both executable images are byte-identical.
- v52 SHA-256: `8ca9a1553d94ce197750d33c9af972bd711db9bdfa2e28e412dcef60347c331b`.
- v50 comparison: 325 B; SHA-256
  `0c7f67a3b165447db7d9b03c9bad1dcca784732a1e3d37de0eb1c5b233c75ce4`.
- GitHub Actions [run 52284274643](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52284274643)
  passed assembly, exact size assertions, byte comparison, and the dedicated
  emulator interaction matrix for v50, v52, and v52-`-Ox`.

v52 is the current accepted minimum for this reduced-rule DOS interaction
profile. It is **not standard Shogi**: captures are discarded rather than
added to hands; promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition
are absent.


## 2026-12-28 — v53: 323 bytes; v54: 319 bytes

### v53: eliminate the redundant CLC

The success label of the move generator has two predecessors. The computer
path branches after `TEST DH,DH`, which guarantees CF=0. The human path
branches on equality after `CMP AX,[DI-2]`, which also guarantees CF=0.
Neither `POP CX` nor `RET` modifies flags. Therefore the `CLC` immediately
before the return was redundant and could be removed without changing the
carry-flag result observed by the caller.

- v53 size: **323 B**, both NASM 3.01 default and `-Ox`.
- SHA-256: `4b84c89799457263b5a396f85ae8d9391ce52b660ba9cf31457cea48ede30f84`.
- The two assembled files are byte-identical.
- CI [run 52285424723](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52285424723)
  passed the emulator interaction tests for v53.

### v54: inline the one-use output routine

The `print_move` routine had exactly one caller. Its implementation was
copied into that call site, and the now-unused routine and return were
removed. The two calls to `format_square` remain, since that formatter is
used once for each coordinate. The size saving is therefore the exact
3-byte near `CALL` plus 1-byte `RET`: four bytes, from 323 B to 319 B.

- v54 size: **319 B**, both NASM 3.01 default and `-Ox`.
- SHA-256: `e96f848373bf7d29ce54ecc33add2919b7cb6d02741f3f59c23f4283424e25c9`.
- The two assembled files are byte-identical.
- CI [run 52285424723](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52285424723)
  passed tests for standard input handling, two human pawn moves, two CPU
  replies, invalid pawn movement, quit handling, edge-file moves, and mailbox
  bounds for v50/v52/v53/v54.

v54 saves six bytes over the prior v50 candidate and five over v52. It remains
a reduced-rule pseudo-legal movement game rather than standard Shogi:
capture-to-hand, promotion, drops, nifu, dead-rank rules, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-28 — v55/v56: 317 B / 316 B

The v55 candidate replaces the two calls to `format_square` with one
two-iteration output loop. It swaps DL and DH between iterations so the same
conversion and output sequence prints the source and destination coordinates.
The measured result is 317 bytes, two bytes smaller than v54's 319 bytes.

v56 then changes `mov cx,2` to `mov cl,2`, saving one more byte. This relies
on a control-flow/register invariant, not a guess: the successful return path
in `generate` restores the scan counter saved by `push cx`. That counter
was initialized as 130 decimal (0x0082), so CH is zero. The caller can safely
replace only CL with 2, resulting in CX=2 for the LOOP instruction. The
interaction test exercises both coordinate outputs and CPU replies.

- v55: **317 B**, SHA-256
  `09861bab666f2e6c2974e5118a65b243be9d0f07b803af79f46c95116a20798b`.
- v56: **316 B**, SHA-256
  `6ffe2413e6d8c575af86cad0491384640e3c659860800141e583f285d2b471ad`.
- NASM 3.01 default and `-Ox` outputs are byte-identical for both.
- CI [run 52286066705](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52286066705)
  passed the compact interaction test for v55 and v56, both optimized and
  unoptimized.



## 2026-12-28 — v57: register exchange experiment rejected (316 B)

v57 replaces the two-byte `MOV AL,DL` at the start of the coordinate
printing loop with `XCHG AL,DL`, based on the observation that the old AL
value is dead and the first coordinate is in DL. The register dataflow is
valid: the exchange moves the coordinate into AL, and the later DL/DH swap
still supplies the second coordinate. However, on the 8086 both
`MOV r8,r8` and `XCHG r8,r8` encode in two bytes. NASM 3.01 therefore emits
316 B, exactly the same as v56, in both default and `-Ox` modes.

- v57 size: **316 B** in both modes; no reduction.
- SHA-256: `f2a915ab8e4f0d7703378e2ece57811f25c5ab0c165a2907e4c4afb976edfb0b`.
- CI [run 52297291873](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52297291873)
  assembled v57 and confirmed identical default/optimized output, but the
  initial strict “less than 316 B” size assertion failed as expected. The
  experiment is retained as a measured no-gain candidate, not a new minimum.

The accepted reduced-rule interaction minimum remains v56 at **316 B**.


## 2026-12-28 — v58: return through the DOS COM startup stack (315 bytes)

v58 replaces the two-byte `INT 20h` at the program's quit label with the
one-byte near `RET`. This is valid for a DOS `.COM` program because DOS
places a zero word on the initial stack for termination, while the PSP begins
with the `INT 20h` instruction at offset 0000h. With CS still equal to the
PSP segment, `RET` pops the startup zero word into IP and execution continues
at PSP:0000, which invokes DOS termination. This saves exactly one byte.

The stack is balanced at both paths to `.quit`: the user quit command is
handled at the top-level input loop, and a failed computer move returns from
`generate` after its per-piece `PUSH CX` has been paired with
`POP CX`. The ordinary subroutine `CALL generate` has also returned before
the quit branch is taken. The replacement therefore consumes the DOS-provided
termination word rather than an internal return address.

The emulator setup was corrected to model this COM startup contract. It now
writes the zero termination word at the initial SP (FFFEh in the 64-KiB test
layout) and retains `CD 20` at PSP:0000. The tests continue to start with DF
set, so the existing `CLD` remains necessary for the string operations.

- v58 size: **315 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `92f6982bdfbe93ae2911105abc6d13860871953e85acb1b98da90f9d8c9434e4`.
- GitHub Actions [run 52303935248](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52303935248)
  passed the exact size assertions and the compact interaction suite for both
  binaries, including two human moves, CPU replies, invalid move rejection,
  quit handling, board-edge moves, and mailbox bounds.

v58 is the current measured minimum for this reduced-rule DOS interaction
profile. It remains **not standard Shogi**: captured pieces are discarded
rather than added to hands; promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition are not implemented.


## 2026-12-28 — v59: stop a sliding ray with its loop counter (311 bytes)

When the generator encountered an enemy piece on a sliding ray, the v58
implementation cleared DL, then tested DL and branched to the next direction
before continuing the ray. v59 instead sets the active ray count CL to one
when the square contains an enemy piece. The common `ADD BL,DL / LOOP .ray`
then decrements that count to zero and falls through to the next direction.
The ray therefore ends immediately after considering the first occupied
square, without a separate DL test and conditional branch.

This removes four bytes:
- replace `XOR DL,DL` (2 B) with `MOV CL,1` (2 B);
- remove `TEST DL,DL` (2 B) and `JZ .next_direction` (2 B).

The change relies on the invariant that CH remains zero during a ray scan.
The outer scan counter is initialized to 130 (0x0082) and saved before the
direction loop; the ray setup changes only CL. Thus `LOOP` observes the
intended 1- or 9-step count. A targeted emulator test injects a board fixture
with a rook, an enemy blocker, and another enemy piece beyond it. It verifies
that the farther piece cannot be captured through the blocker. A second
fixture verifies that the same rook can capture the enemy when the
intermediate square is empty. Both cases also check mailbox sentinels.

- v59 size: **311 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `6c445d6a7dce772308e9b47099dab7b8eb1a2647995ce05c12de4befda2237db`.
- GitHub Actions [run 52305739229](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52305739229)
  passed the exact-size checks, compact interaction suite, and targeted
  capture-ray tests for both binaries.

v59 is the current measured minimum for this reduced-rule DOS interaction
profile. It remains **not standard Shogi**: captured pieces are discarded
rather than added to hands; promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition are not implemented.


## 2026-12-28 — v60: complemented side encoding removes conditional negation (309 bytes)

The v59 generator used `TEST DH,DH / JZ .oriented / NEG AL` to reverse a
piece's direction when the computer side moved. v60 changes the board
encoding for the computer side and uses DH as an all-zero or all-one mask:

- Human-side pieces retain their positive piece-kind codes.
- Computer-side pieces are stored as the bitwise complement of their
  piece-kind code. The computer pawn is FEh; the computer back-rank pieces
  are similarly complemented.
- Empty squares remain 00h. Mailbox sentinels become FFh.
- DH is 00h for human move generation and FFh for computer move generation.

The direction conversion is now `XOR AL,DH / SUB AL,DH`. For DH=00h this
leaves AL unchanged. For DH=FFh it computes `~AL - FFh`, which is
`~AL + 1 = -AL` modulo 256. This replaces the six-byte conditional
test/branch/NEG sequence with four bytes and saves **2 B**. The top-side
piece initialization and sentinel comparisons are changed consistently;
the move-vector table and mailbox geometry are unchanged.

The test matrix uses the FFh sentinel and complemented computer pieces for
v60. It verifies two human pawn moves and two computer replies, invalid move
rejection, quit handling, both board edges, a king step, a rook blocked by
an intervening enemy piece, and a direct rook capture when the intermediate
square is empty. The general interaction test and targeted capture-ray test
both pass in default and `-Ox` builds.

- v60 size: **309 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `40c4ffc2cab278e1989e563416594034f5fbfa3430d8028d50d76f5117b4f1a3`.
- GitHub Actions [run 52308108772](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52308108772)
  passed exact-size checks and all general and targeted tests for both builds.

v60 is the current measured minimum for this reduced-rule DOS interaction
profile. It remains **not standard Shogi**: captured pieces are discarded
rather than added to hands; promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition are not implemented.


## 2026-12-28 — v61: bound buffered input without increasing the binary (309 bytes)

v60 pointed the DOS buffered-input structure at `back+2`. That byte held
the value 8, so DOS function AH=0Ah could accept up to seven typed
characters plus carriage return. A line longer than the four-character move
notation could therefore overwrite the first bytes of the direction table
that follows the back-rank data.

v61 moves the input buffer start one byte earlier, to `back+1`. That byte
contains 5 in the back-rank initialization table and is already used before
the first input operation. Once the starting board is initialized, the
back-rank table is dead data and can safely be reused as the DOS input
buffer. DOS AH=0Ah interprets the maximum count as including the carriage
return, so a value of 5 permits at most four typed move characters. The
buffer's count, four characters, and carriage return all fit within the
back-rank data area and do not overlap the direction table.

The assembly instructions and all addresses used by the code remain the
same size: both v60 and v61 are **309 B**. The changed equate alters only
the immediate buffer address in the executable. A dedicated regression
test submits an eight-character invalid line, then a valid pawn move; it
checks that the first line is rejected safely and the second move still
produces the expected board update and CPU reply.

- v61 size: **309 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` images are byte-identical.
- SHA-256: `b0758730d5924ec4323195da96e223027520d08ed52614db9fa2832831833a5e`.
- GitHub Actions [run 52309684246](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52309684246)
  passed exact-size checks, ordinary interaction tests, and the bounded-input
  regression in both builds.

v61 is the current preferred 309-byte reduced-rule interaction image because
it retains v60's size and behavior while closing the input-buffer overwrite
case. It is still **not standard Shogi**: captured pieces are discarded
rather than added to hands; promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition are not implemented.


## 2026-12-28 — v62 rejected; v63 reaches 305 bytes

### v62: signed-boundary scan, 305 B but invalid

v62 removed the outer scan counter and the `PUSH CX / POP CX` pairs by
placing the 130-byte mailbox at `7F7Eh` and using `INC BP / JNS` to stop
when BP crossed 8000h. It assembled to 305 B, but the interaction test failed:
the mailbox base's low byte was 7Eh, while move-coordinate comparisons and
board offsets use the low byte as a zero-based mailbox offset. The shifted
address representation broke move selection and no CPU replies were emitted.
v62 is rejected; its 305-byte size must not be counted as a valid game.

### v63: page-aligned 256-byte mailbox window, 305 B

v63 keeps the signed-boundary technique but aligns the mailbox to `7F00h`.
The actual 130-byte 10x13 mailbox begins at that address, so the low byte of
each BP/BX address remains equal to the existing mailbox offset and the
coordinate parser/output code does not need adjustment. Initialization fills
256 bytes with FFh: the 130-byte board plus 126 bytes of sentinel padding.

The outer scan visits offsets 0000h through 00FFh. After processing offset
00FFh at BP=7FFFh, `INC BP` sets BP=8000h and SF=1, so `JNS .scan` falls
through and the scan ends. The previous 130-iteration counter is removed;
`XOR CH,CH` is sufficient to ensure that the inner ray `LOOP` uses the
8-bit CL values. The old per-piece outer-counter `PUSH CX / POP CX` pairs
are also unnecessary. The net reduction from v61 is four bytes.

This version has an explicit runtime memory precondition: the DOS COM
program's data segment must have writable offsets through 7FFFh, meaning at
least 32 KiB of segment memory from the PSP segment base. The entire
7F00h–7FFFh window is used. The first 130 bytes are the mailbox; bytes
130–255 are sentinel padding. The targeted test checks that all 126 padding
bytes remain FFh after human and computer move generation, including
blocked-rook and direct-capture fixtures. This is a narrower loader/memory
assumption than v61's 1000h mailbox and must be disclosed wherever v63 is
described.

- v63 size: **305 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `e01520d76972e31ec3ba8955542eded8673f8fd5d990738d86ed34865eaee27a`.
- GitHub Actions [run 52311985334](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52311985334)
  passed exact-size checks, default/optimized comparison, general
  interactions, long-input test, blocked and direct rook-capture tests, and
  the 126-byte padding integrity assertion for both binaries.

v63 is the current smallest verified 305-byte input-checked reduced-rule DOS
interaction image, subject to the 32-KiB DOS segment-memory precondition. It
is **not standard Shogi**: captured pieces are discarded rather than added
to hands; promotion, drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-28 — v64 rejected: 304-byte size-only candidate has illegal king sliding

v64 replaced the v63 six-byte ray-count selection with `MOV CL,1 / ADC CL,8`
and assembled to 304 B. Its default and `-Ox` outputs were byte-identical
with SHA-256 `25c86eb4224b9fcae2e71f19ad4b1277f17cfaa080aa6bb654d97beac5757f9e`.
The candidate passed the ordinary tests and the new long rook-ray cases,
but was not behaviorally equivalent.

The carry after `SHL AL,1` is zero for a one-step direction and one for a
sliding direction. `MOV CL,1 / ADC CL,8` therefore sets CL to **9** for a
one-step direction and **10** for a sliding direction. The one-step case
must be limited to CL=1. As a result, v64 can continue scanning a king's
one-step direction and accept an illegal multi-square king move.

The dedicated regression fixture contains only a human king on 5i and asks
it to move to 5a. The verified v63 rejects this input and leaves the board
unchanged; v64 accepts the move. GitHub Actions
[run 52314455631](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52314455631)
reproduced the error for both default and `-Ox` binaries.

v64 is therefore retained only as a rejected experiment. Its 304-byte file
size is **not** a valid Shogi interaction result. The current accepted
input-checked reduced-rule DOS COM interaction candidate remains v63 at
**305 B**, with its 32-KiB DOS segment-memory precondition. Future work must
preserve the distinction between one-step and sliding direction counts.


## 2026-12-28 — v65: reuse DI after pawn initialization (303 bytes)

v63 kept BP at the mailbox base throughout startup so it could write four
special rook/bishop placements after the zero-fill and back-rank loops.
This required `MOV BP,board / MOV DI,BP` at entry (five bytes). v65 instead
starts with only `MOV DI,board` (three bytes), removes the early BP setup,
and moves the four special placements until after the pawn-rank loop.

After the paired pawn initialization, DI has advanced from `board+80`
through nine `STOSB` writes, so its exact value is `board+89`. The four
special board offsets can then be addressed from DI:

- `[DI-58]` = `board+31`
- `[DI-52]` = `board+37`
- `[DI+2]` = `board+91`
- `[DI+8]` = `board+97`

All four use signed 8-bit displacements, so each store has the same encoding
length as the previous BP-relative store. Replacing the five-byte BP/DI setup
with the three-byte DI immediate load saves exactly **two bytes**. The move
generator still initializes BP itself when it starts, so no later code
depends on BP surviving startup.

The relocated stores use DI-based addressing, which defaults to DS. DOS COM
startup has DS equal to the PSP segment used by this program; the existing
BP-relative writes used SS, which is also the COM segment. The complete
initial-position regression checks both back ranks, both pawn rows, all
four special rook/bishop squares, and the 126-byte FFh padding region. The
ordinary interaction, long-input, blocked-rook, direct-capture, and
signed-boundary tests also pass.

- v65 size: **303 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `71e6dd7bbb693cd32c23d9ea78dd032224f432d99c91b1086d21ac63b269c756`.
- GitHub Actions [run 52315468999](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52315468999)
  passed exact-size checks, default/optimized comparison, initial-position
  verification, normal interaction tests, and all targeted regressions for
  both binaries.

v65 retains v63's runtime memory precondition: the DOS COM data segment must
provide writable offsets through 7FFFh (at least 32 KiB from the PSP segment
base), including the 7F00h–7FFFh scan window. It remains a reduced-rule
movement prototype, **not standard Shogi**: captured pieces are discarded;
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.


## 2026-12-28 — v66: remove unreachable promoted-piece vectors (295 bytes)

The current game rules do not implement promotion and no instruction changes
a piece's type into a promoted type. The four promoted-piece direction-vector
groups in the shared table were therefore unreachable in this executable.
v66 removes those eight data bytes and compacts the bishop and rook type
indices to match the shortened table:

- The promoted-bishop step-vector group at offsets 23–26 is removed.
- The promoted-rook step-vector group at offsets 32–35 is removed.
- Bishop type index 27 becomes 23.
- Rook type index 36 becomes 28.
- The computer-side complemented rook/bishop setup values are adjusted to
  preserve the same board representation: rook 28 / complement E3h, bishop
  23 / complement E8h.

The movement vectors that remain for ordinary bishop and rook pieces are
unchanged byte-for-byte. The new focused tests inspect the untouched initial
position and exercise:
- ordinary pawn movement and computer replies;
- a one-step bishop diagonal;
- a six-square bishop diagonal capture;
- a bishop ray blocked by an intervening enemy piece;
- a full-width rook capture from 1g to 9g;
- the same rook ray with an intervening blocker;
- recovery after an overlong input line;
- all 126 sentinel-padding bytes in the signed-boundary memory window.

Both the default and NASM `-Ox` outputs pass the test suite.

- v66 size: **295 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `d2f974ec9b4884be352f15431a18bca537e9ffd1e3131afd3912b8a4989571f1`.
- GitHub Actions [run 52316789968](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52316789968)
  passed exact-size checks, default/optimized byte comparison, and the v66
  initial-position, movement, blocker, input, and padding regression tests.

v66 retains the v63/v65 runtime memory precondition: the DOS COM data segment
must provide writable offsets through 7FFFh (at least 32 KiB from the PSP
segment base), including the 7F00h–7FFFh scan window. It remains a reduced-rule
movement prototype, **not standard Shogi**: captures are discarded; promotion,
drops, nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate,
checkmate adjudication and repetition are not implemented.


## 2026-12-29 — v67 rejected; v68 reaches 293 bytes

### v67: CPU-selection sentinel experiment, 294 B but invalid

v67 added `MOV DI,board+131` before the computer move search and removed
the four-byte `TEST DH,DH / JNZ .found` check. The intended idea was to
replace the CPU-side unconditional candidate acceptance with the ordinary
coordinate comparison against a fixed `FFFFh` pair. This does not work:
a comparison against a fixed value is not a wildcard and cannot match every
candidate. The human move is applied, but the computer search finds no
matching candidate and terminates without a reply.

GitHub Actions [run 52498618084](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52498618084)
includes a regression which compares v66 and v67 on the same one-pawn move.
It confirms v66 returns one CPU move while v67 returns none. v67's measured
294 B is therefore rejected and is not a valid interaction result.

### v68: avoid clearing the two back ranks before filling them (293 B)

The initialization first fills the 256-byte scan window with FFh. In v66,
the subsequent zero-fill loop cleared all nine interior rows, including the
top and bottom back-rank rows. The back-rank loop then overwrote those two
rows with the initial pieces.

v68 narrows the zero-fill loop to seven rows, starting at `board+30` and
ending after `board+99`. This still clears every interior square that must
start empty, including both pawn rows and the rows holding the rooks and
bishops, but it leaves the top back-rank row at FFh. The later back-rank
initialization writes the bottom piece normally with `STOSB`; for its
opposing piece, it now uses:

`SUB byte [DI-81],AL`

The top square still contains FFh, so `FFh - piece_code` equals the
bitwise complement of the piece code. This replaces `NOT AL / MOV [DI-81],AL`
with one memory subtraction, saving **two bytes**. No runtime segment
assumption changes.

The v68 initial-position test inspects all 81 playable squares, not just the
occupied rows. It verifies both back ranks, both pawn ranks, all four
rook/bishop locations, every expected-empty square, and the 126-byte FFh
scan-window padding. It also repeats the full interaction suite: pawn moves
and CPU replies, bishop step and long diagonal capture, bishop blocker,
full-width rook capture and blocker, overlong input, and mailbox bounds.

- v68 size: **293 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `0d747b334a46e0f3fbdcb7ffc32b947062ce7aacd4c856454d0b5625f62ba4bb`.
- GitHub Actions [run 52498618084](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52498618084)
  passed exact-size checks, default/optimized comparison, v67 rejection
  regression, complete 81-square initialization test, and all v68
  interaction and movement tests for both builds.

v68 retains the v63/v65 runtime memory precondition: the DOS COM data
segment must provide writable offsets through 7FFFh (at least 32 KiB from
the PSP segment base), including the 7F00h–7FFFh scan window. It remains a
reduced-rule movement prototype, **not standard Shogi**: captured pieces are
discarded; promotion, drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-29 — v69: reuse DI left by the zero-fill loop (290 bytes)

v68 clears seven 9-byte rows beginning at `board+30`. Each row ends with
`INC DI` to skip the FFh mailbox-border byte, so after seven iterations DI
is exactly `board+100`:

`board+30 + 7 × (9 + 1) = board+100`

The next instruction in v68 redundantly reloaded the same address with
`MOV DI,board+100` before writing the bottom back rank. v69 removes that
three-byte load and lets the back-rank loop consume the pointer already
established by the zero-fill loop. No other register is needed by the
zero-fill loop after it exits; `MOV SI,back` sets the source pointer and
`MOV CL,9` initializes the back-rank count.

The test suite is identical in scope to v68 and checks all 81 playable
starting squares, both back ranks, both pawn ranks, all four rook/bishop
squares, every expected-empty square, and all 126 sentinel-padding bytes.
It also tests pawn/CPU play, bishop step and long capture, blocker behavior,
full-width rook capture, input bounds, and the signed-boundary scan.

- v69 size: **290 B** in NASM 3.01 default and `-Ox`.
- The two executable images are byte-identical.
- SHA-256: `26c5f3f9b882920c75842e9b2edc4764716e9523af145624c5fc4c60d948612d`.
- GitHub Actions [run 52499611423](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52499611423)
  passed exact-size checks, byte comparison, complete 81-square initial
  board validation, and all interaction and movement tests for both builds.

v69 retains the v63/v65 runtime memory precondition: the DOS COM data
segment must provide writable offsets through 7FFFh (at least 32 KiB from
the PSP segment base), including the 7F00h–7FFFh scan window. It remains a
reduced-rule movement prototype, **not standard Shogi**: captured pieces are
discarded; promotion, drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-29 — v70: INC/DEC square-state test, no size gain

v70 replaces `CMP AL,0FFh / JE .next_direction / TEST AL,AL / JZ .candidate`
with `INC AL / JZ .next_direction / DEC AL / JZ .candidate`. FFh wraps to
zero on INC and is identified as a sentinel; a non-FFh value is restored by
DEC, while an originally empty zero value is again zero and is accepted as
an empty destination. Ordinary piece values are restored before the existing
ownership XOR and sign check.

The expected saving did not occur: on 8086, byte-register INC and DEC each
use a two-byte encoding, the same length as the replaced CMP and TEST
instructions. Both conditional branches remain necessary, so v69 and v70
are both **290 B**.

- v70 size: **290 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `094efe35763adbc35bd6e8f62eb92c3d377fc241c3f7d18ad0c83a778e27c3a6`.
- GitHub Actions [run 52504074208](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52504074208)
  passed empty-square, enemy-capture, own-piece blocker, sentinel-destination
  rejection, and the full v69 interaction matrix for both builds.

v70 is retained as a tested alternative implementation, not a smaller
candidate. The accepted minimum remains v69 at **290 B**.


## 2026-12-29 — v71: reuse the signed-overflow flag as failure status (289 bytes)

The generator's full scan window is page-aligned at `7F00h` and ends at
`7FFFh`. The final `INC BP` therefore changes BP from `7FFFh` to
`8000h`, setting the signed-overflow flag (OF=1). The `JNS .scan`
instruction tests SF but leaves OF unchanged, and the following `RET`
also preserves OF. Thus a scan with no matching move can return with OF=1
without executing `STC`.

Every successful candidate path has OF=0 before returning:
- The human path reaches `.found` only after an equal `CMP AX,[DI-2]`;
  equality means the subtraction did not overflow.
- The CPU path reaches `.found` through `TEST DH,DH`, which clears OF.

v71 therefore removes the one-byte `STC` and changes the two caller checks
from `JC` to `JO`. The human caller retries input when no candidate
matches; the CPU caller terminates when it has no reply. The ordinary
success/failure contract is unchanged, but the status is conveyed by OF
instead of CF.

- v71 size: **289 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `50f75ca0ef09841de0b90e065078d52aa6dcbeecf2769d66bec7f6ac51e41474`.
- GitHub Actions [run 52505523805](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52505523805)
  passed exact-size checks, byte comparison, the complete initial-position
  suite, pawn/bishop/rook interactions, blocked and direct captures,
  overlong-input handling, invalid-human-move retry, and CPU no-move
  termination for both binaries.

v71 retains the v63/v65/v69 runtime memory precondition: the DOS COM data
segment must provide writable offsets through 7FFFh (at least 32 KiB from
the PSP segment base), including the 7F00h–7FFFh window. It remains a
reduced-rule movement prototype, **not standard Shogi**: captured pieces
are discarded; promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition
are absent.


## 2026-12-29 — v72: remove redundant CH clear using the DOS register-preservation contract (287 bytes)

The move generator began with `XOR CH,CH`, costing two bytes. The call graph
and register lifetimes show that CH is already zero before every call:
- Startup uses `REP STOSB` and `LOOP` counts, each of which reaches CX=0000h.
- The input parser and board-update instructions do not write CX.
- The DOS buffered-input call is INT 21h / AH=0Ah. It returns the line in
  the caller's memory buffer and has no register return value. The documented
  MS-DOS calling convention preserves all registers unless a function
  explicitly returns a value in them.
- Within the move generator, every ray sets CL to one or nine before using
  `LOOP`; CH does not need to be reinitialized.
- The computer output loop sets CL=2 and uses `LOOP` until CX=0000h before
  the next human-input cycle.

Accordingly, v72 removes `XOR CH,CH` from the generator. This saves two
bytes. The preservation assumption is part of the ABI contract for standard
DOS INT 21h services; the test harness models it explicitly and now checks
both that AH=0Ah returns with the same CX it received and that every
generator entry has CH=0. The register-preservation rule is documented in
Randall Hyde's *The Art of Assembly Language*, MS-DOS Calling Sequence,
section 13.3.1:
https://www.plantation-productions.com/Webster/www.artofasm.com/DOS/ch13/CH13-4.html

- v72 size: **287 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `adf667db484fe5a53426e884949d5b4a2788b0e58fc67facba27ce4dfa10c4b1`.
- GitHub Actions [run 52506780158](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52506780158)
  passed exact-size checks, byte comparison, the complete initial-position
  suite, pawn/bishop/rook interactions, blocked/direct captures, overlong
  input handling, invalid-human-move retry, CPU no-move termination,
  CX preservation across every buffered-input call, and CH=0 assertions at
  every move-generator entry for both binaries.

v72 retains the v63/v65/v69/v71 runtime memory precondition: the DOS COM
data segment must provide writable offsets through 7FFFh (at least 32 KiB
from the PSP segment base), including the 7F00h–7FFFh scan window. It
remains a reduced-rule movement prototype, **not standard Shogi**: captured
pieces are discarded; promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition
are absent.


## 2026-12-29 — v73: share Lance as the Rook-vector suffix (286 bytes)

The Lance has one sliding direction, `F6h`, followed by the zero terminator.
The Rook has four sliding directions. Reordering the Rook's direction list
to `FFh,81h,8Ah,F6h,00h` makes its final two bytes identical to the Lance
list. The Lance piece code now points to the Rook table's final `F6h,00h`
suffix. This removes the separate two-byte Lance vector list.

The DOS buffered-input area previously reused the second byte of the
back-rank table as its maximum-length field. The new back-rank code at that
position is no longer five, so v73 moves the buffer's maximum-length byte
to the last byte of the COM image. The line data is then written immediately
after the image, beyond the static direction table. The test harness checks
that DX points to exactly the final image byte and that the maximum length
is five, then runs the overlong-input regression to ensure the table remains
intact.

- v73 size: **286 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `4673d70d3414172cf83570ba9dc8a75f773e67cc867596ab8739c5fd7d1ea284`.
- GitHub Actions [run 52515120883](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52515120883)
  passed v73 initial-board, move, capture, blocker, input-limit, CX-preservation,
  and relocated-buffer boundary tests for both builds.

## 2026-12-29 — v74: additionally share Pawn as the Silver-vector suffix (284 bytes)

The Pawn uses the single direction `76h`. The Silver list contains that
same direction, so v74 reorders Silver's list to
`75h,77h,09h,0Bh,76h,00h`. The Pawn's piece code now points directly at
the Silver list's final `76h,00h` suffix. The extra two-byte Pawn list is
removed. The Lance/Rook suffix sharing and end-of-image input buffer from
v73 remain in place.

The pawn board code changes from `01h` to `08h`, the new table offset.
The opposing pawn becomes its complement `F7h`; other back-rank and
special-piece IDs are adjusted to the new compact table offsets. The tests
cover the complete starting position, pawn movement and CPU replies,
bishop/rook movement/captures/blockers, bounded and overlong input,
sentinel padding, failed-move retry, CPU no-move termination, CX
preservation, CH=0 entry, and the input-buffer-at-image-end invariant.

- v74 size: **284 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `5213736809540c5c0129d019eb66077b7daa3b5ee5921b12759bbb35f89b2bf8`.
- GitHub Actions [run 52515120883](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52515120883)
  passed exact-size checks, byte comparison and the complete v73/v74 test
  suites for both builds.

v74 retains the v63/v65/v69/v71/v72 runtime memory precondition: the DOS COM
data segment must provide writable offsets through 7FFFh (at least 32 KiB
from the PSP segment base), including the 7F00h–7FFFh scan window. This is
still a reduced-rule movement prototype, **not standard Shogi**: captured
pieces are discarded; promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication, and repetition
are absent.


## 2026-12-29 — v75: reuse an executed ADD opcode as the DOS input-buffer maximum (283 bytes)

The v74 program stored the DOS AH=0Ah maximum-length byte (`05h`) as
a separate final byte of the COM image. v75 removes that byte and makes
`input_buf` point to the opcode of an initialization instruction.

After the back-rank loop, AX is `001Bh`: `AL` is the final back-rank code
and `AH` remains zero from startup. The v75 instruction
`ADD AX,0F6EDh` therefore computes the same `F708h` pawn-code pair as
the v74 `MOV AX,0F708h`. The 8086 encoding of `ADD AX,imm16` starts with
opcode byte `05h`, so that opcode itself is the DOS input buffer's
maximum-length byte. No extra `DB 5` is needed.

DOS AH=0Ah preserves the maximum byte at DS:DX and writes the count and
characters beginning at DX+1. With maximum five, this overwrites six bytes
at DX+1 through DX+6: the ADD immediate, the already-executed `MOV DI,board+80`,
and the opcode byte of the following `MOV CL,9`. All those instructions
have executed during startup before the first input request. The program
never jumps back to that initialization block.

The test harness verifies:
- DX points inside the COM image at a byte equal to `05h`.
- The six bytes that AH=0Ah will overwrite have all been executed before
  the first input call.
- The ADD opcode itself was executed before being used as the max byte.
- No subsequent instruction executes from any of the six overwritten bytes.
- The maximum byte remains five through later input calls.
- Four-character input, overlong input rejection, valid move retry, board
  initialization, movement, captures, blockers, and CPU response behavior
  remain correct.

- v75 size: **283 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `5671b0aa6476af97cd8e3a0c16172885682e51555247118ba2262ca5ab0ef5df`.
- GitHub Actions [run 52517227613](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52517227613)
  passed exact-size checks, byte comparison, the entire v74 regression matrix,
  and the new consumed-code buffer lifetime assertions for both builds.

v75 retains the 32-KiB DOS COM segment-memory precondition from v63 and the
reduced-rule Shogi limitations: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are not implemented.


## 2026-12-30 — v76: use the final direction terminator as the empty-piece sentinel (282 bytes)

In the previous layout, the empty-piece type zero indexed the byte
immediately before `directions`, which was a separate `DB 0`. v76 reverses
the piece-code mapping: each piece code is now the distance from the final
direction-table terminator back to that piece's list start.

The generator now calculates the pointer as
`SI = directions_end - 1 - piece_code`, using
`MOV SI,directions_end-1 / CBW / SUB SI,AX`. Empty squares have code zero,
so they point directly at the last `00h` terminator (the Rook list's
terminator). The standalone leading `DB 0` is removed. The `SUB SI,AX`
instruction is the same size as the prior `ADD SI,AX`, making this a net
one-byte data reduction.

All piece IDs are reassigned to the new reverse offsets:
- Knight 27, Silver 24, King 18, Gold 15.
- Bishop 9, Rook 4, Lance 1, Pawn 20.
- Opposing Pawn is `EBh`; the four special rook/bishop squares use
  `F6h,FBh,04h,09h`.

The v76 test suite validates every starting square, all existing pawn/
bishop/rook interaction tests, both Lance long-capture and blocked-ray
behavior, bounded/overlong input, retry after an invalid move, CPU no-move
termination, CX preservation, CH=0 at every generator entry, and the
consumed-code input-buffer lifetime. Default and `-Ox` are byte-identical.

- v76 size: **282 B** in NASM 3.01 default and `-Ox`.
- SHA-256: `5db0472ef95ccd87b1b3ac0379f407874dbc5a0ceedf9777e466177a767607c5`.
- GitHub Actions [run 52645640111](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52645640111)
  passed exact-size checks, byte comparison, and all v76 tests for both
  binaries.

v76 retains the v63 32-KiB DOS COM segment-memory precondition and remains
a reduced-rule Shogi-like movement prototype, not standard Shogi:
capture-to-hand, promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication and repetition
are not implemented.


## 2026-12-30 — v79: share the move-generator RET instruction (281 bytes)

The move generator returned on an unsuccessful full scan with a RET
immediately before the `.found` label, and successful move discovery used
a second RET at `.found`. Both paths already rely on OF to communicate their
result: an unsuccessful scan ends after `INC BP` changes `7FFFh` to
`8000h` (OF=1), while successful paths reach `.found` with OF=0.

The first RET was redundant. Removing it makes the unsuccessful scan fall
through to the same `.found: RET` used by successful paths. RET does not
modify OF, so the caller's `JO` checks still distinguish retry/termination
from a valid move. This saves one byte.

The v79 test suite checks successful human moves, CPU replies, failed-human
move retry, CPU no-move termination through the shared RET, all 81 initial
squares, pawn/bishop/rook movement and capture blockers, Lance long capture
and blocker behavior, input limits, CX/CH invariants, and the consumed-code
input buffer lifetime.

- v79 size: **281 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06`.
- GitHub Actions [run 52651756503](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52651756503)
  passed exact-size, byte comparison, and the full v79 test suite for both
  binaries.

## 2026-12-30 — v80: INC-based square classification, same size (281 bytes)

v80 tries replacing the `CMP AL,FFh / JE` sentinel test and
`TEST AL,AL / JZ` empty-square test with `INC AL / JZ` and
`CMP AL,1 / JE`. The increment maps the FFh sentinel to zero and an empty
square to one. For occupied pieces, incrementing the byte does not change
its sign because all live piece codes are in 01h–1Bh and their opposing
complements remain E4h–FEh; the existing XOR/sign ownership check therefore
continues to classify same-side and enemy pieces correctly.

The substitution does **not** reduce size. On 8086, `CMP AL,imm8` has a
two-byte accumulator-specific encoding, so the original two comparisons
and the replacement sequence both take eight bytes including branches.
v80 is retained as a same-size alternative with explicit own-piece blocker
and FFh sentinel-edge tests.

- v80 size: **281 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `ab80c197aedf4ca4a2858f41f2a7f915821d6426d6a056879e0d2203b4495c9e`.
- GitHub Actions [run 52652261569](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52652261569)
  passed both v79 and v80 tests for both build modes.

The accepted minimum is v79 at **281 B**. v80 does not supersede it.


## NASM 3.01 optimization-level sweep for v79 (2026-12-30)

The same v79 source was assembled with NASM's explicit optimization levels.
All four additional build profiles passed the complete v79 emulator test
suite. The measured output sizes were:

| NASM option | Size | SHA-256 | Result |
|---|---:|---|---|
| default | 281 B | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Baseline |
| `-O0` | 282 B | `6ad9b6774a1b57b6ee82d06bb1a58e9a42a50553308401d2febffe076936b2c9` | +1 B |
| `-O1` | 324 B | `3768e6631bcac187d2e1e3232b9b07b40fd94331722804c1a468978c7ae33f6f` | +43 B |
| `-O2` | 281 B | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Same as baseline |
| `-Ox` | 281 B | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Same as baseline |

GitHub Actions [run 52653921807](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52653921807)
assembled all profiles, measured their exact sizes and hashes, and passed
the complete test suite for default, `-Ox`, `-O0`, `-O1`, and `-O2`.
The workflow now pins the size and SHA-256 of each explicit optimization
level and checks that `-O2` is byte-identical to default.

The sweep did not improve the 281-byte minimum. NASM `-O2` and `-Ox`
produce the smallest verified image; `-O0` is one byte larger and
`-O1` is substantially larger for this source.


## 2026-12-30 — v82: share the two coordinate-conversion sequences (278 bytes)

The input parser converted the two USI coordinates with two copies of the
same seven-byte sequence:

`LODSW / SUB AX,5F31h / AAD / STOSB`

Each sequence reads one pair of ASCII characters, converts the file/rank
pair to the mailbox coordinate byte, and writes the compacted result into
the input buffer. The duplicate was replaced with one loop:

`MOV CL,2 / LODSW / SUB AX,5F31h / AAD / STOSB / LOOP`

The loop body is seven bytes and the setup/branch cost four bytes, for
eleven bytes total instead of fourteen. This removes **three bytes**.

The parser already receives CX preserved by DOS AH=0Ah, and CH is zero
under the existing initialization and ABI invariant. Setting CL to two
therefore makes CX=0002h. Two iterations consume it to CX=0000h before
the first move-generator call. The v82 test harness adds an explicit
assertion that the first move-generator entry sees CX=0000h, in addition
to the existing checks that DOS AH=0Ah preserves CX, CH remains zero at
every generator entry, and the consumed-code input buffer is not executed
after it is overwritten.

- v82 size: **278 B** in NASM 3.01 default and `-Ox`.
- Default and `-Ox` are byte-identical.
- SHA-256: `9de4ee8ddfbe65a6f9ec5c5cc231d34db967bf13c884e6d1f6f71df05d076722`.
- GitHub Actions [run 52656117259](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52656117259)
  passed exact-size checks, byte comparison, the full v79 movement/interaction
  matrix, and the new first-generator-CX-zero assertion for both binaries.

v82 retains the 32-KiB DOS COM segment-memory precondition and the reduced
Shogi rule scope. It is not standard Shogi: captures are discarded, and
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication, and repetition are not implemented.


## 2026-12-30 — v83: use DI for the board cursor and BP for the target pair (276 bytes)

v82 kept the source-square cursor in BP and the user's target coordinate
pair in the input buffer. That required BP-based zero-displacement memory
operands, which encode with an extra displacement byte on the 8086.
v83 changes the register allocation:

- The parsed target pair is loaded once into BP with MOV BP,[DI-2].
- DI becomes the board scan cursor, initialized to board.
- The scan reads the current square with MOV AL,[DI] and advances DI
  at the existing scan continuation.
- The source-piece ownership check and source-square exchange use
  [DI], which has a shorter 8086 encoding than [BP].
- The generated candidate pair is built from DI and compared directly
  with BP using a register-register comparison.

This removes the scan's MOV SI,BP / LODSB pair in favor of the shorter
MOV AL,[DI], shortens the source-piece XOR and both source-square XCHG
instructions, and replaces the memory target comparison with a
register-register comparison. The one-time MOV BP,[DI-2] load is smaller
than the combined savings.

- v83 size: **276 B** in NASM 3.01 default and -Ox.
- Default and -Ox are byte-identical.
- SHA-256: 99b007804fe5764ca0eaa250970ed707aa3319cd0d3df71870395306b962d7ad.
- GitHub Actions [run 52657882980](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52657882980)
  passed exact-size and byte-comparison checks plus the full initial-board,
  movement, capture/blocker, long Lance, failed-input retry, CPU no-move,
  CX/CH, and consumed-code input-buffer lifetime suite for both builds.

v83 retains the 32-KiB DOS COM segment-memory precondition and all v82
reduced-rule limitations. It is not standard Shogi: captures are discarded,
and promotion, drops, nifu, dead-rank restrictions, king safety/check
evasion, pawn-drop mate, checkmate adjudication, and repetition are absent.


## 2026-12-30 — v84: alternate coordinate-output register handoff (276 bytes, no size gain)

v84 tries moving the first output coordinate into AL before the AAM loop,
then using XCHG AL,DH to load the second coordinate after the first pair
has been printed. The intended replacement was:

- Before the output loop: XCHG AL,DL
- Inside the loop: omit MOV AL,DL and use XCHG AL,DH after each character pair

This preserves the same source-then-destination coordinate order and passes
the entire v83 regression suite. It does **not** reduce the binary, because
8086 byte-register XCHG instructions are two bytes, the same length as the
removed MOV AL,DL; the extra setup XCHG offsets the deleted MOV.

- v84 size: **276 B** in NASM 3.01 default and -Ox.
- Default and -Ox are byte-identical.
- SHA-256: `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255`.
- GitHub Actions [run 52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406)
  passed exact-size, byte comparison, and the complete v84 movement/output
  regression suite for both binaries.

v84 is retained as a tested output-register alternative. The smallest
verified input-checked interaction image remains v83 at **276 B**.


## 2026-12-30 — v84: alternate coordinate-output register handoff (276 bytes, no size gain)

v84 tries moving the first output coordinate into AL before the AAM loop,
then using XCHG AL,DH to load the second coordinate after the first pair
has been printed. It removes the in-loop MOV AL,DL and uses XCHG AL,DL
before the loop. The source-then-destination output order is unchanged.

This does **not** reduce the binary: 8086 byte-register XCHG instructions
are two bytes, the same length as MOV AL,DL. The extra setup XCHG offsets
the deleted MOV. v84 is retained as a tested alternative, not a new minimum.

- v84 size: **276 B** in NASM 3.01 default and -Ox.
- Default and -Ox are byte-identical.
- SHA-256: `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255`.
- GitHub Actions [run 52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406)
  passed exact-size checks, byte comparison, the full board/movement/
  capture/blocker/input/output suite, and both build profiles.

The accepted minimum remains v83 at **276 B**.
