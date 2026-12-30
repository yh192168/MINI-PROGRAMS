# DOS COM Shogi experiments

These 8086 flat-binary candidates are deliberately reduced Shogi-like
interaction experiments. Their byte counts are meaningful only together with
the exact input checks and game rules implemented by each file.

## Smallest candidate: 288 bytes

- Source: `shogi_tiny_game_v4.asm`
- Format: DOS COM, 8086
- Assembler: NASM 3.01
- Build: `nasm -f bin programs/shogi/dos8086/shogi_tiny_game_v4.asm -o shogi-tiny-game-v4.com`
- Size: **288 bytes** (`-Ox` produces the same size)
- SHA-256: `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73`
- Verification: [GitHub Actions run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001)

v4 uses compact file-row coordinates and an occupancy-bit test. Its human move
input is trusted: it does not reject empty source squares, wrong-side pieces,
or friendly-occupied destinations.

## Tested same-size alternative: v84 (276 bytes)

v84 changes how the computer's two output coordinates are passed through
the AAM conversion loop. It exchanges AL with DL before the loop, removes
the in-loop MOV AL,DL, and uses XCHG AL,DH to load the second coordinate.
The output order remains unchanged and the full v83 movement/output suite
passes for both builds.

This is **not** a size reduction: 8086 byte-register XCHG encodings take
two bytes, the same size as the removed MOV. The setup exchange offsets
the one deleted instruction. Default and -Ox are byte-identical at 276 B.
SHA-256: `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255`.
[CI run 52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406).

## Tested same-size alternative: v84 (276 bytes)

v84 exchanges AL with DL before the AAM output loop, removes MOV AL,DL
from the loop, and uses XCHG AL,DH to load the second coordinate after
printing the first. The displayed move remains in source-then-destination
order and the complete v83 regression suite passes for both builds.

This does not reduce the executable: 8086 byte-register XCHG takes two
bytes, the same length as the removed MOV. Default and -Ox are identical
at 276 B. SHA-256: `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255`.
[CI run 52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406).

## Smallest verified reduced-rule interaction profile: v83 (276 bytes)

- Source: shogi_minimal_game_v83.asm
- Format: DOS COM, strict 8086
- Assembler: NASM 3.01
- Size: **276 bytes**
- SHA-256: `99b007804fe5764ca0eaa250970ed707aa3319cd0d3df71870395306b962d7ad`
- Verification: [GitHub Actions run 52657882980](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52657882980)

v83 moves the board scan cursor to DI and stores the parsed target coordinate
pair in BP. The parser loads the pair with MOV BP,[DI-2]; the generator
then initializes DI to the mailbox base. The scan reads a square with
MOV AL,[DI], and source-piece classification and board updates use [DI]
rather than [BP].

On 8086, the BP-based zero-displacement memory form requires an explicit
displacement byte, whereas the DI-based form does not. The source read,
XOR ownership test, and both XCHG instructions are therefore shorter.
The candidate pair is compared against BP as a register rather than the
prior memory operand. The scan cursor still advances at the overflow-tested
boundary, and the move generator preserves OF for its shared success/failure
return.

NASM 3.01 default and -Ox produce byte-identical 276-byte files.
SHA-256: `99b007804fe5764ca0eaa250970ed707aa3319cd0d3df71870395306b962d7ad`.
GitHub Actions [run 52657882980](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52657882980)
passed exact-size checks, byte comparison, initial board validation,
pawn/bishop/rook movement and capture blockers, long Lance movement,
invalid-move retry, CPU no-move termination, CX/CH register invariants,
and consumed-code input-buffer lifetime checks for both binaries.

**Runtime memory requirement:** v83 retains the page-aligned scan window
introduced in v63. The DOS COM data segment must provide writable offsets
through 7FFFh (at least 32 KiB from the PSP segment base), including
7F00h–7FFFh.

v82 is the preceding 278-byte accepted candidate; v79 is 281 B; v80 is a
same-size alternative; v76 is 282 B; v75 is 283 B; v74 is 284 B.

This remains a reduced-rule movement prototype, not standard Shogi.
Captures are discarded rather than added to hands; promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication and repetition are absent.

## Preceding accepted candidate: v82 (278 bytes)

v82 combines the two repeated coordinate conversion sequences into one
CX=2 loop, reducing the executable by three bytes from v79. Its default
and -Ox builds are byte-identical at 278 B and passed the full test suite,
including an assertion that the first move-generator entry sees CX=0000h.
SHA-256: 9de4ee8ddfbe65a6f9ec5c5cc231d34db967bf13c884e6d1f6f71df05d076722.
[CI run 52656117259](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52656117259).

## Preceding accepted candidate: v79 (281 bytes)

- Source: `shogi_minimal_game_v79.asm`
- Format: DOS COM, strict 8086
- Assembler: NASM 3.01
- Size: **281 bytes**
- SHA-256: `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06`
- Verification: [GitHub Actions run 52651756503](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52651756503)

v79 removes the unsuccessful-scan RET immediately before `.found`. The
final `INC BP` from `7FFFh` to `8000h` sets OF=1 for a failed scan;
successful candidate paths arrive with OF=0. Instead of returning at two
separate RET instructions, the failed scan now falls through to the same
`.found: RET` instruction as a successful scan. RET preserves OF, so the
existing caller `JO` branches retain their exact meaning. One byte is saved.

The full v79 test suite covers all initial squares and padding, human and
CPU movement, pawn/bishop/rook captures and blockers, Lance long capture
and blocked ray, invalid-move retry, CPU no-move termination through the
shared return, bounded input, CX/CH register assumptions, and the input
buffer's consumed-code lifetime.

NASM 3.01 default and `-Ox` produce byte-identical 281-byte files.
SHA-256: `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06`.
GitHub Actions [run 52651756503](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52651756503)
passed exact-size checks, byte comparison, and all v79 tests for both builds.

### NASM optimization-level comparison

The same v79 source was assembled with NASM 3.01 default, `-O0`, `-O1`,
`-O2`, and `-Ox`. Measured sizes were 281 B, 282 B, 324 B, 281 B,
and 281 B respectively. All five binaries passed the complete v79
interaction suite. `-O2` and `-Ox` are byte-identical to the default
281-byte image; neither produced a smaller executable.

[GitHub Actions run 52653921807](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52653921807)
contains the exact size/hash output and successful tests for all five builds.

**Runtime memory requirement:** v79 retains the page-aligned scan window
from v63. The DOS COM data segment must provide writable offsets through
`7FFFh` (at least 32 KiB from the PSP segment base), including
`7F00h–7FFFh`.

v82 is 278 B; v76 is 282 B; v75 is 283 B; v74 is 284 B; v73 is 286 B;
v72 is 287 B; v71 is 289 B; v69/v70 are 290 B;
v68 is 293 B; v66 is 295 B; v65 is 303 B; v63 is 305 B; v61/v60 are
309 B; v59 is 311 B; v58 is 315 B.

This remains a reduced-rule movement prototype, not standard Shogi.
Captures are discarded rather than added to hands; promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication and repetition are absent. The 288-byte v4 listed above has a
different, trusted-input scope and is not the same input-checked interaction
profile.

## No-gain alternative: v80 (281 bytes)

v80 replaces the sentinel/empty checks with `INC AL / JZ` and
`CMP AL,1 / JE`. FFh becomes zero (sentinel), empty 00h becomes one, and
occupied-piece sign classification remains unchanged because live codes
and their complements stay on their respective sides of the sign boundary.
It adds explicit own-piece-blocker and sentinel-edge regressions.

The code is **281 B**, not smaller than v79: 8086 encodes `CMP AL,imm8`
in two bytes, so the substitution is a same-size alternative.
Default and `-Ox` are byte-identical.
SHA-256: `ab80c197aedf4ca4a2858f41f2a7f915821d6426d6a056879e0d2203b4495c9e`.
[CI run 52652261569](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52652261569)
passed the complete v80 suite for both builds. v79 remains the smallest
accepted candidate.

## Preceding accepted profile: v75 (283 bytes)

v75 removes the standalone one-byte DOS input-buffer maximum field by
reusing the executed `ADD AX,0F6EDh` opcode `05h`. The buffer's maximum
length is five, and the six bytes DOS writes after it are all startup
instructions already executed before the first input call. The harness
proves that control never re-enters the overwritten bytes.
Default and `-Ox` are byte-identical; SHA-256:
`5671b0aa6476af97cd8e3a0c16172885682e51555247118ba2262ca5ab0ef5df`.
[CI run 52517599311](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52517599311)
passed after the v75 hash was pinned.

## Preceding accepted profile: v74 (284 bytes)

v74 stores Pawn as the `76h,00h` suffix of Silver and Lance as the
`F6h,00h` suffix of Rook. Gold continues to use the suffix of King.
It moves the input maximum byte to the final byte of the COM image.
The default and `-Ox` output sizes are both 284 B and byte-identical.
SHA-256: `5213736809540c5c0129d019eb66077b7daa3b5ee5921b12759bbb35f89b2bf8`.
[CI run 52515645720](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52515645720)
passed after v74's hash was pinned in the workflow.

## Preceding accepted profile: v73 (286 bytes)

v73 reorders the Rook's vector table so that its final `F6h,00h` bytes
also serve as the Lance list. It also moves the DOS buffered-input
maximum-length byte to the final byte of the COM image, allowing the input
buffer data to extend beyond the image without overwriting the direction
table. NASM default and `-Ox` both produced 286-byte identical files.
SHA-256: `4673d70d3414172cf83570ba9dc8a75f773e67cc867596ab8739c5fd7d1ea284`.
The full v73 test suite passed in [CI run 52515120883](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52515120883).

## Preceding accepted profile: v72 (287 bytes)

v72 removed the two-byte `XOR CH,CH` from the move generator under the DOS
register-preservation contract. The harness verifies CX across every AH=0Ah
call and checks CH=0 at every generator entry. Its 287-byte builds passed
[CI run 52506780158](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52506780158).

## No-gain alternative: v70 (290 bytes)

v70 substitutes `INC AL / JZ / DEC AL / JZ` for the existing FFh-sentinel
and zero-square checks. It preserves the four board-byte cases and passes
the complete v69 test matrix plus explicit own-piece blocker and
sentinel-destination tests. It does **not** reduce the executable: on 8086,
byte-register INC and DEC each encode in two bytes, the same size as the
replaced CMP and TEST instructions. Default and `-Ox` builds are identical
at 290 B; SHA-256 `094efe35763adbc35bd6e8f62eb92c3d377fc241c3f7d18ad0c83a778e27c3a6`.

[GitHub Actions run 52504074208](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52504074208)
passed the tests for both builds. v70 is a verified alternative, not a new
minimum; the accepted smallest candidate remains v69 at 290 B.

## Rejected size-only experiment: v67 (294 bytes)

v67 removes the CPU-side `TEST DH,DH / JNZ .found` check and instead points
the requested-coordinate comparison at a fixed `FFFFh` pair. That is not a
wildcard: no ordinary source/destination candidate matches the fixed pair.
The human move is applied, but the computer then finds no matching move and
terminates without a reply. The expected-failure regression compares v66
against v67 on the same input and reproduces the missing CPU reply in both
default and `-Ox` binaries.

[GitHub Actions run 52498618084](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52498618084)
passes this rejection regression while retaining v67 only as a failed
experiment. Its 294-byte file size is excluded from the valid minimum.

## Rejected size-only experiment: v64 (304 bytes)

v64 assembles to 304 B, but it is **not a valid release candidate**. Its
`MOV CL,1 / ADC CL,8` sequence produces a ray count of nine for one-step
directions, rather than one. This permits an illegal long king move:
the 5i-to-5a test is rejected by v63 but accepted by v64. The failure is
reproduced by [CI run 52314455631](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52314455631)
for both default and `-Ox` builds.

The 304-byte size must not be compared as a valid Shogi game. The accepted
minimum remains v63 at 305 B, subject to its documented 32-KiB DOS
segment-memory precondition.

## Best verified input-checked candidates

| Source | Size | Verified input checks | SHA-256 |
|---|---:|---|---|
| `shogi_tiny_game_v8.asm` | **289 B** | Rejects empty source squares | `618dea5239cdc89bbead4641e5838cf6b0e312ba0d00bdd97bde4b82afe94605` |
| `shogi_tiny_game_v11.asm` | **299 B** | Rejects empty source squares and human attempts to move an opponent-side piece | `885e15f1d7fac523325f4731fd1da91a78903257a5eb8fceb3238be0bb53224d` |
| `shogi_tiny_game_v10.asm` | 300 B | Same checks as v11, using a DI mode flag | `1a166bbaddafed0b8959ed824cbd8595a6d4d02d81bd425125351de6cbf3acc9` |
| `shogi_tiny_game_v9.asm` | 303 B | Rejects empty sources and friendly-occupied destinations | `025b2de6a589b8e43256c2d2b30b73e36b224698fd4f7da18b7ac1f678a38515` |
| `shogi_tiny_game_v13.asm` | 307 B | Rejects empty sources, opponent-side human sources, and friendly-occupied destinations | `8d56b571cdc086fbee1039faf25dd413d8044e9e0df4a69b983d3de260d1e28a` |
| `shogi_tiny_game_v12.asm` | 314 B | Same checks as v13, using a DI mode flag | `e7183820efeb514a6c3b4ce66c4a55472742d15cdda02c0c460618d85bf5bfc8` |

For every candidate listed above, NASM 3.01's ordinary build and `-Ox`
build produced the same byte count and identical SHA-256. All interaction
tests passed in CI run 52043824001.

The v13 tests deliberately try three inputs before two valid human turns:
an opponent-side piece as the human source, a friendly-occupied destination,
and an empty source. The test confirms that none of those changes the board,
then checks two deterministic computer replies and both sides' resulting board
updates. v13 is 7 bytes smaller than v12 because the source-side colour mode is
kept in AH and reused by the shared move-application routine.

## Measured history

| Source | Size | Change / verified scope |
|---|---:|---|
| `shogi_tiny_game.asm` | 299 B | First trusted-input interaction prototype |
| `shogi_tiny_game_v2.asm` | 295 B | Initialization falls through from the entry point |
| `shogi_tiny_game_v3.asm` | 293 B | LEA-based direction address calculation |
| `shogi_tiny_game_v4.asm` | **288 B** | File-row coordinates and compact occupancy test |
| `shogi_tiny_game_v5.asm` | 292 B | Rejects empty source squares |
| `shogi_tiny_game_v6.asm` | 292 B | Register-reuse experiment; no size gain over v5 |
| `shogi_tiny_game_v7.asm` | 292 B | Direct-memory board scan; no size gain over v6 |
| `shogi_tiny_game_v8.asm` | **289 B** | Shorter AAD coordinate parser; still rejects empty sources |
| `shogi_tiny_game_v9.asm` | 303 B | Adds friendly-destination rejection |
| `shogi_tiny_game_v10.asm` | 300 B | Adds source-side ownership rejection |
| `shogi_tiny_game_v11.asm` | **299 B** | Same source-side check as v10 with AH-based mode |
| `shogi_tiny_game_v12.asm` | 314 B | Combines empty-source, side and destination checks |
| `shogi_tiny_game_v13.asm` | 307 B | Same combined checks with AH-held colour/source value |

## Remaining rule limitations

Even v13 is **not standard Shogi**. These COM prototypes do not implement
standard movement geometry validation, sliding move ranges, promotion,
mandatory promotion, captured-piece demotion, hands, drops, nifu, dead-rank
restrictions, king safety, check evasion, uchifuzume, checkmate or repetition.
The computer returns a deterministic one-step pseudo-legal reply; it does not
search for a winning move. Captures are discarded.

These interaction prototypes are retained as a separate playable-loop
benchmark. They are not the active 100-byte track. The active target is a
caller-board move-selector component described in
[docs/100-byte-target.md](../docs/100-byte-target.md); it is not a complete
game. The historical 300-byte human-playable target is preserved in
[docs/300-byte-target.md](../docs/300-byte-target.md).

## Active 100-byte component track

The new files `shogi_first_move_100.asm` and `shogi_first_move_90.asm` explore
a component that receives a caller-supplied 10×13 mailbox and returns one
Black-side one-step move candidate. It omits board initialization, input/output,
sliding rays, promotion, drops, king safety and game management.

| Candidate | NASM size | Current status |
|---|---:|---|
| `shogi_first_move_100.asm` | 95 B | Assembles; an earlier GitHub Actions oracle run reported a randomized-board mismatch. The candidate is not accepted yet. |
| `shogi_first_move_90.asm` | Awaiting CI | Register-return variant (BP/BX/CF); same oracle suite added. |
| `shogi_ram_movegen.asm` | 145 B | Previous verified generalized-input move-list component. |

The 95-byte result is only a size measurement, not a verified result. The
current 100-byte target is not achieved until the machine code passes the
independent move oracle. Exact input layout, guard bytes and return ABI are
specified in [docs/100-byte-target.md](../docs/100-byte-target.md).

## Other component and prototype sizes

| Source | Size | Contract |
|---|---:|---|
| `shogi_movegen.asm` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| `shogi_ram_movegen.asm` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| `shogi_minimal_game_v2.asm` | 488 B | One-pass generator experiment; verified but larger than baseline |
| `shogi_minimal_game.asm` | 486 B | Reduced-rule movement-geometry baseline; no board display |
| `shogi_minimal_game_v3.asm` | **475 B** | Smaller coordinate parser; movement geometry; no board display |
| `shogi_minimal_game_display.asm` | **583 B** | v3 with 9×9 ASCII board, file/rank labels and side-coded pieces |

The 475-byte v3 and 583-byte display variant both passed the DOS COM interaction
tests in [CI run 52087554978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52087554978).
Their hashes, exact build profiles, and rule limitations are in
[the DOS Shogi development log](DEVELOPMENT-LOG.md).

All 288–583-byte Shogi COM interaction candidates are reduced-rule prototypes,
not complete standard Shogi. They do not implement the full promotion, hand/drop,
king-safety, pawn-drop-mate, checkmate, and repetition rules. The 475-byte build
has no board output; the 583-byte build adds plain ASCII board output but keeps
the same rule omissions.

The smallest verified human-playable standard-rule-oriented terminal baseline
remains the separate 4,144-byte freestanding Linux x86-64 executable described
in `programs/shogi/terminal/README.md`.


## Earlier 406-byte interaction milestone (v13–v22)

| Source | Size | Change |
|---|---:|---|
| `shogi_minimal_game_v13.asm` | 439 B | 8-bit mailbox direction stepping |
| `shogi_minimal_game_v14.asm` | 436 B | One XCHG reads and clears the source square |
| `shogi_minimal_game_v15.asm` | 435 B | Sequential input-coordinate stores |
| `shogi_minimal_game_v16.asm` | 429 B | Shared coordinate formatter emits both characters |
| `shogi_minimal_game_v17.asm` | 429 B | Byte row counter; no net size change |
| `shogi_minimal_game_v18.asm` | 425 B | Coordinate base-offset arithmetic folded into AAD/AAM |
| `shogi_minimal_game_v19.asm` | 415 B | One-character prompt, no prompt string |
| `shogi_minimal_game_v20.asm` | 411 B | Direct DS:BX mailbox addressing |
| `shogi_minimal_game_v21.asm` | 411 B | LEA-to-ADD experiment; no net size change |
| `shogi_minimal_game_v22.asm` | **406 B** | DI register replaces the CPU-mode memory sentinel |

v13–v22 were built with NASM 3.01 using the default settings and `-Ox`.
Both output variants were equal in size and passed the same DOS interaction
suite in [CI run 52094921752](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52094921752).
The v13+ test path also checks mailbox bounds and edge-file moves.

The smallest result in this earlier v13–v22 series was v22 at **406 B**, SHA-256
`51a05d303106326cd8cbb58db00692d8351ae7973b8f7964a8469567e175e43e`.
The 406-byte file is the complete measured COM image; no self-extractor,
compressed payload, extra executable header, GUI, or external game engine is
included. It still uses DOS console/keyboard services at runtime.


## Current smallest interaction executable: v54 at 319 bytes

| Source | Size | Change |
|---|---:|---|
| `shogi_minimal_game_v40.asm` | 350 B | Direction-table base loaded directly into SI |
| `shogi_minimal_game_v41.asm` | 345 B | Reuses BP/BX source/destination pointers during board update |
| `shogi_minimal_game_v42.asm` | 344 B | Removes unnecessary preservation of the human move coordinates |
| `shogi_minimal_game_v45.asm` | 340 B | Mirrors mailbox columns to shorten input and output file-coordinate conversion |
| `shogi_minimal_game_v46.asm` | 336 B | Combines both coordinate-byte adjustments into 16-bit immediate arithmetic |
| `shogi_minimal_game_v48.asm` | 332 B | Copies both back ranks in one shared pass, generating the upper-side flags on the fly |
| `shogi_minimal_game_v49.asm` | 331 B | Copies both pawn ranks in one shared pass using AL/AH |
| `shogi_minimal_game_v50.asm` | 325 B | Uses post-STOSB DI offsets to write paired rows without a second pointer register |
| `shogi_minimal_game_v51.asm` | 325 B | Rejected: shorter quit comparison did not reduce the image and weakened input matching |
| `shogi_minimal_game_v52.asm` | 324 B | Inlines the short coordinate parser and board-update helper; retains the direction-table zero sentinel |
| `shogi_minimal_game_v53.asm` | 323 B | Removes a redundant `CLC`; both successful branches already clear carry |
| `shogi_minimal_game_v54.asm` | **319 B** | Inlines the one-use output routine, removing its `CALL` and `RET` |

v45 keeps standard USI file/rank coordinates at the interface. Its internal
mailbox columns run in the opposite direction from the earlier versions.
Because Shogi's movement vectors are horizontally symmetric, the movement
table is unchanged; the rook and bishop starting squares are exchanged in the
initialization to preserve their correct USI locations.

NASM 3.01 default and `-Ox` builds of v45 are both 340 B and byte-identical.
SHA-256:
`2951411f4a5632d1b5a4cb1f7fd44533df30342f10ac11cef1e3e74cc5af7307`.
GitHub Actions [run 52254394284](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52254394284)
passed the assembly, size assertions, mirrored rook/bishop placement checks,
and a bishop diagonal-move regression test.

v46 uses `SUB AX,0x5F31` and `ADD AX,0x5F31` to combine the two coordinate
byte adjustments into one 16-bit operation at each conversion site. NASM 3.01
default and `-Ox` both produce **336 B**, byte-identically. SHA-256:
`967579b796b0c072517abbd0a06bdb48a3bb3ceeff26ae1440582b2453922086`.
GitHub Actions [run 52255035673](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52255035673)
passed the full assembly and interaction matrix, including coordinate,
initial bishop/rook placement, bishop movement, and mailbox-boundary tests.
The v46 image is 4 B smaller than v45 and 8 B smaller than v42.

v48 merges the two back-rank initialization passes: it copies the lower-side
rank from the shared table and writes the upper-side version with its side
bits set in the same loop. This saves another 4 B. NASM 3.01 default and
`-Ox` both produce **332 B**, byte-identically. SHA-256:
`35867b952b592093f33ccb6db8a93c66e086652d85a13aa29ccbecb6d1024485`.
GitHub Actions [run 52256556805](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52256556805)
passed the assembly, size checks, and full mirrored-file interaction tests.
v48 is 12 B smaller than v42.

v49 combines both pawn-row fills into one pass. It holds the lower-side pawn
byte in AL and the upper-side pawn byte in AH, writing the two rows through
STOSB and [BX]. The default and `-Ox` builds are byte-identical at **331 B**.
SHA-256: `1f3881b69e674a9f80f05838f203b2a22d047bd7151613bbe40517153a3f8ad4`.
See [CI run 52257129606](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52257129606).

v50 removes the BX pointer from both paired-row loops. After STOSB advances
DI, `[DI-81]` addresses the corresponding upper-side back-rank square and
`[DI-41]` addresses the upper-side pawn square. This saves 6 B over v49.
NASM 3.01 default and `-Ox` both produce **325 B**, byte-identically.
SHA-256: `0c7f67a3b165447db7d9b03c9bad1dcca784732a1e3d37de0eb1c5b233c75ce4`.
[CI run 52257518527](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52257518527)
passed all v48–v50 interaction tests. The CI workflow now pins the exact
v50 size and hash.

### v51: no size reduction; rejected

v51 changed the quit comparison from the exact buffered-input word
`0x7101` (one-character `q`) to a comparison of the first character only.
NASM 3.01 emitted **325 B** in both default and `-Ox` modes, identical in size
to v50. It also accepted any input beginning with `q`, not just the documented
single-character quit command, so it was not a behavior-preserving optimization.
The CI now pins its 325-byte size and hash as a rejected experiment.

### v52: inline short one-use helpers; verified at 324 bytes

v52 removes the two calls to the short coordinate parser and the two calls to
the short board-update helper, placing their instruction bodies at the call
sites. This removes the residual call/return overhead while keeping the
existing coordinate representation, move generator, exact quit comparison,
and output path.

The direction lookup has an intentional zero byte immediately before the
`directions` label. The move generator starts at `directions-1` and uses that
entry as the zero-offset piece-kind lookup. An early v52 draft omitted it;
the independent emulator caught a ray leaving the 10x13 mailbox. The sentinel
was restored before measuring and accepting the candidate.

- v52 size: **324 B** under NASM 3.01 default and `-Ox`.
- The two outputs are byte-identical.
- SHA-256: `8ca9a1553d94ce197750d33c9af972bd711db9bdfa2e28e412dcef60347c331b`.
- CI [run 52284274643](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52284274643)
  passed both builds and the dedicated interaction test for v50, v52, and
  v52-`-Ox`. The test checks two human pawn moves, two computer replies,
  invalid pawn movement, quit handling, edge-file moves, and mailbox sentinels.

v52 is **1 B smaller** than v50. It remains a reduced-rule geometry prototype,
not standard Shogi: it does not implement captures into hands, promotion,
drops, nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate,
checkmate adjudication, or repetition.

### v53: remove a redundant carry-clear instruction; 323 bytes

v53 removes `CLC` at the common successful return from the move generator.
Both branches to `.found` already guarantee CF=0:

- The computer-side branch follows `TEST DH,DH`; TEST clears CF.
- The human-side branch follows `CMP AX,[DI-2]` and is taken on equality;
  equality means CF=0.

The intervening `POP CX` and `RET` do not modify flags. Therefore the
explicit `CLC` is redundant on both control-flow paths.

- v53 size: **323 B** in NASM 3.01 default and `-Ox`.
- Both outputs are byte-identical.
- SHA-256: `4b84c89799457263b5a396f85ae8d9391ce52b660ba9cf31457cea48ede30f84`.
- CI [run 52285424723](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52285424723)
  passed the default and `-Ox` builds and the same independent interaction
  tests used for v50/v52.

### v54: inline the one-use output routine; 319 bytes

The output routine `print_move` had only one call site. Its body formats the
source and destination coordinates by calling the shared `format_square`
routine twice, then writes CR/LF using DOS teletype output. Inlining the body
at the only call site removes the three-byte near `CALL` and the one-byte
`RET`; the two calls to `format_square` remain shared because that routine
is used twice.

- v54 size: **319 B** in NASM 3.01 default and `-Ox`.
- Both outputs are byte-identical.
- SHA-256: `e96f848373bf7d29ce54ecc33add2919b7cb6d02741f3f59c23f4283424e25c9`.
- CI [run 52285424723](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52285424723)
  passed the emulator interaction tests for v50, v52, v53, and v54 in both
  default and `-Ox` builds.

v54 is 6 B smaller than v50 and 5 B smaller than v52. This is a
reduced-rule geometry prototype, not standard Shogi: captures are discarded
rather than added to hands; promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, and
repetition are absent.

The 335-byte v47 experiment remains rejected because it removed a CPU-selection
branch needed for computer replies; it stays outside the active CI matrix.

The 335-byte v47 size-only experiment is retained as a rejected source file:
it removed a branch required for CPU move selection and failed the interaction
oracle. It is excluded from the active CI matrix.

The 335-byte v47 experiment is retained as a rejected source file only. It
removed a branch needed for CPU move selection and failed the interaction
oracle; it is excluded from the active CI matrix. See the development log.
The earlier v22 406-byte candidate remains documented above as a historical
result from a different optimization series.

### Self-extracting experiment: measured and rejected

The six-entry byte-pair self-extractor remains in the repository as a
measurement experiment. Its full COM image was 484 B, 26 B larger than the
458-byte v6 direct executable. It is not used in v13–v22 and is not part of the
current optimization path.

### Rule limitations

All 288–583-byte and 336-/340-/406-byte DOS COM interaction candidates in this folder
are reduced-rule prototypes, not complete standard Shogi. They discard
captured pieces and do not implement promotion, hands/drops, nifu, dead-rank
restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication,
or repetition. The 319-byte v54, 323-byte v53, 324-byte v52, 325-byte v50, 331-byte v49, 332-byte v48, 336-byte v46, 340-byte v45, and 406-byte v22 validate movement geometry and sliding rays,
but it must not be presented as a standard-rule Shogi game.

The separate 4,144-byte freestanding Linux x86-64 terminal executable remains
the more complete standard-start human-vs-computer profile; its rule coverage
is not equivalent to the DOS COM prototype.
