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


## 2026-12-27 — Complete game v29: 229 bytes (verified)

- Source: `dos8086/othello_game_v29.asm`; builder: `dos8086/build-game-v29.sh`.
- Baseline: verified v28, 231-byte DOS 8086 COM.
- Change: removed the two-byte unconditional `jmp .movehuman` immediately before the `.movehuman` label. The fall-through path already entered that exact next instruction; no state or flag was changed.
- Release image: **229 bytes**, two bytes (0.87%) smaller than v28.
- SHA-256: `677debbc8fbfda31f9049d517bc470c0611925a5322f727973a6deefe284f61c`.
- Test-only instrumented image: 464 bytes; not used for the release measurement.
- GitHub Actions run [52063045015](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52063045015), job `160980303788`, succeeded.
- DOSBox and the independent Python rules oracle passed four full games:
  - Seed 0: X 2–51 O, 11 passes; CPU win.
  - Seed 11: X 51–13 O, no passes; human win.
  - Seed 13: X 52–12 O, one pass; human win.
  - Seed 25: X 32–32 O; draw.
- Final boards and pass counts matched the independent oracle in all four cases, and an initially illegal move was rejected.
- This is an engineering measurement reproduced by CI, not a Guinness-certified record. Official title acceptance, platform rules, and measurement boundary remain undecided by Guinness.


## 2026-12-27 — Complete game v30: 228 bytes (verified)

- Source: programs/othello/dos8086/othello_game_v30.asm; builder: programs/othello/dos8086/build-game-v30.sh.
- Baseline: v29, a verified 229-byte DOS 8086 COM full game.
- Change: replace the two-byte INT 20h termination instruction with one-byte RET. In a DOS COM process, the startup stack return address is offset 0000h and the PSP begins with the DOS terminate stub (INT 20h); the RET therefore exits through the declared COM startup contract.
- Release image: 228 bytes, one byte (0.44%) smaller than v29.
- SHA-256: d7b1258d9c275f59eb2094a8b76e7324bd4e6e025c2f6a07c5db9e28761678fd.
- Test-only instrumented image: 463 bytes; not included in the release measurement.
- GitHub Actions run 52064255351, job 160984114978, succeeded.
- DOSBox + independent oracle passed the same four complete games: seed 0 CPU win with 11 passes; seed 11 human win; seed 13 human win with one pass; seed 25 draw. Exact final boards and pass counts matched, and an initially illegal move was rejected.
- The RET exit is valid specifically under the DOS COM PSP/stack contract; it is not a generic flat-binary termination method. The measured COM depends on DOS services for I/O.
- v29 (229 B) and v28 (231 B) remain reproducible historical candidates. No Guinness application has been submitted and no record has been certified.


## 2026-12-27 — Complete game v31: 226 bytes (verified)

- Source: `dos8086/othello_game_v31.asm`; builder: `dos8086/build-game-v31.sh`.
- Change: move `inc di` from the scan retry block into the shared invalid-candidate `.bad` path, allowing `jc .scan` and eliminating the separate retry jump.
- Exact release: 226 bytes; test-only instrumented image 461 bytes.
- GitHub Actions run [52065915432](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52065915432) passed all four full games against the independent oracle: CPU win (seed 0, 11 passes), human wins (seeds 11 and 13; seed 13 includes a forced pass), draw (seed 25). Final boards and pass counts matched; illegal opening move rejected.

## 2026-12-27 — Complete game v32: 224 bytes (verified)

- Source: `dos8086/othello_game_v32.asm`; builder: `dos8086/build-game-v32.sh`.
- Change: share the two-byte `stc; ret` path for both scan exhaustion and invalid candidates. The invalid path alone increments DI before falling through; scan exhaustion jumps directly to the shared carry-return label.
- Exact release: **224 bytes**; test-only instrumented image 459 bytes.
- SHA-256: `29d3fad86e51f15f7abd9c898a7617a7c61528348ef3b2015bd6d4462b3cafa3`.
- GitHub Actions run [52066163896](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066163896) passed; profile comparison run [52066163677](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066163677) passed.
- Full DOSBox/oracle fixtures: seed 0 CPU win (2–51, 11 passes); seed 11 human win (51–13, 0 passes); seed 13 human win (52–12, 1 pass); seed 25 draw (32–32, 0 passes). Exact final boards and pass counts matched; invalid opening move rejected.
- Total reduction from v30: 4 bytes (1.75%); v32 is 7 bytes (3.04%) below v28.
- The test-only image includes file input and result-export instrumentation and is not the measured 224-byte release.


## 2026-12-27 — Othello v46: 190-byte complete game (verified)

- Source: `dos8086/othello_game_v46.asm`; release builder: `dos8086/build-game-v46.sh`; test builder: `dos8086/build-game-v46-test.sh`.
- Release executable: **190 bytes**, flat DOS COM, 8086 instruction set only, assembled by NASM `-f bin`.
- SHA-256: `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`.
- Test-only instrumented build: **440 bytes**; it includes DOS file input and result export for automated verification and is not the measured release file.
- Reproduction and original oracle verification: GitHub Actions [run 52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467), job 160961019204. It printed the 190-byte file size and matching SHA-256, then passed the v46 full-game oracle and all-byte input-map checks.
- Functional contract: standard 8×8 Othello initial position; human-versus-deterministic-first-legal-move CPU; one-byte human square code `'0'` through `'o'` (64 legal square codes); eight-direction flipping; rejects out-of-range and illegal input; forced pass; ends when neither side has a legal move; winner/draw output.
- The oracle checks all 256 possible input-byte values, accepted square-index and mailbox-pointer mapping, AAM/AAD index conversion, direct CP437 output assumptions, and four complete games. Test fixtures include a CPU win with 11 forced passes, two human wins (one with a forced pass), and a draw. It compares the exact 8×8 final board and pass count to an independent Python rules engine.
- The release uses DOS COM startup and DOS console services (INT 29h/direct console input). It is not a bare-metal/no-OS executable. Its 440-byte test build has DOS file-I/O instrumentation and must never be counted as the release.
- v46 supersedes v32 (224 B), v31 (226 B), v30 (228 B), v29 (229 B) and v28 (231 B) as the smallest currently verified complete-game candidate in this repository. The old versions remain in history for reproducibility.
- Guinness title approval and evidence requirements remain pending; this is an engineering result, not an official Guinness certification.


## 2026-12-27 — NASM optimization matrix for complete game v46

The 190-byte v46 complete game was rebuilt with four NASM optimization profiles. Each profile's standalone release was paired with an instrumented test image and passed the same independent DOSBox/Python full-game oracle before the release size was recorded.

- Toolchain: NASM 3.01, 8086 instruction set, `-f bin`.
- Verification: GitHub Actions [run 52086933433](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52086933433), job 161056443052.
- All profiles passed the 256-byte input-map check, square conversion checks, and four full games covering both winners, a draw, and forced-pass scenarios. Exact final boards and pass counts matched the independent Python oracle.

| NASM profile | Release size | SHA-256 | Result |
|---|---:|---|---|
| default | **190 B** | `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18` | PASS |
| `-O0` | 194 B | `53fae3a83d16687cd751a02f99b0f58ce96fa280cc870c18624336c15a77ab4f` | PASS |
| `-O1` | 244 B | `2abd96911b7886d67143457cff450214ccca1cfc7449c493c880543df616d2e2` | PASS |
| `-Ox` | **190 B** | `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18` | PASS |

For this program and NASM 3.01, `-Ox` produces a byte-identical image to the default profile. `-O0` is 4 bytes larger and `-O1` is 54 bytes larger. This matrix is evidence for this specific source, assembler, and behavior contract; it is not a universal ranking of NASM optimization flags. The 440-byte instrumented images are test harness artifacts and are excluded from the release counts.

## 2026-12-28 — Full-board terminal regression (verified)

- Added deterministic oracle seed 1. It terminates with **64 occupied squares**, X 25–O 39, after 3 forced passes.
- The release COM ran under DOSBox and was compared with the independent Python oracle. Exact final board, pass count, and winner marker matched.
- This exercises the case where both terminal `find` calls exhaust the empty-square scan without calling `try`. The score routine remains correct because the last actual move's eight-direction scan leaves BX at `0Bh`; later no-empty scans do not modify BX.
- GitHub Actions run [52307787678](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52307787678), job 161770441246, passed the 190-byte size assertion, release SHA-256 assertion, 440-byte test-image assertion, all input/conversion checks, and five complete games.
- Release size and SHA-256 are unchanged: **190 bytes**, `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`.
- No reduction is claimed from this verification work.

## 2026-12-28 — Complete game v47: 188 bytes (verified)

- Source: `dos8086/othello_game_v47.asm`; builders: `dos8086/build-game-v47.sh` and `dos8086/build-game-v47-test.sh`.
- Baseline: verified v46, 190-byte DOS 8086 COM.
- Change: reorder the inner ray comparison. Test opponent first and continue; then test own side and fall through directly to `.found`; otherwise jump to the next direction. This removes the unconditional `jmp .ray` previously required after the two conditional branches.
- Release image: **188 bytes**, 2 bytes (1.05%) smaller than v46.
- SHA-256: `8991b8336dd489455297b7367c8475153c41f28933834c93cb84597ec4b7a610`.
- Instrumented test image: 438 bytes; not counted as the release.
- NASM 3.01 default and `-Ox` produced byte-identical 188-byte release images and matching SHA-256.
- Both default and `-Ox` release images passed five full DOSBox games against the independent Python Othello oracle: CPU win, two human-win outcomes, draw, forced-pass cases, and a full 64-disc terminal board. All final boards, winner markers, and pass counts matched.
- GitHub Actions [run 52309644858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52309644858), Othello regression job 161776703195, reran the v47 release/default/-Ox and all five complete-game fixtures successfully.
- At the v47 milestone, the complete-game minimum was **188 bytes**; v51 later superseded it at 184 bytes. The 30–47 byte fragments remain move selectors and are not complete games.
- No Guinness title or record is claimed; formal title approval and evidence rules remain pending.

## 2026-12-28 — v48 direction-register alternate: no size reduction

- Source: `dos8086/othello_game_v48.asm`; built from the verified v47 candidate.
- Hypothesis: replace `xchg ax,bp / inc bp / mov bx,bp` with `inc ax / xchg ax,bx / mov bp,bx`, expecting one byte to be saved.
- NASM 3.01 measured **188 bytes**, exactly the same as v47. The hypothesis was rejected as a size improvement.
- Reason: on 8086, both `xchg ax,bp` and `xchg ax,bx` use one-byte accumulator-register opcodes. The replacement has the same total instruction length after accounting for the increment and register copy.
- v48 SHA-256: `a0e684a8eb3a2480dd3b8bcee1790c33324755b01c3e3f997d1b5d23806ed61e`; default and `-Ox` outputs are byte-identical.
- The default and `-Ox` 188-byte v48 images both passed the same five complete DOSBox/Python oracle games, including the full-board ending. GitHub Actions [run 52309644858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52309644858), Othello regression job 161776703195, succeeded.
- v48 is retained as a verified same-size alternative, not promoted over v47. At that point the complete-game minimum remained **188 bytes**; v51 later reduced it to 184 bytes.

## 2026-12-29 — Complete game v49: 188-byte alternate (no reduction)

- Source: `dos8086/othello_game_v49.asm`; built from v47.
- Experiment: use the terminal DI pointer for a reverse score scan via `XCHG SI,DI; STD; MOV CL,83` instead of loading the immediate start address.
- Measured release size: **188 bytes**, equal to v47. The replacement is not shorter: `XCHG SI,DI` is 2 bytes and `STD` is 1 byte, matching the 3-byte `MOV SI,imm16` it replaces.
- The change also leaves the direction flag set after the score loop, so it is not preferable to v47 even though the two builds passed the five-game oracle.
- SHA-256: `1411906f4a6fb6ebdc40be06abc1d61590b8fbf6009674e46a697f1e05b436db`; default and `-Ox` outputs are byte-identical.
- Five full DOSBox games passed for both default and `-Ox`, including the full-board ending; CI run [52409406100](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52409406100), job 162117423230.
- v49 is retained as a measured no-win experiment and is not promoted.

## 2026-12-29 — Complete game v50: 186 bytes (verified)

- Source: `dos8086/othello_game_v50.asm`; builders: `build-game-v50.sh` and `build-game-v50-test.sh`.
- Change: replace the 4-byte `CMP AL,63 / JA` range branch with `AND AL,63` after the existing `SUB AL,'0'`. The preferred existing printable square keys `0`–`o` keep their mapping; other bytes alias modulo 64. The move validator still rejects occupied squares and moves with no bracketed ray.
- Release image: **186 bytes**, 2 bytes below v47 and 4 bytes below v46.
- SHA-256: `2428a0d3ad224e863244c908433df8fb4c2234e07ad00581ccb9f78ed14066c0`; default and `-Ox` builds are byte-identical.
- Both variants passed five complete DOSBox games against the independent Python Othello oracle, including both winners, forced passes, draw, and a full 64-disc ending. The oracle checks all 256 possible input-byte aliases and board-pointer bounds.
- Instrumented test image: 438 bytes; excluded from the release measurement.

## 2026-12-29 — Complete game v51: 184 bytes (current verified minimum)

- Source: `dos8086/othello_game_v51.asm`; builders: `build-game-v51.sh` and `build-game-v51-test.sh`.
- Change: replace `SUB AL,'0' / AND AL,63` with the single `AND AL,63`. The preferred printable alphabet is `@`–`~` for squares 0–62 and `?` for square 63. All other input bytes alias by their low six bits; standard Othello move legality remains enforced.
- Release image: **184 bytes**, 2 bytes below v50, 4 bytes below v47, and 6 bytes below v46.
- SHA-256: `6b4a49a1e8ad816a0892e5b531f1e43b42e3142767f70b2b1002ea4f0786b917`; NASM 3.01 default and `-Ox` produced byte-identical outputs.
- Both release images passed five full DOSBox games against the independent Python rules oracle in `low6` mode. All final boards, pass counts, winner markers, forced passes, draw, and the full-board terminal case matched.
- The oracle also checked every possible input byte for a valid 0–63 square mapping and checked the 64 preferred printable keys form a complete one-to-one map.
- Instrumented test image: 434 bytes; excluded from the release measurement.
- GitHub Actions [run 52409406100](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52409406100), Othello regression job 162117423230, passed every step.
- At the v51 milestone, the complete-game minimum was **184 bytes**; v52 later reduced it to 183 bytes. The 30–47 byte selector fragments are separate components, not complete games.
- Guinness title approval and certification are not claimed.

## 2026-12-29 — Complete game v52: 183 bytes (current verified minimum)

- Source: `dos8086/othello_game_v52.asm`; builders: `build-game-v52.sh` and `build-game-v52-test.sh`.
- Change: accumulate the board score while the 80-byte text-board rendering loop is already visiting `board+11` through `board+90`. Initialize BL to `0x88` (the three fixed `0x7f` bytes at `board+8..10`, plus the historical `0x0b` bias), then add each rendered byte. This replaces the separate 83-byte terminal score scan.
- The move search uses BL for ray deltas, so the accumulated BX is pushed before `find` and restored at the two exits (`.movehuman` and `.over`). POP preserves the flags from `find`, so the existing ZF-based human/CPU dispatch is retained.
- The independent oracle now has a `running` score contract and checks the test image's saved byte against `(0x0b + sum(board[8:91])) & 0xff`, in addition to exact final board, pass count, and winner checks.
- Release image: **183 bytes**, 1 byte below v51 and 7 bytes below v46.
- SHA-256: `47f5575b5780ac2059c5b582024bb1f0e855d3b719f78b99cb7bd907b8d0009f`; NASM 3.01 default and `-Ox` are byte-identical.
- Both release images passed five full DOSBox games in `low6` input mode and `running` score mode: CPU win, two human wins, draw, forced passes, and a full 64-disc ending. The score-byte, final-board, pass-count, and winner oracles all passed.
- Instrumented test image: 433 bytes; excluded from release size.
- GitHub Actions [run 52410383531](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52410383531), Othello regression job 162120689817, passed every step.
- Current complete-game minimum in this repository: **183 bytes**. The 30–47 byte selector fragments remain separate components, not complete games.
- Guinness title approval and certification are not claimed.

## 2026-12-29 — v53 counted-ray experiment rejected (183 bytes)

- Source: `dos8086/othello_game_v53.asm`; builders: `build-game-v53.sh` and `build-game-v53-test.sh`.
- Hypothesis: replace the 9-byte direction table's terminator and `INC BP / JZ` pair with an 8-byte table plus a CL-only direction counter.
- Actual release size: **183 bytes**, identical to v52. The saved sentinel byte and ray-adjust instructions are offset by the counter setup and its 8086 encoding cost: `DEC CL` is a two-byte `FE /1` instruction, unlike the one-byte `DEC r16` encoding.
- Functional defect: `find` uses CL as the remaining empty-square count for `REPNE SCASB`. The v53 `MOV CL,8 / DEC CL` sequence overwrites that count. After the first failed empty-square candidate, `find` resumes with CL=0 and stops scanning the remaining squares. CH cannot be cleared for a 16-bit `LOOP` because it carries the probe/apply mode flag.
- The candidate is therefore not a complete playable game and is not accepted, despite its measured 183-byte image. Keep v52 as the current verified complete-game minimum.
- Default release SHA-256: `0d0f70efdcb05b5820d214cfcf474b0611deba36ae87c1ea1bcc2532579bb395`; default instrumented test image SHA-256: `7391e8fc6f90d52c46c44bd3586ba47f096589780214a8873bae9d53b3454c19`.
- CI remeasures both default and `-Ox` images and treats the expected oracle failure (`seed 0`) as a negative regression test; v53 is excluded from the verified candidate registry.
