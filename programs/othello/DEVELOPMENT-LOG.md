# Othello minimum-size development log

## Verified size history

| Candidate | Bytes | Contract / result |
|---|---:|---|
| Initial Linux ASCII protocol | 1,000 | Text board and side in; move/PASS/END out |
| First Linux binary protocol | 776 | Explicitly assembled two 64-bit input values |
| Linux direct-read + compact ELF | 520 | ELF section-header table removed; 737 positions passed; previous baseline |
| Linux compiler-minimized ELF | 481 | `-Oz -flto -fno-jump-tables`; 737 positions passed; no undefined symbols; previous best |
| DOS COM v1 | 124 | Full move/PASS/END result; 737 positions + 19 ray cases |
| DOS COM v2 | **115** | Full move/PASS/END result; 737 positions + 19 ray cases |
| DOS COM v3 | 83 | Move or NO_MOVE only; 737 + 19 |
| DOS COM v4 | 85 | Nested loop and RET path; valid but worse than v3 |
| DOS COM v5 | 83 | Alternative signed-cell representation; 737 + 19 |
| DOS COM v6 | 82 | Mailbox offset result; 711 game positions + 19 |
| DOS COM v7 | 71 | Linear 100-cell mailbox scan; 711 + 19 |
| DOS COM v8 | 70 | End-of-scan pointer used as NO_MOVE; 711 + 19 |
| DOS COM v9 | 69 | Counted direction loop; 711 + 19 |
| DOS COM v10 | **67** | Sign-flag cell classification; 711 + 19 |

### Linux ELF, 520 bytes

- SHA-256: `3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927`
- GitHub Actions: `51854245948`.
- Directly loading the two 64-bit bitboards replaced byte-by-byte reconstruction.
- The linker emits one loadable segment. `minimize_elf.py` removes the non-loadable section-header table and clears its ELF header references. The ELF and program headers remain.
- Before section metadata removal: 736 bytes. After removal: 520 bytes.
- Independent differential test after minimization: 737 positions passed.
- Contract: Linux x86-64 static ELF; 16-byte binary position input; one-byte move/PASS/END output. It is a position selector, not a complete match engine.

### Failed Linux experiment: fully unrolled direction kernel

- Source retained as `tiny/linux_binary_unrolled.c`.
- Expanding all eight directions in C to remove the direction loop caused SIGSEGV under the independent differential test.
- It was removed from the active Makefile test gate and kept as a failed experiment.

### DOS COM v1, 124 bytes — full result

- Source: `dos8086/othello_movegen.asm`.
- SHA-256: `569c275d0984f65dd4a43859bac8efcc016de808ef10b207c5790f734135a737`.
- Actions run `51854350413`.
- NASM 3.01 default and `-Ox` produced identical 124-byte files.
- Unicorn 16-bit emulation passed 737 deterministic game positions and 19 directional-ray cases.
- Contract: normalized 10×10 sentinel mailbox at DS:1000h; empty=0, own=1, opponent=2, border=0x0F; output 0–63 move, 64 PASS, 65 END.

### DOS COM v2, 115 bytes — smallest full-result profile

- Source: `dos8086/othello_movegen_v2.asm`.
- SHA-256: `ba39e2d4e18273f5c1636c7cd041c31c187652371fcb255972bf6891d9188af7`.
- Actions run `51854589257`.
- NASM default and `-Ox` produced identical 115-byte files.
- Passed 737 game positions and 19 ray cases.
- Uses carry flag for found/no-move and stores side/opponent bytes together.
- Retains the v1 full-result interface.

### DOS COM v3–v5, narrowed one-move selector

- v3: 83 bytes; SHA-256 `18f274f2cc6a0a1416f60f9e593d19678107628484f4a680008f85686efbf287`.
- v4: 85 bytes; SHA-256 `6611783b4bf1b392881b7e5a911c60e800e6f78a5bd0227f28fc3a6ded8fa170`. The nested row/column scan plus RET exit was 2 bytes larger than v3.
- v5: 83 bytes; SHA-256 `da4bcfa7b9960f85f01000fa68b39539165dcb5dbbc162a0be562fb9a24fdd81`. Signed tags made sign tests possible but did not beat v3.
- Contract: 0–63 legal square, 64 NO_MOVE; no PASS/END distinction.
- All three passed 737 seeded game-position checks and 19 targeted ray cases.

### DOS COM v6–v10, mailbox-offset selector

These candidates use an output contract that trades result information for fewer bytes. A legal move is returned as its mailbox offset (11–88); the no-move marker is a value outside the board. The caller is responsible for PASS/END handling.

| Revision | Bytes | SHA-256 | Main change |
|---|---:|---|---|
| v6 | 82 | `6b59a68c007be606c8c923272d09ebf11995e76af4f3c2ca3579ef33bcca4bf0` | Mailbox offset result |
| v7 | 71 | `b954a9be92df865e3b7f15ee3397d45823952fb447cd59e9b276d792923ff03c` | Linear 100-byte mailbox scan |
| v8 | 70 | `df827e34876bbea6fd6d7a23689dccac271706951c646bd36dac9a5a75168e49` | End pointer becomes NO_MOVE sentinel 100 |
| v9 | 69 | `0bf8e6d71bf9c171073b12db9949d73219d9a94bb80cc27fa7de93f4f27ee799` | Eight-direction counted loop replaces direction-list terminator |
| v10 | **67** | `4d5357d4f9d1e820c0e2d7277ff044e8369bac9f40535de5e8c7f5107cdbbd7e` | Signed cell tags allow sign/zero-flag classification |

- Actions run for v10: `51856070586`; job `160319894044`.
- NASM 3.01 default and `-Ox` produced identical 67-byte files and hashes.
- v6–v10 passed 711 seeded game-position checks plus 19 targeted ray cases in the current narrow-profile harness. The narrow profile stops after a NO_MOVE response when neither side can move; it does not issue the second terminal-side query performed by the full PASS/END profile, so its total check count is lower.
- v10 board tags: empty=1, own=0, opponent=0x80, border=2. The COM scans all 100 mailbox bytes and checks all eight rays. Output is the mailbox offset for a move or 100 for NO_MOVE.
- These sizes are not equivalent to the v2 115-byte profile: output encoding and caller responsibility differ.



## DOS COM v11–v17: optimizing the standalone COM entry contract

| Revision | Bytes | SHA-256 | Main change |
|---|---:|---|---|
| v11 | 62 | `67a9860b7bc0a748f644884610a1dcbc2b953d66fd68abd310ccc6af9b648592` | Shared exit path |
| v12 | 60 | `bd325f3059caff0fd06fb2ca030dd289d75b9e267100b541ed12ea2fd2b7f48e` | LEA-based first-ray pointer |
| v13 | 59 | `226fd11959b0619eb14d30385b38d5b69784b3d4068716b070d3a98b0b8f1f20` | 16-bit pointer result |
| v14 | 59 | `56c814d35d1526872aa9602583590a6990605b86e3269577e0f786b056ebab7d` | Direct indexed first-ray load |
| v15 | 60 | `b5af0e94b4c48cf10b47ad4ae0437f1a5d8fe96e9c7e1fabae86ab6fdf6c10c8` | Zero-terminated direction list; no size win |
| v16 | 62 | `8202b15cc5755418c67033483e1a5b51e7026c79841a75039bcc9d922fef05cd` | Branch-layout experiment; larger |
| v17 | **58** | `f040877740cf69bc55fe39ac8ce3ab3c26d65c47b2d00bb25dd286afd91e9277` | Remove CLD by requiring DF=0 |

- NASM 3.01 default and `-Ox` builds matched for every profile.
- v11–v12 and v14–v17 passed 711 randomized game positions and 19 targeted ray cases.
- v13 returned a 16-bit pointer in RAM and passed 737 positions +19 cases.
- v17 is the smallest verified standalone DOS COM image so far. It requires DF=0 on entry; all prior standalone testing intentionally used DF=1 to catch missing CLD instructions. Its behavior is a one-move/NO_MOVE selector, not the full PASS/END API.
- v17 caller-supplied mailbox: empty=1, own=0, opponent=0x80, border=2; DS=SS; result at DS:1200h is the mailbox offset 11–88 or 100 for NO_MOVE.

## DOS payload experiments v18–v20

| Revision | Bytes | SHA-256 | Contract |
|---|---:|---|---|
| v18 | 52 | `c35afd92ca1a5838d1ef6d435918ae6b58b2e395f3df3c2c14f2d9e15d14f2ec` | Caller preloads BX=1000h, CX=100, DF=0; result stored at DS:1200h |
| v19 | **48** | `5b587908a8fa99dcfdea637d30f6c2b1299fa29ae20272e8004651ac112d0865` | Same preloads; result returned in BL |
| v20 | 49 | `a5c73463ba15a7b7162ace01927693723cec6fe621cafc6c99b39de78df6cd31` | Caller preloads SI with direction-table address; PUSH/POP restores SI for each candidate; no size win |

- v18 and v19 passed 711 randomized positions +19 ray cases, including default and NASM `-Ox` builds.
- v20 passed 711 positions +19 ray cases, with default and `-Ox` builds identical at 49 bytes. Preserving SI across each candidate requires PUSH/POP, making it one byte larger than v19; it is retained as a tested no-win alternative.
- These are callable machine-code payloads with an explicit register ABI. They are not executable standalone DOS COM programs and are not compared directly with v17's 58-byte file.
- The first v20 draft failed because DH was not reset per candidate and SI was not restored after LODSB consumed the direction table. Both were corrected; the final version passes.

## Active experiment

- v20's corrected per-square counter initialization is running through CI; the first broken version (which assumed DH stayed at 8 across candidate cells) is retained in commit history.
- All prior candidate sources are retained so successful and unsuccessful optimization paths remain reproducible.


## DOS COM v24 sentinel-terminated direction table — verified 54 bytes

- Source: `dos8086/othello_movegen_v24.asm`.
- Intended contract: same 10×10 signed mailbox, ES=DS and DF=0 preconditions, and DI result as v23.
- Optimization: use the non-direction value `1` as a terminator appended to the direction table. The loaded sentinel is already the value required by `SCASB`, so the scan can restart without reloading AL. The direction counter and counter-controlled exit are removed.
- Measured size: **54 bytes** for both default NASM and `-Ox` output.
- SHA-256 for both images: `3817b659ef03dfecea8cc8b787774ce0d5f5bf2d3e031044ae7fec0f3969584f`.
- GitHub Actions run 51868583241 assembled both images, reported identical 54-byte sizes and hashes, and passed the independent Unicorn differential suite on 737 game positions plus 19 directional-ray cases.
- v24 replaces v23 as the verified 54-byte standalone DOS COM minimum; v23 (57 bytes) remains preserved as a prior known-good candidate.


### Linux binary ELF, 481 bytes — compiler and kernel compression

- Current source: `tiny/linux_binary.c` with the direction-shift kernel in `tiny/core.h`.
- Exact profile: GCC 15.2.0, `-Oz -flto -fno-jump-tables`, freestanding static link, one `PT_LOAD` segment, ELF section-header table removed.
- Size: **481 bytes**, down from 520 bytes (39 bytes / 7.5% smaller).
- SHA-256: `6b6ee0ed10da907cd9749bca2d0d855e7529d343909316b2400c7c3c79c2686e`.
- The 16-byte binary input and one-byte move/PASS/END output contract is unchanged.
- Independent Python oracle: 737 positions passed; no undefined external symbols.
- Reproduction: `sh programs/othello/bench/measure-linux-binary.sh`; the selected profile is also available through `make -C programs othello-binary-size`.
- GitHub Actions: [Othello Linux executable size search](https://github.com/yh192168/MINI-PROGRAMS/actions).


### Linux binary ELF, 424 bytes — encoded direction-shift table

- Source: `tiny/linux_binary.c` and `tiny/core.h`, compiled with `OTHELLO_TABLE_SHIFT`.
- Direction handling is encoded as eight one-byte descriptors (8 bytes total). Each descriptor stores the shift amount, left/right direction, and optional A/H file-edge mask.
- Exact profile: GCC 15.2.0, `-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT`, freestanding static link, one `PT_LOAD` segment, ELF section-header table removed.
- Size: **424 bytes**, 57 bytes below the 481-byte predecessor and 96 bytes below the original 520-byte binary ELF.
- SHA-256: `4d11525c61cfe708fabe964499d43091b5a59e27f4bfe4967170cb6d20d5e3d2`.
- The 16-byte binary input and one-byte move/PASS/END output contract is unchanged.
- Independent Python oracle: 737 positions passed; no undefined external symbols.
- The same 424-byte result was produced both with and without `-fno-jump-tables`.
- Reproduce with `make -C programs othello-binary-size` or run the complete compiler/kernel comparison with `sh programs/othello/bench/measure-linux-binary.sh`.


## DOS 8086 v37 inline fall-through fragment — verified 30 bytes

- Source: `dos8086/othello_movegen_v37.asm`; builder: `dos8086/build-fallthrough-fragment.sh`.
- Optimization: remove v36's one-byte near `RET` by changing the calling convention. The eight-byte direction table is moved to blob offset 0 and the entry point is offset 8. On success, control falls through to the caller's continuation immediately after the blob.
- Measured size: **30 bytes**, including the direction table. This is an inline code fragment, not a callable routine and not a standalone DOS COM.
- Caller contract: AL=1, CX=100, DI=1000h, SI=blob base, ES=DS, DF=0; caller jumps to offset 8. The first row-major empty square must already be legal. No NO_MOVE/PASS/END or fallback result exists. Caller setup and continuation are excluded from the blob size.
- SHA-256: `7ee2f20d24d0d8e1d8735bbcf97a2a70de0f8f397f1d14940c2b11108c42f5a2`.
- Verification: NASM default and `-Ox` outputs were byte-identical; both passed 146 seeded positions satisfying the first-empty-is-legal precondition and 19 directional/ray-length cases in the standard-library 8086 subset emulator.
- GitHub Actions: [v24–v37 profile comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51953748439).
- Scope note: v37 is one byte smaller than v36 only because it is a fall-through fragment rather than a callable payload. v36 remains the smallest verified callable payload (31 bytes); v30 remains the smallest verified standalone COM with NO_MOVE handling (47 bytes).


## Interactive terminal game — human X vs deterministic CPU O

- Added `reference/interactive.c`, a complete playable terminal front end over the existing bitboard rules engine.
- Human plays X; CPU plays O using the documented deterministic first-legal-move policy.
- The terminal game draws the board and counts, accepts algebraic coordinates, rejects illegal moves, applies all flips through `othello_play`, handles forced passes with `othello_pass`, and announces the final score and winner. `q` exits cleanly.
- Added `tests/interactive_test.py` and CI coverage. The independent scripted end-to-end test first verifies illegal-move rejection and clean quitting, then plays a complete deterministic match against the CPU. A separate Python rules oracle independently generates the human moves and verifies the final disc counts and winner output.
- Build: `make -C programs othello-play-build`; run: `./programs/othello/reference/othello-play`; test: `make -C programs othello-play-test`.
- This is a new playable reference build. Its executable byte size has not yet been measured or optimized. It is intentionally not conflated with the 30-byte v37 inline fragment, 47-byte v30 DOS COM selector, or 424-byte Linux position protocol.


## 2026-12-27 — Complete-game 8086 COM and Guinness proposal track

### Record research

- Added `GUINNESS-PROPOSAL.md` with a proposed title: “Smallest fully playable Othello (Reversi) computer game program”.
- The public Guinness entry for “Smallest chess computer program” lists 354 bytes, achieved by Alejandro García on 23 September 2022. The page explicitly warns that records change daily and may not be immediately reflected online; it directs applicants to the logged-in Record Application Search. This is precedent only, not a current Othello target or a guarantee of acceptance.
- The proposed metric is only the byte count of the complete executable. A qualifying program must start a standard 8×8 game, accept and validate human moves, make legal CPU moves, flip all bracketed discs, handle passes, finish when neither side can move, and report the result.
- Application must be searched and approved by Guinness before any official attempt. No title has been approved and no record is claimed. A parent/guardian should help manage the application process.

### DOS 8086 complete-game candidate v1

- Added `dos8086/othello_game_v1.asm`: one-file DOS COM game, human X against a deterministic CPU O, text-only screen, standard 8×8 board, 10×10 sentinel mailbox in runtime memory, and original Intel 8086 instructions.
- Added `dos8086/build-game.sh` and Makefile targets `othello-dos-game-build` / `othello-dos-game-test`.
- Added `tests/dos8086_game_test.py`: the intended end-to-end test runs the actual COM in DOSBox, generates a complete match using an independent Python Othello oracle, then compares the final rendered board, pass count, and winner. It separately checks rejection of an illegal move and clean quitting.
- Added GitHub Actions workflow `.github/workflows/othello-game-8086.yml` to assemble with NASM, run the DOSBox test, and archive the exact tested COM.
- The candidate's executable size and runtime correctness remain **unverified until the workflow completes**. No byte count is reported yet. The 30-byte v37 fragment is explicitly excluded from the complete-game record target.
- Build/runtime toolchain: NASM for assembly; DOSBox and Xvfb only for CI testing. The user's actual game distribution target is the COM file; no external artwork or game-data file is used.


## 2026-12-27 — complete-game DOS 8086 minimisation, v1 and v2

### v1 — 383-byte complete game (verified)
- Release executable: `dos8086/othello_game_v1.asm`.
- Full standalone DOS COM, Intel 8086 instruction set, text terminal only.
- Human input uses two direct DOS keyboard characters (file and rank); CPU picks the first legal move.
- Includes standard initial setup, legal-move validation, all eight-direction flips, forced passes, terminal detection, and winner/draw output.
- Release size: **383 bytes**; SHA-256: `4da1d21517b8413cebe52f5c042f95f1a06584267a60fda037af07e7a6da74f7`.
- GitHub Actions run `52037124123` passed. The release COM was executed in DOSBox; a complete game was supplied from an independent Python rules oracle and reached its final result.

### v2 — 378-byte complete game (verified; current minimum)
- Source: `dos8086/othello_game_v2.asm`; builder: `dos8086/build-game-v2.sh`.
- Board rows now use an 11-byte mailbox stride: eight playable cells followed by CR, LF, and DOS string terminator. This permits each row to be displayed with one DOS string-output call, removing explicit per-row newline output.
- The mailbox direction table was adjusted for the 11-byte row stride. The move search scans exactly the 88 playable-plus-row-padding bytes; scoring scans the 110-byte board image.
- Release size: **378 bytes**, a 5-byte reduction from v1.
- SHA-256: `b797cf4d5aabd6a001e9a2dd4f18ddeeeeb715ada41f7a4ee0e6356499eb679b`.
- GitHub Actions run `52037658499` passed: full human-vs-CPU match, 11 forced passes, final score 2–51, and final board compared against the independent Python oracle.
- Instrumented test image adds file input and final-board export only for CI; those test-only bytes are excluded from the 378-byte release size.

### 100-byte target
- The development target is **100 bytes for the complete runnable game**, not for a move-generation fragment.
- Current verified complete-game minimum: **378 bytes**. Remaining reduction to target: 278 bytes.
- The 30-byte v37 move fragment, 31-byte v36 payload, and standalone move selectors remain ineligible as complete-game sizes.
- Failed 10/11-stride experiments were not promoted. The v1 383-byte source is retained as a verified fallback.


## 2026-12-27 — complete-game terminal reduction v3 and v4

### v3 — 356-byte complete game (verified)
- Source: `dos8086/othello_game_v3.asm`.
- Removed the PASS text message and error explanation; the game still automatically changes turns on a forced pass and rejects invalid moves without changing the board.
- Reduced the input prompt to a single terminal character.
- Release size: **356 bytes**; SHA-256: `0d8533062b7c4a804ef1e5c4d1728c7ca3d9dd4f5c70e7c5433e1ced417728a8`.
- GitHub Actions run `52037856866` passed a complete match and independent board/pass-count comparison.

### v4 — 347-byte complete game (verified; current minimum)
- Source: `dos8086/othello_game_v4.asm`.
- Kept the 10×10 mailbox, but stores CR/LF bytes directly after each row. The renderer uses one DOS file-handle write for all 80 board bytes, rather than eight DOS string-output calls or per-row newline output.
- This removes the per-row DOS '$' sentinel and the row-by-row renderer.
- Release size: **347 bytes**, 9 bytes smaller than v3.
- SHA-256: `9c8964c25dae4f1b5be4f42f92376132db0dfdf5b1d48aaa30e5180e2733691d`.
- GitHub Actions run `52038036898` passed: complete human-vs-CPU match, 11 forced passes, final score 2–51, and exact final-board comparison against the independent oracle.
- The instrumented test COM is larger because it adds file-input and final-state export code; only the release COM's 347-byte size is counted.


## 2026-12-27 — complete-game reductions v5–v8

### v5 — 311 bytes (verified)
- Source: `dos8086/othello_game_v5.asm`.
- Kept side-to-move in DH/DL rather than a memory variable; changed turns with `XCHG DH,DL`.
- Initial four centre discs are written with two word stores.
- Size: **311 bytes**; SHA-256: `ed3a6089e96348fbd6ea9a701100142af315aa9c460d3f3328652cfa9cd5ba4c`.
- GitHub Actions run `52038424442`: complete match, final score 2–51, 11 forced passes, independent board oracle passed.

### v6 — 305 bytes (verified)
- Source: `dos8086/othello_game_v6.asm`.
- Removed the input prompt; the two coordinate characters are entered directly and echoed by DOS.
- Size: **305 bytes**; SHA-256: `9ae6e30037718b1f3e8130b83a7c729ff9ae6a2a2d411045bf9f5aba286894b6`.
- GitHub Actions run `52038608813`: complete match, 2–51, 11 forced passes, independent oracle passed.

### v7 — 303 bytes (verified)
- Source: `dos8086/othello_game_v7.asm`.
- Removed the push/pop save and restore of DX around DOS keyboard input after verifying that the tested DOS INT 21h AH=01h input path preserved the live side registers.
- Size: **303 bytes**; SHA-256: `b29c2966c26f7a0e42c4d908355f602dece6958c0b339195c707208068ea159d`.
- GitHub Actions run `52038685106`: complete match, 2–51, 11 forced passes, independent oracle passed.

### v8 — 291 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v8.asm`.
- Changes: use a compact BL-counted row initialization loop; initialize side registers as a single immediate word; compact score classification using `SUB AL,'O'` with sign/zero flags; terminate the DOS COM with `INT 20h`.
- Size: **291 bytes**, 12 bytes below v7.
- SHA-256: `1d6828eb4a7473b1135fc6a90e2f38b9aaeb5548ed24a669faabec9c7f0a3ee1`.
- GitHub Actions run `52038938181`: full DOSBox match against independent oracle, final score 2–51, 11 forced passes, exact final board comparison passed.
- The instrumented test image adds file-based input and result export only for CI; those bytes are excluded from the 291-byte release COM.

### 100-byte complete-game target
- Current verified release game: **291 bytes**.
- Target: **100 bytes** for the entire runnable Othello game. Remaining reduction: **191 bytes**.
- The 30-byte v37 inline fragment and other selector fragments remain outside the complete-game measurement.


## 2026-12-27 — complete-game experiments v9–v11 (failed; retained)

### v9 — 258-byte incomplete candidate
- Source: `dos8086/othello_game_v9.asm`.
- Experiment: merged candidate validation and flipping into one routine. The intended saving was to avoid separate full direction scans.
- Size: 258 bytes; SHA-256 for the measured image: `17ceb4e71573cdacb882d4528739afeba96b553e99e7cceedd13c0fe4e19baa5`.
- Actions runs `52039332433` and `52039575028` failed the full-game test. The shared routine applied the first legal move while checking whether the human had any legal move, so the human's turn was not preserved. It is not a valid playable build.

### v10 — 253-byte incomplete candidate
- Source: `dos8086/othello_game_v10.asm`.
- Experiment: same merged move routine plus empty-square initialization as blank cells and in-buffer CRLF output.
- Size: 253 bytes; full-game CI run `52039654331` failed for the same human-turn/CPU-turn mode separation problem. Not a valid playable build.

### v11 — 295-byte incomplete candidate
- Source: `dos8086/othello_game_v11.asm`.
- Experiment: add a mode bit in CH to distinguish check-only from apply while sharing the routine.
- Size: 295 bytes; CI run `52039918714` still failed the full-game result comparison. The register-mode approach was not reliably preserved through the scan path and is not accepted.
- These failed experiments remain in the repository and are not counted toward the verified minimum.

The last verified complete-game build remains v8 at 291 bytes until a later version passes all end-to-end checks.


## 2026-12-27 — v12 complete-game mode split, 268 bytes (verified)

- Source: `dos8086/othello_game_v12.asm`.
- Size: **268 bytes**, SHA-256: `dc6a2d234684c464cb4735351e7d7e4c7d02ddc506bdd21a2e378337b9461a56`.
- GitHub Actions run `52040164398` passed.
- The shared `try` routine distinguishes scan-only and apply behavior using the current side: on X's turn it returns as soon as it finds a legal ray without modifying the board; on O's turn it flips all bracketed rays while scanning. A human-selected move enters the same routine in apply mode.
- This avoids the v9–v11 failure where the candidate scan could accidentally play the first legal move for the human.
- Full DOSBox match: final score 2–51, 11 forced passes; independent Python rules oracle matched the final board and pass count.
- The test-only COM adds file input and board export; the measured release image is the 268-byte COM.
- Current verified complete-game minimum: **268 bytes**. Remaining to the 100-byte target: **168 bytes**.


## 2026-12-27 — complete-game reductions v13–v15

### v13 — failed experiment (not counted)
- Source: `dos8086/othello_game_v13.asm`.
- The release COM assembled, but the DOSBox end-to-end game timed out and did not complete. The interactive key-input sequence was not reliably serviced in this revision.
- Actions run `52040435326` failed at the runtime test. No verified executable size is claimed for v13.
- The failure is retained rather than silently promoting the assembled byte count.

### v14 — 259 bytes (verified)
- Source: `dos8086/othello_game_v14.asm`.
- Inlined the one-use board renderer into the main turn loop and inlined the one-use final score scan into the game-over path, removing two CALL/RET pairs.
- Simplified the move-search success path: the carry flag from `try` is consumed directly, so a separate `CLC` on success is unnecessary.
- Release size: **259 bytes**; SHA-256: `7989504abdffa99d65384a7639bddb1ce7bf40f75c946dea754bd111789f88fd`.
- The verified source explicitly reloads DOS function AH=01h for each coordinate key.
- GitHub Actions run `52040645150` passed a complete DOSBox match, final score 2–51, 11 forced passes, and independent final-board comparison.

### v15 — 257 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v15.asm`.
- Combines `MOV CX,010Ah` to set the coordinate multiplier in CL and the human-move apply-mode flag in CH in one instruction, replacing two separate register writes.
- Removes a redundant `CLC` in the check-only success path: the preceding `TEST CH,CH` already clears CF before the return.
- Release size: **257 bytes**, 2 bytes smaller than v14.
- SHA-256: `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`.
- GitHub Actions run `52040715797` passed: full DOSBox match, 2–51 final score, 11 forced passes, exact final-board comparison against the independent rules oracle. The release COM itself was run in DOSBox; the larger test-only COM adds file-backed input and result export.
- Remaining to the 100-byte complete-game target: **157 bytes**.


## 2026-12-27 — v14 / v15 complete-game candidates (257 bytes; verified)

### v14a — 257 bytes
- Source snapshot: `dos8086/othello_game_v14.asm` at commit `830c6a4eb045525025df0781dc3e430206fe0163`.
- Actions run `52040564166` passed the complete DOSBox match against the independent oracle.
- Size: **257 bytes**; SHA-256: `51e6718cb74a50233b007e9262f07d566258692aca5b2f09ff442d2cb58653b4`.
- A later v14 rework at commit `0ac559cf6f0c940641eba9ed86f39a88b3d14ecb` was 259 bytes (SHA-256 `7989504abdffa99d65384a7639bddb1ce7bf40f75c946dea754bd111789f88fd`) and also passed run `52040645150`; it is retained as a measured alternative but is not the minimum.

### v15 — 257 bytes (current source; verified tie)
- Source: `dos8086/othello_game_v15.asm`; builder: `dos8086/build-game-v15.sh`.
- Packed the 8-bit row multiplier and the CH apply-mode flag into one `MOV CX,010Ah`, removing separate register setup. The successful-ray path relies on the zero carry flag from the equality branch, so it omits a redundant `CLC`.
- Size: **257 bytes**; SHA-256: `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`.
- GitHub Actions run `52040715797` passed: full human-vs-CPU game in DOSBox, final score 2–51, 11 forced passes, exact final board compared against the independent oracle.
- v15 ties the 257-byte v14a image rather than reducing its byte count. It is the current main-branch reproducible candidate.

Current verified complete-game minimum remains **257 bytes**. The 100-byte target is still 157 bytes away.


### v16 — 256 bytes (verified)
- Source: `dos8086/othello_game_v16.asm`.
- Encoded the eight direction deltas as (delta − 1), then used `INC BP` to recover each delta. The zero terminator is encoded as `-1`, so the same increment sets ZF and removes the prior `TEST BP,BP`.
- Release size: **256 bytes**; SHA-256: `9efedd48f8f85bdf548ab1bc62f0f49fe8e77a860d923e1afd4a827167b9351c`.
- GitHub Actions run `52040949289` passed: full DOSBox match, final score 2–51, 11 forced passes, exact board comparison with the independent oracle.

### v17 — 254 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v17.asm`.
- Reused the zeroed CX left by the initial `REP STOSB`: set only `CL=8` and used `LOOP` for the eight CR/LF row writes. This replaced the separate BL counter and DEC/JNZ branch.
- Release size: **254 bytes**, 2 bytes below v16.
- SHA-256: `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`.
- GitHub Actions run `52041016267` passed: complete DOSBox match, final score 2–51, 11 forced passes, exact final board and pass-count comparison with the independent oracle.
- Remaining to the 100-byte complete-game target: **154 bytes**.


## 2026-12-27 — v16 and v17 complete-game reductions

### v16 — 256 bytes (verified)
- Source: `dos8086/othello_game_v16.asm`.
- Direction-table entries are encoded as `delta-1`; `INC BP` reconstructs the real displacement and sets ZF when the table terminator is reached. This replaces the separate `TEST BP,BP` instruction.
- Size: **256 bytes**; SHA-256: `9efedd48f8f85bdf548ab1bc62f0f49fe8e77a860d923e1afd4a827167b9351c`.
- GitHub Actions run `52040949289` passed the full DOSBox match: 2–51, 11 forced passes, exact final-board oracle match.

### v17 — 254 bytes (verified; current minimum at this point)
- Source: `dos8086/othello_game_v17.asm`.
- Replaced the 8-row initialization counter sequence `MOV BL,8 / DEC BL / JNZ` with `MOV CL,8 / LOOP`; the earlier REP fill leaves CH=0 so CX is exactly 8.
- Size: **254 bytes**; SHA-256: `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`.
- GitHub Actions run `52041016267` passed the complete DOSBox match: 2–51, 11 forced passes, final board matched the independent oracle.

The best verified complete game is now **254 bytes**, 154 bytes above the 100-byte target.


## 2026-12-27 — complete-game compact register reuse v18–v19

### v18 — 253 bytes (verified)
- Source: `dos8086/othello_game_v18.asm`.
- Changed the final score scan setup from `mov cx,100` to `mov cl,100`. The high byte CH is already zero on the terminal path because the final no-move scan exhausts the 80-cell search counter; the instrumented result-export path also leaves CH zero.
- Release size: **253 bytes**.
- SHA-256: `260e598633453de35bcd9cbbb15498c3d02f39fd5c92fda92798a03ca895c65b`.
- GitHub Actions run `52041273262` passed: full DOSBox match, final score 2–51, 11 forced passes, exact board/pass count oracle.

### v19 — 252 bytes (verified)
- Source: `dos8086/othello_game_v19.asm`.
- Changed the move-search counter setup from `mov cx,80` to `mov cl,80`. The render loop establishes CH=0 before the first search; subsequent search paths and side changes preserve the zero high byte.
- Release size: **252 bytes**, 1 byte below v18.
- SHA-256: `5031edd0cc3d3cb55146c1d754615433c759533102e186355fd07fd16e05c14c`.
- GitHub Actions run `52041477143` passed: complete DOSBox match, final score 2–51, 11 forced passes, exact independent board/pass-count comparison.
- Remaining to the 100-byte complete-game target: **152 bytes**.


## 2026-12-27 — complete-game reductions v20 and v21

### v20 — 248 bytes (verified)
- Source: `dos8086/othello_game_v20.asm`.
- Centre-disc initialization now loads one word to AX, stores it, swaps AL/AH and stores the opposite pair; DX is taken from the resulting AX. This is smaller than two immediate memory stores plus a separate side-register load.
- Human column and row offsets are combined with `ADD AL,BL` after the row multiply; the product is known to be below 80, so AL cannot overflow and AH remains zero. This removes the prior zero-BH plus 16-bit add sequence.
- Retains the v18 score counter and v19 scan counter optimizations.
- Release size: **248 bytes**.
- SHA-256: `752b539c94819e364ad3f3db2c2526f2532cd319c7273ef216b9faefad5bd9dc`.
- GitHub Actions run `52041621500` passed: complete DOSBox match, final score 2–51, 11 forced passes, independent final-board and pass-count comparison.

### v21 — pending verification
- Source: `dos8086/othello_game_v21.asm`.
- Experiment: replace the DOS AH=40 bulk-output sequence with 80 direct DOS fast-console INT 29h character outputs. This removes the file-handle setup and DX save/restore. The test must establish that the DOS call preserves the live side registers and that the actual release COM completes normally.
- CI run: `52041727499`; pending. No size or correctness claim is made until its runtime step passes.


### v21 — 244 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v21.asm`.
- Replaced the DOS AH=40 bulk-write renderer with a loop of DOS fast-console output calls (`INT 29h`). This removes the file-handle setup and preservation of DX around the renderer.
- Release size: **244 bytes**, 4 bytes below v20.
- SHA-256: `1acb5e9728c5dd610745f26e81e3947ca466f1eee89ff072e3c99f483c64f44e`.
- GitHub Actions run `52041727499` passed: full DOSBox match, final score 2–51, 11 forced passes, exact final board/pass-count comparison.
- Remaining to the 100-byte complete-game target: **144 bytes**.


### v22 — 243 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v22.asm`.
- Removed the explicit `CLD` at the COM entry point, relying on the DOS COM entry condition DF=0. This is now an explicit runtime precondition; the candidate was exercised in DOSBox with that entry state.
- Release size: **243 bytes**, 1 byte below v21.
- SHA-256: `4c49cd4291569d76f489f3f7c57272132ac3daab3df001da6ab34c5088e66c5c`.
- GitHub Actions run `52042026765` passed: complete DOSBox match, 2–51 final score, 11 forced passes, independent final-board/pass-count comparison.
- Compatibility caveat: the no-CLD build assumes the DOS loader enters the COM program with DF clear. A caller or nonstandard loader that violates this precondition is outside this candidate's tested contract.
- Remaining to the 100-byte complete-game target: **143 bytes**.


### v23 — 242 bytes (verified; current minimum)
- Source: `dos8086/othello_game_v23.asm`.
- During ray traversal, BP now holds the accumulated offset from the candidate and BX holds the direction delta. Cells are accessed through `[DI+BP]` (using the standard DOS COM DS=SS segment relationship), avoiding the absolute ray pointer. Backward flipping uses `SUB BP,BX` and the zero flag to detect that the candidate square has been reached.
- Release size: **242 bytes**, 1 byte below v22.
- SHA-256: `23ab1d0c95b4a4d06afc82602a6e19a294219ead4bca97644d3cc322b8c7ef9d`.
- GitHub Actions run `52042203359` passed: complete DOSBox match, final score 2–51, 11 forced passes, independent final-board/pass-count comparison.
- Compatibility precondition: DS=SS, satisfied by the tested DOS COM startup environment.
- Remaining to the 100-byte complete-game target: **142 bytes**.

## 2026-12-27 — complete DOS game v28 (verified)

- Source: `dos8086/othello_game_v28.asm`; builder: `dos8086/build-game-v28.sh`.
- Baseline: v27, 238-byte complete DOS COM, verified by GitHub Actions run `52043414270`.
- Release image: **231 bytes**, a 7-byte reduction (2.94%) from v27.
- SHA-256: `625d8db1b64f5b724846edc7cda2f3a4cd5f01737226ae8cc4e7fd7d86e7ce89`.
- Test image: 466 bytes (instrumented file-I/O harness; not the release measurement).
- Changes:
  - Remove explicit `CLD` and rely on the DOS COM entry contract that DF is clear.
  - Replace first-input save (`MOV BL,AL`) with `XCHG AL,BL`.
  - Use A1 as the top-left coordinate and remove row inversion; the independent oracle generates the corresponding coordinates.
  - Replace 16-bit absolute board-score accumulation with an 8-bit signed score difference. Initial accumulator `44h` cancels the low byte of the fixed board baseline `14BCh`; the final difference is in [-64,+64], so sign distinguishes the winning side and zero detects a draw.
  - Preserve final result on DOS standard output.
- GitHub Actions run: `52047045231`, job `160929013116`, **success**.
- Independent DOSBox oracle results:
  - Seed 0: X 2–51 O, 11 passes; CPU win.
  - Seed 11: X 51–13 O, no passes; human win.
  - Seed 13: X 52–12 O, one pass; human win.
  - Seed 25: 32–32 draw.
  - All exact final boards and pass counts matched the Python Othello rules oracle. An initially illegal human move was rejected in every run.
- This is a reproduced local candidate, not a Guinness-certified record. The proposed record title and evidence rules still require Guinness approval.


## 2026-12-27 — complete DOS game v29 (verification pending)

- Branch: `othello-complete-v29`; source: `dos8086/othello_game_v29.asm`.
- Baseline: verified v28, 231-byte complete DOS COM, SHA-256 `625d8db1b64f5b724846edc7cda2f3a4cd5f01737226ae8cc4e7fd7d86e7ce89`.
- Experiment A: remove the second `MOV AH,01h` between consecutive DOS `INT 21h` function-01 character reads. The target DOSBox implementation leaves AH (the function selector) unchanged, saving 2 bytes.
- Experiment B: replace the two-byte `INT 20h` termination with a one-byte `RET`. The DOS COM startup contract places the zero return sentinel on the stack and `INT 20h` at PSP:0000, so a balanced return terminates the program, saving 1 byte.
- Experiment C: use 8086 `AAD` to convert normalized row/column values to the 10-byte mailbox offset. `TEST AX,0F8F8h` validates both normalized 0–7 coordinates together. This replaces the two range-check sequences and multiply/add mapping with a shorter conversion, saving 3 bytes against v28.
- The v29 oracle now exhausts all **65,536** possible two-byte coordinate pairs, verifies only a–h and 1–8 are accepted, and checks the resulting row-stride-10 offset. The DOSBox match harness also feeds malformed coordinates and an in-range illegal opening move before full games.
- Expected release size: **225 bytes** (231 → 225), pending NASM measurement.
- The instrumented image is separately compared against the independent Python board and pass-count oracle across both winners, a draw, and forced passes.
- Compatibility assumptions: DOS INT 21h function 01h leaves AH=01h in the target DOS implementation; the COM loader provides the standard PSP return sentinel and balanced initial stack. Test other DOS implementations before broadening compatibility claims.
- No size or correctness claim is accepted until the combined v28/v29 DOSBox workflow passes.


## 2026-12-27 — complete DOS game v30 (verification pending)

- Branch: `othello-complete-v30`; source: `dos8086/othello_game_v30.asm`.
- Candidate interface: one printable byte in `0x30..0x6F`, displayed as `0` through `o`. The value minus `0x30` is the row-major square index 0..63: 0=a1, 1=b1, ..., 7=h1, 8=a2, ..., 63=h8.
- Conversion: subtract `'0'`, reject values above 63, divide by 8 to obtain quotient=row and remainder=column, exchange the bytes, then use `AAD` to form the 10×10 mailbox offset.
- This replaces the two-character coordinate parser. It is an interface trade-off: a single key is shorter to enter but less conventional and includes punctuation.
- Static instruction accounting predicts **221 bytes** from the 225-byte v29 candidate (four bytes saved by eliminating one character read and its associated byte-swap setup). NASM size and DOSBox behavior remain unverified.
- The v30 oracle encodes each human square as one byte, exhausts all 256 possible input bytes, accepts exactly 64 codes, rejects below/above-range bytes, and deliberately attempts square 0 before supplying a legal game sequence.
- No size/correctness claim will be made until the v30 DOSBox workflow passes. v28 remains the last verified release (231 bytes); v29 remains an unverified 225-byte candidate.


## 2026-12-27 — Othello v31–v34 display-safe corrections (verification pending)

A rendering review found that the first v31–v33 drafts changed the mailbox row separators to zero bytes but left the renderer outputting raw board bytes. That removed CR/LF from the displayed board and made the text interface unsuitable for normal play. Those zero-separator drafts are superseded and must not be counted as playable candidates.

Corrected candidates preserve the 8-row display:

- **v31:** restore CR/LF border bytes (`0A0Dh`) and the original score base (`44h`). Keep the one-byte pointer calculation improvement. Expected **220 bytes**.
- **v32:** same CR/LF-safe board as v31; use direct-console INT 29h final result output. Expected **218 bytes**.
- **v33:** same display-safe v32; use `AAM 8` + `AAD 10` instead of the longer `MOV AH,0 / MOV BL,8 / DIV BL / XCHG AL,AH`. Expected **213 bytes**.
- **v34:** use internal cell tags `7Eh` (human), `80h` (CPU), and `7Fh` (empty), plus separator tags `4Fh,4Ch`. The renderer subtracts `42h` before INT 29h, so those bytes display as `<`, `>`, `=`, CR, LF. The score base becomes `7Ch`. CPU's sign bit and the manual-flip flag in CH are combined by `OR CH,DH / JNS .valid`, removing the separate side comparison and test. Expected **211 bytes**.
- v34's oracle decodes the shifted internal tags as X=7Eh, O=80h, empty=7Fh and reverses winner-marker interpretation so it still reports the human and CPU sides correctly.

All figures remain predictions until NASM assembles the release COM and the DOSBox complete-game oracle passes. The last verified baseline is v28 at 231 bytes.


## 2026-12-27 — complete DOS game v35 (verification pending)

- Parent: display-safe v34 (expected 211 bytes). The shared flip routine uses `OR CH,DH / JNS .valid`: the human legal-move scan is check-only, while a CPU turn or manually entered human move applies flips.
- Change A: initialize the two center rows using DX directly: `MOV DX,807Eh / MOV [board+44],DX / XCHG DH,DL / MOV [board+54],DX`. This removes the final `MOV DX,AX`; expected saving 2 bytes.
- Change B: select the human input branch using `OR DH,DH / JS .play` rather than `CMP DH,7Eh / JNE .play`. CPU's tag is 80h and human's is 7Eh, so the sign bit distinguishes the side. Expected saving 1 byte.
- Expected release size: **210 bytes**, pending NASM assembly and DOSBox oracle verification.


## 2026-12-27 — complete DOS game v36 (verification pending)

- Parent: corrected display-safe v35. Its flip-mode condition is `OR CH,DH / JNS .valid`: the human scan checks legality without changing the board, while CPU turns and human-entered moves apply flips.
- Change A: the eight-row initialization loop leaves DI at `board+99`. The two centre-pair stores now use `[DI-55]` and `[DI-45]`, each using a signed 8-bit displacement instead of a 16-bit absolute address. Expected saving: 2 bytes.
- Change B: simplify the three-way winner marker selection. Initialize AL to '<', branch on sign for a negative score, otherwise set '=', branch on the original zero flag, and increment AX (AL cannot overflow here) to '>' for a positive score. MOV does not alter flags, so the ZF from TEST survives; INC AX is one byte on 8086. Expected saving: 1 byte.
- Expected release size: **207 bytes**, pending NASM measurement and complete DOSBox oracle verification.
- The complete-game oracle still compares the final internal board and pass count with the independent Python rules engine for CPU wins, human wins, draws, and forced passes.


## 2026-12-27 — complete DOS game v37 (verification pending)

- Parent: v36 (expected 207 bytes).
- Optimization: remove the unconditional `JMP .movehuman` after the optional pass-counter increment. In both release and instrumented builds, control naturally falls through into `.movehuman`; after the test-only counter increment, the next instruction is already the same label.
- Expected saving: 2 bytes; expected release size **205 bytes**, pending NASM measurement.
- The complete-game behavior, human/CPU move selection, board display, scoring and result output are unchanged. The same independent DOSBox oracle covers both winners, a draw, forced passes, illegal input, final board and pass count.


## 2026-12-27 — complete DOS game v38 (verification pending)

- Parent: v37 (expected 205 bytes).
- Optimization: merge the failed-candidate scan advance into the move-validation failure handler. Previously `find` had `JC .retry / INC DI / JMP .scan`, while `try` ended failed validation at `STC / RET`. v38 changes the caller to `JC .scan` and makes `.bad` execute `INC DI / STC / RET`.
- The DI advance is still exactly once for an invalid candidate found by the scanner. For a manually entered occupied/illegal square, DI is no longer relevant after the caller returns to the turn loop.
- Expected saving: 2 bytes; expected release size **203 bytes**, pending NASM size measurement and complete DOSBox oracle.
- All normal match fixtures and one-byte input exhaustive checks are unchanged.


## 2026-12-27 — rejected v39 XLAT render experiment

- Experiment source: `dos8086/othello_game_v39.asm`; this file is retained as a no-win comparison only and is not part of the complete-game CI workflow.
- Replacing the two-byte per-character subtraction with one-byte `XLAT` saves only **one byte of static code**, because the renderer is a loop and executes the instruction 80 times without storing 80 copies in the executable.
- The five-byte translation table and three-byte `MOV BX,table-7Dh` setup cost eight bytes, so the candidate is expected to be **7 bytes larger** than v38, not 72 bytes smaller.
- The first estimate incorrectly multiplied the one-byte instruction saving by the runtime loop count. This has been corrected. v39 is rejected; do not use it as the minimum-size candidate.

## 2026-12-27 — complete DOS game v40 (verification pending)

- Parent: v38 (expected 203 bytes).
- Optimization: use the arithmetic flags already set by the final `ADD BL,AL` in the score-accumulation loop. The following `LOOP` instruction does not modify flags, and `MOV AL,imm8` also preserves them.
- Remove `TEST BL,BL` (two bytes) before `JS` and `JZ`. SF and ZF still describe the final score accumulator, so winner/draw selection is unchanged.
- Expected release size: **201 bytes**, pending NASM measurement and DOSBox full-game verification.


## 2026-12-27 — complete DOS game v41 (verification pending)

- Parent: v40 (expected 201 bytes).
- Optimization: share the no-legal-square return path in `find` with the failed-move handler in `try`. The scanner's `.none` label falls through to the non-local `bad_common` label, which increments DI, sets carry and returns. The two validation branches in `try` target this global label explicitly so NASM's local-label scoping does not resolve them to a missing `.bad` under `try`.
- Incrementing DI after the scanner reaches the end of its 80-square range is harmless: the caller does not use DI on a no-move return. For a failed candidate, DI advances exactly one square so `find` can resume. For illegal human input, DI is discarded on the next turn.
- The duplicate `STC / RET` no-move handler is removed. Expected saving: 2 bytes; expected release size **199 bytes**, pending NASM measurement and complete DOSBox verification.


## 2026-12-27 — complete DOS game v42 (verification pending)

- Parent: v41 (expected 199 bytes).
- Calling convention change: `find` now keeps DI one byte past each candidate, and `try` decrements DI once at entry. The human-input coordinate base changes from `board+11` to `board+12`, so both callers supply the same one-past pointer.
- Scanner progression is moved to the beginning of `.scan` (`INC DI`); the pre-call `DEC DI` is removed. The shared no-move / invalid-move return is reduced to `STC / RET`, because the next scan iteration advances DI itself. An end-of-scan return does not use DI.
- Expected saving: 1 byte; expected release size **198 bytes**, pending NASM measurement and full DOSBox verification.
- The one-byte input oracle now explicitly checks the one-past mailbox pointer interval 12–89 for all 64 valid squares. Complete-game final boards and pass counts remain compared against the independent rules oracle.


## 2026-12-27 — complete DOS game v43 (verification pending)

- Parent: v42 (expected 198 bytes).
- Display encoding change: keep the internally symmetric side/empty tags `7Eh/7Fh/80h`, but print them directly as CP437 `~`, `⌂`, and `Ç`. Change the row-marker word from `4C4Fh` to literal CR/LF `0A0Dh`.
- Remove the per-character `SUB AL,42h` (2 bytes) from the 80-cell rendering loop. The renderer now performs `LODSB / INT 29h / LOOP`.
- The score bias is updated from `7Ch` to `9Ch` to cancel the new fixed CR/LF contribution. The human/CPU/empty arithmetic remains symmetric (7Eh/7Fh/80h), so the signed score difference remains in [-64,+64].
- This is a deliberately minimal text UI which assumes the DOS console's CP437 glyph mapping. The byte sequence is tested, but display appearance should be confirmed in the target DOSBox configuration.
- Expected saving: 2 bytes; expected release size **196 bytes**, pending NASM measurement and full DOSBox verification.


## 2026-12-27 — complete DOS game v44 (verification pending)

- Parent: v43 (expected 196 bytes).
- Optimization: remove `OR DH,DH / JS .play` (4 bytes) from the side-input dispatch and replace it with `JZ .play` (2 bytes).
- This relies on the two successful `find` return paths already leaving different ZF values: a human check-only legal ray exits through `.valid` immediately after `OR CH,DH`, whose result 7Eh has ZF=0; a CPU applied move exits through `.done` after `CMP [DI],DH` matches, leaving ZF=1. The intervening conditional branch and RET do not alter those flags.
- The oracle explicitly tests this ZF contract and the full DOSBox matches still compare final boards/pass counts and cover human wins, CPU wins, draws and forced passes.
- Expected saving: 2 bytes; expected release size **194 bytes**, pending NASM measurement and complete-game verification.


### v44 test-instrumentation correction

- The test-only forced-pass counter increments flags, which would overwrite the ZF side marker inherited from the second successful `find`. The `TEST_FILE_INPUT` branch now wraps the counter increment with `PUSHF / POPF`; the release build is unchanged. The DOSBox oracle therefore exercises the same find-return side dispatch as the release binary.


## 2026-12-27 — complete DOS game v45 (verification pending)

- Parent: v44 (expected 194 bytes).
- Board storage moves from arbitrary data-segment offset 2000h to PSP command-tail area 0080h. The program does not consume command-line arguments or use FCB-based file I/O; DOS handle-based open/read/write and keyboard input are unaffected. This is a documented COM/PSP runtime assumption.
- The one-past candidate address is 008Ch + square offset (0–77), so it remains within byte range 8Ch–D9h.
- Coordinate formation changes from `ADD AX,200Ch / XCHG AX,DI` to `ADD AL,8Ch / XCHG AX,DI`. AAD has already cleared AH and the maximum sum D9h cannot carry into AH. This saves one byte.
- The oracle now checks absolute PSP offsets 8Ch–D9h for all 64 square inputs.
- Expected release size: **192 bytes**, pending NASM measurement and DOSBox full-game verification.


## 2026-12-27 — complete DOS game v46 (verification pending)

- Parent: v45 (expected 193 bytes).
- Register invariant: each full `try` direction walk leaves BX=000Bh, because the last real direction is +11 and the sentinel exits before BX is overwritten. Terminal search either visits all empty squares (the final rejected candidate leaves this value) or the board was filled by the last successful move (which also leaves it).
- The release score scan relies on BL=0Bh instead of loading an explicit bias. It sums `board+8` through `board+90` (83 bytes): three known empty padding bytes and the 80-byte display mailbox. The baseline is `83*7Fh - 8*(2*7Fh-0Dh-0Ah) = 21F5h`; its low byte F5h plus seed 0Bh gives zero on a draw. Disc-count differences remain within [-64,+64].
- The test-only result saver preserves BX around DOS file operations, stores BL at `board+101`, and writes 102 bytes. The independent oracle requires terminal BL=0Bh for all outcome fixtures.
- Expected saving: two bytes from removing `MOV BL,9Ch`; expected release size **190 bytes** against the corrected v45 192-byte estimate. NASM measurement and complete DOSBox verification remain required.


## 2026-12-27 — rejected v47 direction-table experiment

- The experiment attempted to remove `INC BP` by switching to actual-square DI pointers and direct direction deltas.
- Rejected: the subsequent `JZ .done` depends on the zero flag produced by `INC BP`. `LODSB`, `CBW`, and `XCHG` do not update flags, so removing `INC BP` makes the branch depend on stale flags and breaks move generation.
- Adding `TEST BP,BP` restores the sentinel check but costs more bytes than the removed increment. The candidate therefore offers no valid size reduction and is removed from the release workflow.
- The v46 one-past pointer / offsets-minus-one / `INC BP` convention remains the correct implementation.


## 2026-12-27 — full NASM/DOSBox verification through v47

GitHub Actions run [52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467) completed successfully. NASM assembled each release COM, and the independent DOSBox oracle passed complete games for all candidates from v28 through v47. The fixture set covers CPU wins, human wins, draws, forced passes, illegal input, exact board equality, and pass-count equality. v29 additionally exhausts all 65,536 two-byte input pairs; v30 onward exhaust all 256 possible one-byte values. The v46 score-seed invariant was asserted for each full game.

| Version | Measured COM size | Full-game oracle |
|---|---:|---|
| v28 | 231 B | PASS |
| v29 | 225 B | PASS |
| v30 | 221 B | PASS |
| v31 | 220 B | PASS |
| v32 | 218 B | PASS |
| v33 | 212 B | PASS |
| v34 | 209 B | PASS |
| v35 | 208 B | PASS |
| v36 | 205 B | PASS |
| v37 | 203 B | PASS |
| v38 | 201 B | PASS |
| v40 | 199 B | PASS |
| v41 | 197 B | PASS |
| v42 | 197 B | PASS (tie) |
| v43 | 195 B | PASS |
| v44 | 193 B | PASS |
| v45 | 192 B | PASS |
| **v46** | **190 B** | **PASS — current minimum** |
| v47 | 191 B | PASS (larger; removed) |

**Current best verified artifact: v46, 190 bytes.** SHA-256: `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`. Test-image SHA-256: `d1e7e959e0720e9f2e84e122714b309b69cce75f71a14ea10d4006ee8faa3701`. The release artifact was uploaded by Actions run [52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467).

v46 removes the explicit score bias by using the terminal direction-walk invariant BX=000Bh. The independent oracle exports that terminal value and confirms it for each tested outcome. v47 tested a different pointer/direction-table representation; its corrected zero-sentinel check requires `TEST BP,BP`, and its image is 191 bytes, so it was removed as a larger alternative. v48 was also removed because `DEC CH` and `MOV CH,DL` are both two-byte 8086 instructions and offered no size improvement.

No Guinness record is claimed. Guinness has not approved the proposed title or issued record guidelines.


## 2026-12-27 — complete DOS game v49 (verification pending; no size win expected)

- Parent: fully verified v46, 190 bytes.
- Internal tags change to human `7Eh` ('~'), CPU `80h` ('Ç'), and empty `FFh` (CP437 non-breaking space). Both occupied tags are numerically below the empty marker.
- The shared invalid-move path preserves carry from the comparisons instead of executing `STC`: `CMP byte [DI],FFh` yields CF=1 for either occupied tag; `CMP DH,[DI]` yields CF=1 when a candidate remains empty after all directions; and the exhausted mailbox scan's final comparison is LF (0Ah) minus FFh, also CF=1. `.none` and `bad_common` share a one-byte `RET` with no explicit `STC`, saving one byte.
- To retain symmetric scoring with H=7Eh, C=80h, E=FFh, the all-empty board baseline is `83*FFh - 8*(2*FFh-0Dh-0Ah)` = 75h modulo 256. The two starting pairs add `2*7Eh + 2*80h - 4*FFh = 0` modulo 256. v49 therefore explicitly loads BL=8Bh before the final scan so the score accumulator wraps to zero on a draw.
- The one-byte STC removal is offset by the two-byte score-seed load. Expected release size: **191 bytes**, pending NASM assembly and complete DOSBox oracle verification. This is retained as a carry-propagation experiment, not a smaller candidate.
