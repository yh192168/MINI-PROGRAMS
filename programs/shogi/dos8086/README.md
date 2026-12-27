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


## Smallest current interaction executable

| Source | Size | Change |
|---|---:|---|
| `shogi_minimal_game_v3.asm` | 475 B | Compact coordinate conversion |
| `shogi_minimal_game_v4.asm` | 469 B | One packed 16-bit source/destination comparison |
| `shogi_minimal_game_v5.asm` | 465 B | One word write for the CPU move |
| `shogi_minimal_game_v6.asm` | **458 B** | Removes the output buffer; writes move characters directly |
| `shogi_minimal_game_sfx_loader.asm` + generated data | 484 B | Self-extracting BPE experiment; verified but 26 B larger |

v4–v6 default and `-Ox` builds pass the same interaction test. The v6 hash,
build details and results are in the [development log](DEVELOPMENT-LOG.md).

### Self-extracting experiment: measured, not selected

The self-extracting package uses a six-entry one-level byte-pair dictionary.
The stream is 425 B and the dictionary is 12 B; the 8086 loader and expander
bring the complete COM image to 484 B. The loader expands the payload at
offset 2000h, then transfers control to it. CI checks that the expanded image
matches the 458-byte v6 payload exactly and then runs the game interaction
test. The 484-byte result is 26 B larger than running v6 directly, so it is
kept only as an experiment.

The smallest accepted DOS COM interaction candidate is v6 at **458 B**.
It remains a reduced-rule Shogi-like prototype, not a complete standard-Shogi
implementation.
