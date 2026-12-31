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

These interaction prototypes are retained as a separate game-loop
benchmark. The smaller selector experiments are documented separately below
and in [docs/100-byte-target.md](../docs/100-byte-target.md); they are not
complete games. The historical 300-byte human-playable target is preserved
in [docs/300-byte-target.md](../docs/300-byte-target.md).

## Entry-point COM profile: 75 bytes

The smallest self-initializing candidate is `shogi_first_move_compact.asm`,
a 75-byte DOS COM flat image. It initializes DI/CX/DF itself, but receives a
caller-supplied compact 10×13 mailbox. The compact ABI maps Pawn/Lance=1,
Knight=2, Silver=3, Gold=4, Bishop=5, Rook=6, King=7; 80h is empty and 00h
is sentinel. It returns source in DI, destination in BX, status in CF.
It remains a one-step pseudo-legal selector, not a playable Shogi game.

| Candidate | NASM size | Verification | SHA-256 |
|---|---:|---|---|
| `shogi_first_move_compact.asm` | **75 B** | 71 oracle cases; ordinary and `-Ox` identical | `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e` |
| `shogi_first_move_8mask.asm` | 77 B | 71 oracle cases; ordinary and `-Ox` identical | `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c` |

The 75-byte result is verified by [run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703).

## Register-preloaded COM payload profile: 61 bytes

The smallest tested full-board payload, `shogi_first_move_xlat3.asm`, is a register-preloaded DOS COM-format entry image, not a self-initializing COM entry point or a function called by another program. The caller preloads BX=piece-mask table
base, BP=direction-table base, DI=mailbox start, CX=130 and DF=0. DS must
address the mailbox and both tables.

This version uses a deliberately narrow occupancy ABI:
Knight=0, Pawn/Lance=1, Silver=2, Gold=3, Bishop=4, Rook=5, King=6;
`80h` represents either an empty square or any White piece; `FFh` is a
sentinel. It returns DI=target, BX=source and CF=0; no candidate returns CF=1. The test harness preloads the registers and RET exits through the DOS termination stub at PSP:0000.
The test harness preloads the registers; board construction and original-board-to-compact conversion are not included in the 61-byte payload count. The image is executed as a DOS COM-format payload, with RET returning to the DOS termination stub at PSP:0000.

| Candidate | NASM size | Verification | SHA-256 |
|---|---:|---|---|
| `shogi_first_move_xlat3.asm` | **61 B** | 71 oracle cases; ordinary and `-Ox` identical | `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65` |
| `shogi_first_move_xlat2.asm` | 63 B | 71 oracle cases; ordinary and `-Ox` identical | `d5f83ecfdfef74cdbeb8675cfa652108b60e7dbf6d508f2acea1f4710ba3bbb2` |
| `shogi_first_move_xlat.asm` | 64 B | 71 oracle cases; ordinary and `-Ox` identical | `be4a98c3ac351b247e1f5acd98536886efa09c59916019fb603ba5f96ca06a14` |
| `shogi_first_move_preloaded.asm` | 68 B | 71 oracle cases; ordinary and `-Ox` identical | `22a34e44ffb88c46555c0644e6ec03f9bd589a2d27de9a2d5e2a1503e14876b5` |

The 61-byte candidate is verified by [run 52665408568](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568). The first 61-byte draft failed random case 2 because a sign-bit-only target test treated `FFh` sentinel cells as available. The verified version uses exact `80h` equality, preserving the same five-byte test/branch cost while rejecting sentinels. It removes the separate Knight compare by reusing the zero flag set during the source read.

This is a register-preloaded DOS COM-format payload, not a self-initializing entry-point executable or a function returning to an arbitrary application. It does not distinguish empty destinations from captures, does not retain White-piece identities, and still treats sliders as one-step pieces. See [docs/100-byte-target.md](../docs/100-byte-target.md) for the full ABI.

## Smaller selected-source preloaded COM payloads

These payloads are narrower than the 61-byte full-board scanner: the test harness preloads the registers and the caller-side logic has already selected the source square.

| Candidate | NASM size | Contract | SHA-256 |
|---|---:|---|---|
| `shogi_mask_direction_xlat3.asm` | **25 B** | Caller-supplied 8-bit direction mask; CX status; 8-byte direction table; Knight DI bias -10 | `d413cf3ce547a5a1804495528f38f596d4b28e308e39e3a357198be15a6042d2` |
| `shogi_single_source_xlat.asm` | **45 B** | Caller-supplied source square and compact piece class; includes mask and direction tables | `4b75a0d3f224fabe608b504b7d7532a16f37cf1a6ac60207a6e409cf3ac5ddaf` |

Both ordinary and NASM `-Ox` outputs are byte-identical. The new 25-byte
helper passed 89 independent oracle cases; the 45-byte helper retains its
71-case result. The 25-byte helper removes the two Knight-only offsets from
the original ten-byte direction table. It reuses the common `-11` and `-9`
entries with the caller pre-biasing DI by `-10` for a Knight:
`-10 + (-11) = -21` and `-10 + (-9) = -19`. Other pieces use the original
source address. The helper now scans eight direction bits and includes eight
direction bytes. Its strict page-local address contract remains because it
updates only BL when adding a signed vector to DI; source and every candidate
target must stay in the same 256-byte page. The caller still selects the
source and computes the piece's direction mask. Neither this helper nor the
45-byte helper initializes a board, scans for a source, traces slider rays,
handles promotion, hands/drops or king safety.

- 25-byte helper: [GitHub Actions run 52889758949](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52889758949), 89 oracle cases; SHA-256 `d413cf3ce547a5a1804495528f38f596d4b28e308e39e3a357198be15a6042d2`.
- Historical 27-byte helper: [GitHub Actions run 52667698024](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52667698024).
- 45-byte helper: [GitHub Actions run 52666568010](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52666568010).
- Cross-architecture comparison, including the 21-byte Z80 single-source
  routine: [microcomponent size matrix](../docs/microcomponent-size-matrix.md).

## Other component and prototype sizes

| Source | Size | Contract |
|---|---:|---|
| `shogi_movegen.asm` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| `shogi_ram_movegen.asm` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| `shogi_minimal_game.asm` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |

The smallest verified human-playable standard-start terminal baseline
remains the separate 4,144-byte freestanding Linux x86-64 executable described
in `programs/shogi/terminal/README.md`.
