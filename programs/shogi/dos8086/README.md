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

## Active sub-76-byte component track

The best verified candidate is `shogi_first_move_8mask_v2.asm`: a 76-byte DOS
COM component using one-byte masks for the eight adjacent directions and a
separate two-bit mask for the two Knight jumps. The piece-code comparison is
performed in AL before `CBW`; `CBW`, `XCHG` and `MOV` preserve the compare
flags, so the conditional branch can be placed after the table read. This
uses a 2-byte `cmp al,3` instead of the 3-byte `cmp si,3`. The component
returns a Black-side one-step pseudo-legal candidate in DI/BX with status in
CF. It omits board setup, input/output, slider rays, promotion, drops, king
safety and game management.

| Candidate | NASM size | Verification | SHA-256 |
|---|---:|---|---|
| `shogi_first_move_8mask_v2.asm` | **76 B** | 71 oracle cases; ordinary and `-Ox` identical | `a98d1210ec2bcc0381a9c4d763d5e8e949a4a41d997c9153d3eecc40d509b020` |
| `shogi_first_move_8mask.asm` | 77 B | 71 oracle cases; ordinary and `-Ox` identical | `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c` |
| `shogi_first_move_di.asm` | 79 B | 71 oracle cases; ordinary and `-Ox` identical | `71ebf94b484ab62dfc0accaba61c46116c86a6b21a057678bf1aa2f2455c1c6b` |
| `shogi_first_move_di.asm` (before memory TEST) | 80 B | 71 oracle cases; ordinary and `-Ox` identical | `804651fc0a7db154590bcde186a80a270cf0721748f8815e7a0f49bb7acc9381` |
| `shogi_first_move_mask.asm` | 81 B | 71 oracle cases; ordinary and `-Ox` identical | `5c9bf7d5eedaa75e0fdb8eeafc66ee7f98fcfddf10239a1adae613bad24fc9eb` |
| `shogi_first_move_90.asm` | 91 B | 71 oracle cases; ordinary and `-Ox` identical | `1a41730230e8d468202c95e955e46534345e082f3c0d59979b88af8f129b984f` |
| `shogi_first_move_100.asm` | 96 B | 71 oracle cases; ordinary and `-Ox` identical | `a2d93d9c7171da380d9381d1d81227da54d27e2c36729586aa192ea0b79f64` |
| `shogi_ram_movegen.asm` | 145 B | 69 independent board cases | `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8` |

The 76-byte result is verified by [GitHub Actions run 52660454967](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52660454967).
Both assembled variants passed the independent oracle. This is a component
measurement, not a complete Shogi program. The next target is 75 bytes or less.
Exact input layout, guard bytes and return ABI are specified in
[docs/100-byte-target.md](../docs/100-byte-target.md).

## Other component and prototype sizes

| Source | Size | Contract |
|---|---:|---|
| `shogi_movegen.asm` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| `shogi_ram_movegen.asm` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| `shogi_minimal_game.asm` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |

The smallest verified human-playable standard-rule-oriented terminal baseline
remains the separate 4,816-byte freestanding Linux x86-64 executable described
in `programs/shogi/terminal/README.md`.
