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


## 2026-12-27 — v7 to v13 size and input-check matrix

GitHub Actions [run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001)
assembled every DOS candidate with NASM 3.01, compared ordinary and \`-Ox\`
builds, ran the independent move-generator tests, then ran each interaction
candidate under Unicorn. All assembly, size assertions, interaction tests and
artifact uploads passed. Every ordinary/\`-Ox\` pair had the same size and
SHA-256.

### Size measurements

| Source | Size | SHA-256 | Result |
|---|---:|---|---|
| \`shogi_tiny_game_v4.asm\` | 288 B | \`5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73\` | Smallest candidate |
| \`shogi_tiny_game_v5.asm\` | 292 B | \`7a747add61e84205cf3ae56ebacc957260ee739f2d49e386b351187602955bff\` | Empty-source rejection |
| \`shogi_tiny_game_v6.asm\` | 292 B | \`3442f4e13998fcbf77bf4e42ea9fa01f42ccc0d0fff69178f75332e783e78a49\` | Register reuse; same size |
| \`shogi_tiny_game_v7.asm\` | 292 B | \`caa1604ef865b1a9a5e9feff962b43a06f2fd47b3981f8911591ad1c194d7a2c\` | Direct-memory scan; same size |
| \`shogi_tiny_game_v8.asm\` | **289 B** | \`618dea5239cdc89bbead4641e5838cf6b0e312ba0d00bdd97bde4b82afe94605\` | Compact AAD parser; rejects empty sources |
| \`shogi_tiny_game_v9.asm\` | 303 B | \`025b2de6a589b8e43256c2d2b30b73e36b224698fd4f7da18b7ac1f678a38515\` | Also rejects friendly-occupied destinations |
| \`shogi_tiny_game_v10.asm\` | 300 B | \`1a166bbaddafed0b8959ed824cbd8595a6d4d02d81bd425125351de6cbf3acc9\` | Rejects human attempts to move opponent-side pieces |
| \`shogi_tiny_game_v11.asm\` | **299 B** | \`885e15f1d7fac523325f4731fd1da91a78903257a5eb8fceb3238be0bb53224d\` | Same checks as v10, one byte smaller |
| \`shogi_tiny_game_v12.asm\` | 314 B | \`e7183820efeb514a6c3b4ce66c4a55472742d15cdda02c0c460618d85bf5bfc8\` | Combines empty-source, side and friendly-destination checks |
| \`shogi_tiny_game_v13.asm\` | 307 B | \`8d56b571cdc086fbee1039faf25dd413d8044e9e0df4a69b983d3de260d1e28a\` | Same combined checks, AH-based colour/source handling |

### Implementation details

- v7 replaced the source-square \`mov si,bp; lodsb\` sequence with a direct
  \`mov al,[bp]\`. The test suite passed, but the image remained 292 bytes.
- v8 changed the coordinate parser to use \`aad\` directly on ASCII digits and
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


## 2026-12-27 — Verified 91-byte caller-board first-move selector

The two compact selector candidates were assembled and tested by GitHub Actions
[run 52048388353](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52048388353)
using NASM 3.01 and Unicorn.

| Candidate | Ordinary | `-Ox` | SHA-256 |
|---|---:|---:|---|
| `shogi_first_move_100.asm` | 96 B | 96 B | `a2d93d9c7171da380d9381d1d81227da54d27f5e2c36729586aa192ea0b79f64` |
| `shogi_first_move_90.asm` | **91 B** | **91 B** | `1a41730230e8d468202c95e955e46534345e082f3c0d59979b88af8f129b984f` |

Both ordinary and optimized outputs were byte-identical. Each of the four
measured images passed 71 independent move-oracle cases. The test deliberately
enters with DF=1, so both programs execute `CLD` before `LODSB`.

The 91-byte ABI returns the source and destination addresses in BP/BX and
reports success through CF. The AX-return candidate spends additional bytes
packing both addresses into AX and zeroing AX on the no-move path. The register
ABI therefore saves five bytes without changing the tested move-selection
contract.

**Scope:** caller-supplied 10×13 mailbox; Black side only; first adjacent
pseudo-legal destination; sliders are treated as one-step pieces. No board
setup, human input/output, promotion, hands/drops, king safety, checkmate or
repetition. This is a component, not a playable standard-Shogi program.

The previous no-`CLD` 95-byte candidate remains rejected because it fails
when the entry direction flag is set. NASM `-Ox` did not reduce either
accepted candidate.


## 2026-12-30 — 81-byte mask-table selector (verified)

The caller-board first-move selector was reduced from 91 B to 81 B by replacing
the per-piece offset/list representation with a 10-bit mask for each piece and
one shared ten-byte signed-delta table.

The first mask-table draft assembled to 82 B but failed the random-12 oracle
case. The direction pointer advanced twice on a set mask bit whose target was
not available: `LODSB` had already incremented SI, then the shared skip label
incremented it again. That candidate was rejected.

The corrected 84 B version used separate paths to advance the pointer exactly
once and passed all 71 oracle cases. The final 81 B version simplified the loop
further: `LODSB` now executes on every iteration, so the direction pointer
advances regardless of the mask bit; `JNC` skips only the destination check.
This removed the explicit pointer increment and the extra jump.

GitHub Actions [run 52658302026](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52658302026)
used NASM 3.01 and passed both the ordinary and `-Ox` builds through the
independent 71-case first-move oracle.

- Ordinary binary: **81 bytes**.
- NASM `-Ox` binary: **81 bytes**, byte-identical.
- SHA-256 for both: `5c9bf7d5eedaa75e0fdb8eeafc66ee7f98fcfddf10239a1adae613bad24fc9eb`.
- Input: caller-supplied 10×13 mailbox with leading guard at 1000h.
- Output: BP=source address, BX=destination address, CF=0 on a candidate; CF=1 when no candidate exists.
- Scope: Black side only; all listed piece kinds use one-step offsets, including sliders. No promotion, hands, drops, king safety, checkmate, or repetition.

The table payload is 28 B (18 B of 16-bit masks plus 10 B of direction deltas),
compared with 46 B for the earlier 9-byte piece-offset table plus 37-byte
variable-length direction lists. The 18-byte data reduction is partly offset
by mask extraction and iteration code. The final binary is 10 B smaller than
the 91-byte baseline. The active next threshold is below 80 B; it has not been
achieved.


## 2026-12-30 — 79-byte DI-return selector (verified)

The 81-byte mask selector still read its source square through BP. In 16-bit
8086 addressing, the ModR/M combination that would mean `[BP]` with no
displacement is reserved for direct `disp16` addressing. A true `[BP]`
operand therefore needs an explicit zero disp8 byte, while `[DI]` has a
no-displacement encoding. Moving the board scan pointer from BP to DI removes
that extra displacement byte. This produced an 80-byte candidate.

The exact byte-count reason is documented in the 8086 addressing-mode
references:
- Steve Morse, *The 8086/8088* (BP zero-displacement exception):
  https://stevemorse.org/8086/8086.pdf
- 8086/8088 addressing table (DI no-displacement entry):
  https://mitchwaite.com/wp-content/uploads/2023/11/1982-80868088-Microprocessor-Primer.pdf

The 80-byte build was verified in GitHub Actions
[run 52659029104](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659029104):
ordinary and NASM `-Ox` output were byte-identical, SHA-256
`804651fc0a7db154590bcde186a80a270cf0721748f8815e7a0f49bb7acc9381`,
and each binary passed all 71 independent oracle cases.

A further one-byte reduction replaced:

```asm
mov al,[bx]
or al,al
js .emit
```

with:

```asm
test byte [bx],0x80
js .emit
```

Only bit 7 is needed: empty squares (80h) and White pieces (81h–88h)
have the sign bit set, while the sentinel (00h) and Black pieces (01h–08h)
have it clear.
`TEST` computes the AND only to set flags and does not write the result back,
so the temporary AL load and OR are unnecessary.

The 79-byte build was verified in GitHub Actions
[run 52659170482](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659170482):
- NASM 3.01 ordinary output: **79 bytes**.
- NASM 3.01 `-Ox` output: **79 bytes**, byte-identical.
- SHA-256 for both: `71ebf94b484ab62dfc0accaba61c46116c86a6b21a057678bf1aa2f2455c1c6b`.
- Both exact binaries passed **71 independent oracle cases**.
- Result ABI: DI=source address, BX=target address, CF=0 on a candidate; CF=1 if none.

This is still only a caller-board, Black-side one-step pseudo-legal selector.
Sliders are not ray-traced, and the program does not implement board setup,
input/output, promotion, hands/drops, king safety, checkmate, or repetition.
It is not a playable standard-Shogi program. The next component target is
78 bytes; it has not yet been achieved.


## 2026-12-30 — 77-byte 8-bit regular-mask selector (verified)

The 79-byte candidate stored nine 10-bit movement masks in 18 bytes and used
a shared ten-entry direction table. Inspection showed that the two
non-adjacent offsets (the Knight jumps) are only used by the Knight; all other
piece types use only the eight adjacent offsets.

The new candidate stores a one-byte mask for each piece type:
`00,02,02,00,A7,5F,A5,5A,FF`. The eight adjacent direction bytes come first in
the shared table, followed by the two Knight jump offsets. For the Knight
(piece code 3), the candidate places 03h in DH, setting mask bits 8 and 9 so
the same ten-iteration loop handles its two special jumps. For other pieces
DH is cleared and DL supplies the eight adjacent-direction bits. This reduces
the mask table from 18 bytes to 9 bytes.

The extra Knight discrimination and high-byte setup add code. The total image
was measured, not inferred from the table saving: **77 bytes**, two bytes
smaller than the 79-byte DI candidate.

GitHub Actions [run 52659972318](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659972318)
passed ordinary and NASM `-Ox` builds through the independent 71-case oracle.

- Ordinary DOS COM: **77 bytes**.
- NASM `-Ox` DOS COM: **77 bytes**, byte-identical.
- SHA-256 for both: `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c`.
- Result ABI: DI=source address, BX=target address, CF=0 on a candidate; CF=1 if none.

This remains a caller-board, Black-side one-step pseudo-legal selector.
Sliders are not ray-traced, and the program does not implement board setup,
human input/output, promotion, hands/drops, king safety, checkmate or repetition.
It is not a playable standard-Shogi program. The next component target is
76 bytes or less; it has not yet been achieved.


## 2026-12-30 — 76-byte mask selector with AL-side compare (verified)

The 77-byte candidate compared the piece code in SI using `cmp si,3`. In
16-bit x86 encoding this immediate comparison takes three bytes. The original
piece code is still in AL after the source-square read, so the experiment moves
the comparison before `CBW` and uses `cmp al,3`, a two-byte encoding.

The critical ordering is:

```asm
xor dh,dh
cmp al,3
cbw
xchg ax,si
mov dl,[piece_masks+si]
jne .regular
mov dh,3
```

`CBW`, `XCHG` and `MOV` do not modify the flags set by `CMP`; the
`JNE` therefore still tests the piece-code comparison after the indexed
mask load. Clearing DH occurs before CMP so that it does not overwrite the
comparison flags.

GitHub Actions [run 52660454967](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52660454967)
passed the ordinary and NASM `-Ox` candidates through the independent 71-case
oracle.

- Ordinary DOS COM: **76 bytes**.
- NASM `-Ox` DOS COM: **76 bytes**, byte-identical.
- SHA-256 for both: `a98d1210ec2bcc0381a9c4d763d5e8e949a4a41d997c9153d3eecc40d509b020`.
- Result ABI: DI=source address, BX=target address, CF=0 on a candidate; CF=1 if none.

This remains a caller-board, Black-side one-step pseudo-legal selector and
not a playable standard-Shogi program. The next component target is 75 bytes
or less; it has not yet been achieved.


## 2026-12-30 — 75-byte compact Pawn/Lance class selector (verified)

The 76-byte standard piece-code candidate stores a nine-byte mask table.
The Pawn and Lance masks are identical for this deliberately restricted
one-step selector: both move only one step forward. A new input ABI maps
Pawn and Lance to a shared class code 1, then maps Knight, Silver, Gold,
Bishop, Rook and King to classes 2 through 7. Empty squares retain 80h,
sentinels retain 00h, and side remains in bit 7.

The lookup table is reduced from nine entries to eight bytes:
`00,02,00,A7,5F,A5,5A,FF`. The caller performs the class conversion before
calling the component. This is a different input ABI from the 76-byte
candidate, so the result is reported separately rather than described as
a transparent optimization for an unchanged caller.

GitHub Actions [run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703)
verified the ordinary and NASM `-Ox` images with the same independent oracle:
- Ordinary DOS COM: **75 bytes**.
- NASM `-Ox` DOS COM: **75 bytes**, byte-identical.
- SHA-256 for both: `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`.
- Each exact binary passed **71 oracle cases**.
- Return ABI: DI=source address, BX=target address, CF=0 on a candidate; CF=1 if none.

This remains a caller-board, Black-side one-step pseudo-legal component.
It does not initialize the board, read or print moves, trace sliders, handle
promotion, drops, king safety, checkmate or repetition. It is not a playable
standard-Shogi program. The next component target is 74 bytes or less.


## 2026-12-30 — 68-byte preloaded-register payload (verified)

The 75-byte entry-point profile initializes its mailbox pointer, scan count
and direction flag. A callable version moves those preconditions to the
caller: DI=mailbox start, CX=130 and DF=0. The 68-byte payload retains the
absolute mask/direction table references and returns source in DI, target in
BX, CF=0 on a candidate and CF=1 otherwise.

GitHub Actions [run 52661587572](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661587572)
used NASM 3.01; ordinary and `-Ox` outputs were both **68 bytes**, byte-identical,
and each passed the independent 71-case oracle.
SHA-256: `22a34e44ffb88c46555c0644e6ec03f9bd589a2d27de9a2d5e2a1503e14876b5`.

## 2026-12-30 — 64-byte XLAT payload (verified)

A one-byte `XLAT` replaced the longer indexed mask load. The caller supplies
BX=the eight-byte piece-mask table base and BP=the direction-table base, in
addition to DI=board, CX=130 and DF=0. XLAT reads DS:[BX+AL] into AL and does
not modify flags; `XCHG AX,DX` then transfers the mask into DX while preserving
the comparison flags for the Knight special case.

GitHub Actions [run 52663583948](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52663583948)
used NASM 3.01; ordinary and `-Ox` outputs were both **64 bytes**, byte-identical,
and both passed 71 oracle cases.
SHA-256: `be4a98c3ac351b247e1f5acd98536886efa09c59916019fb603ba5f96ca06a14`.

## 2026-12-30 — 63-byte XLAT payload with no dummy zero entry (verified)

The 64-byte XLAT table had an unused zero mask at index zero because the
source scan admitted the 00h mailbox sentinel. The source test was changed
from `JS` to `JLE`: with `OR AL,AL`, this skips both sign-bit-set empty/White
cells and the zero sentinel. The table can therefore omit its index-zero
dummy byte. BX is passed as `piece_masks-1`, so class 1 still indexes the first
real mask byte. The remaining seven mask entries and ten direction offsets
are unchanged.

GitHub Actions [run 52663894986](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52663894986)
used NASM 3.01; ordinary and `-Ox` outputs were both **63 bytes**, byte-identical,
and both passed 71 independent oracle cases.
SHA-256: `d5f83ecfdfef74cdbeb8675cfa652108b60e7dbf6d508f2acea1f4710ba3bbb2`.

The 63-byte result is a preloaded callable payload, not a self-initializing
COM entry point or a playable Shogi program. The caller's register/table setup
must be measured or reported separately.


## 2026-12-30 — 61-byte occupancy-only XLAT payload (verified)

The 63-byte preloaded payload used Pawn/Lance=1, Knight=2, then Silver
through King=3..7. It spent two bytes on `CMP AL,2` to identify the Knight.
The source scan already executes `OR AL,AL`; its ZF flag is preserved by
`CBW`, `XLAT`, and `XCHG AX,DX`. The new ABI maps Knight to class zero
and uses `JNZ` after the XLAT/XCHG sequence. A zero result from the original
source read therefore identifies the Knight, without a separate CMP.

The rest of the occupancy ABI is intentionally collapsed:
- Black: Knight=0, Pawn/Lance=1, Silver=2, Gold=3, Bishop=4, Rook=5, King=6.
- Empty and every White piece: `80h`.
- Sentinel: `FFh`.

This is valid only for this first-candidate selector: it scans Black pieces,
does not need to distinguish the individual White piece type, and only needs
to know whether a destination is empty or White-occupied. The caller converts
the original board into this occupancy-only representation; that conversion
is not included in the 61-byte code image.

The first 61-byte draft used `TEST [DI],80h / JS` for target availability.
It failed random oracle case 2 because `FFh` sentinel cells also have bit 7
set, so they were incorrectly treated as empty/White targets. That draft was
rejected. The verified variant uses `CMP byte [DI],80h / JE`, which accepts
only the shared empty/White value and rejects both sentinels and Black pieces.
The replacement has the same five-byte instruction length.

GitHub Actions [run 52665408568](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568)
verified the exact normal and NASM `-Ox` outputs:
- Ordinary DOS COM callable payload: **61 bytes**.
- NASM `-Ox` callable payload: **61 bytes**, byte-identical.
- SHA-256 for both: `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65`.
- Both exact binaries passed **71 independent oracle cases**.
- ABI: DS addresses board/tables; BX=piece-mask base; BP=direction base;
  DI=mailbox; CX=130; DF=0. On success DI=target, BX=source, CF=0.

The 61-byte image is a callable payload, not a self-initializing COM entry
point or a playable Shogi program. The next target is 60 bytes.


## 2026-12-30 — rejected 59-byte SI-preload experiment

A further experiment attempted to remove the two-byte `PUSH BP / POP SI`
sequence by having the caller preload SI with the direction-table base.
The image assembled to 59 bytes, but failed the random-2 oracle case.

Reason: `LODSB` advances SI for each of the ten direction entries. The next
Black source square therefore needs SI reset to the beginning of the direction
table. Preloading SI only establishes the initial pointer; it does not preserve
a reusable base. A second base register is still required, plus a two-byte
copy back to SI. Replacing `PUSH BP / POP SI` with `MOV SI,BP` is also two
bytes, so this does not reduce the payload. The 59-byte candidate was rejected
and removed from the CI matrix; the verified 61-byte XLAT payload remains the
smallest accepted result under the current caller ABI.

This is a useful negative result: a caller-preloaded pointer is not free if the
routine consumes or mutates that pointer. The full contract must include the
lifetime of every register across inner and outer loops.


## 2026-12-30 — 45-byte 8086 piece-aware single-source selector (verified)

`shogi_single_source_xlat.asm` receives the source square and compact piece
class from its caller, then checks the one-step destinations for that piece.
It includes the seven-byte piece-mask table and ten-byte signed direction
table. It does not scan the board to select a source piece.

- NASM 3.01, strict 8086, ordinary image: **45 bytes**.
- NASM `-Ox` image: **45 bytes**, byte-identical.
- SHA-256: `4b75a0d3f224fabe608b504b7d7532a16f37cf1a6ac60207a6e409cf3ac5ddaf`.
- Both exact images passed **71 independent oracle cases**.
- CI: [run 52666568010](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52666568010).
- ABI: DS=board/tables, BX=piece-mask base, SI=direction-table base,
  DI=selected source square, AL=compact piece class, CX=10, DF=0.
  Success returns target in BX and source in DI with CF=0; no target sets CF=1.

## 2026-12-30 — 27-byte 8086 generic direction-mask selector (verified)

`shogi_mask_direction_xlat3.asm` removes all piece-class lookup logic. The
caller supplies the selected source square and ten-bit direction mask in DX.
The 27-byte flat image includes the ten-byte direction table and a 17-byte
loop/status routine.

- NASM 3.01, strict 8086, ordinary image: **27 bytes**.
- NASM `-Ox` image: **27 bytes**, byte-identical.
- SHA-256: `1f1b9af7b6173412e5d568e353ac9c1c17931a020dcf061fc20e586bbea1897a`.
- Both exact images passed **71 independent oracle cases**.
- CI: [run 52667698024](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52667698024).
- ABI: DS=board/directions, SI=direction-table base, DI=source square,
  DX=10-bit mask, CX=10, DF=0. On success BX=target and CX>0; on exhaustion
  CX=0. CF is unspecified.
- Address constraint: the code uses `ADD BL,AL`, so source and every tested
  target must stay within one 256-byte page. The tested mailbox satisfies it.
- The caller's piece-to-mask conversion and source selection are excluded.

The 27-byte and 45-byte routines are narrower selected-source helpers, not
smaller full-board scans. Their exact contracts are catalogued in
[the cross-architecture microcomponent matrix](../docs/microcomponent-size-matrix.md).


## 2026-12-30 — terminology clarification for the 8086 probe images

The 68/64/63/61-byte 8086 test images are **register-preloaded DOS COM-format
payloads**, not ordinary functions callable by an application. In the Unicorn
test harness, the entry registers are prepared directly, PSP:0000 contains
the DOS INT 20h termination stub, and the final RET exits to that stub. The
caller-side register setup and compact-board preparation are outside each
payload byte count. The 75-byte profile is the separate COM entry profile
that initializes its own scan registers, although it still expects a board
prepared at the documented mailbox address.

The 27-byte and 45-byte 8086 images use the same test-entry convention:
preloaded registers followed by RET to the DOS termination stub. The 21-byte
Z80 image differs: it is a genuine subroutine in the Z80 harness, with a valid
return address pushed on the stack before execution.
