# Guinness World Records proposal research

Status: **proposal research only**. No title has been approved, and no record is claimed. The current reproducible candidate is the 190-byte v46 complete-game DOS COM; all GWR wording and measurement assumptions below remain provisional.

Research date: 2026-12-27.

## Proposed title

**Smallest fully playable Othello (Reversi) computer game program**

Japanese description: 人間とコンピュータが標準ルールで最後まで対局できる、最小サイズのオセロ（リバーシ）プログラム。

The single measurement would be the complete executable file size in bytes. Interface style, graphics quality, source-code line count, CPU strength, and runtime speed are not record measurements. The current candidate uses a single-byte square code (`'0'` through `'o'`) rather than two-coordinate text input, and displays the board using direct DOS CP437-compatible output bytes; these are part of its exact proposed interaction contract and must be disclosed to Guinness.

## Minimum functional scope proposed for a fair comparison

A qualifying executable must be self-contained and start as a game, not merely accept a pre-arranged board and return one move. It must:

- Start from the standard 8×8 initial position.
- Accept human moves and reject illegal moves.
- Make legal computer moves.
- Apply every required disc flip in all eight directions.
- Handle a forced pass.
- End only when neither side has a legal move.
- Report the winner or a draw using the final disc count.

A text-only interface is sufficient. A strong computer strategy is not required; a deterministic legal-move policy is acceptable. The entire executable file, including embedded strings and tables, must be counted. It must not depend on separately downloaded game data, external code, or a hidden helper program.

## Engineering target

**Development target: 100 bytes for the complete, independently verified game executable.** This is an aggressive internal target, not a Guinness requirement or an achieved result. Any reduction must retain the complete-game functional checklist above. A selector, shared fragment, preloaded routine, or executable that relies on missing caller code cannot count toward the 100-byte target.

Current first playable DOS COM candidate: 511 bytes in the NASM build at commit `b3d3c72` (its runtime differential test failed because the test harness still decoded the previous binary cell encoding; that candidate is not marked verified). Earlier fully tested candidate: 577-byte DOS COM at workflow run `52036224371`, which passed a complete match test but did not yet cover the forced-pass fixture. The 100-byte goal is therefore still unachieved.

## Proposed implementation profile


The current engineering target is a single-file Intel 8086 DOS COM executable assembled with NASM. This is a candidate platform, not a Guinness-approved measurement rule. The exact supported DOS/emulator environment and what is included in the byte count must be confirmed in the official Record Guidelines before an attempt.

The 30-byte v37 move-generation fragment and other move selectors do **not** qualify: they do not constitute a playable game. Only the complete game executable will be submitted for this proposed title.

## Public Guinness precedent found

The public Guinness page for **Smallest chess computer program** lists 354 bytes, achieved by Alejandro García on 23 September 2022. This demonstrates that Guinness has published a computer-program-size title, but it is not a directly comparable Reversi baseline: the game, required functionality, executable format, and measurement rules may differ.

The same public page explicitly warns that records change daily and are not immediately published online, and directs applicants to the logged-in Record Application Search for the full title database. Therefore, 354 bytes must not be described as the current target to beat, and this public search cannot prove that a Reversi/Othello title does not already exist.

## Why a new title may be considered

Guinness states that a record title must be measurable, breakable, standardisable, verifiable, based on one variable, and substantially different from existing titles. The proposed byte count is objective; a fixed rule set and platform would make attempts repeatable; a released binary, reproducible build, independent rules oracle, and recorded complete games can support verification.

Guinness decides whether the suggested title is sufficiently distinct from any existing computer-game or board-game program title. Acceptance is not guaranteed.

## Application path

1. A parent or guardian should help with the application and account process.
2. Search the logged-in Guinness record database for existing titles such as smallest computer program, smallest chess computer program, and any Reversi/Othello software title.
3. If no matching title is available, submit the proposed new title through Guinness's official application flow.
4. Do not make a record attempt or describe any build as a world record until Guinness has accepted the title and supplied its Record Guidelines.
5. Follow those guidelines exactly. They control the final functional scope, executable measurement, witnesses, video, and other evidence.

Official links:
- Record title criteria: https://www.guinnessworldrecords.com/records/what-makes-a-guinness-world-records-record-title
- Existing small chess program entry: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- How to apply: https://www.guinnessworldrecords.com/contact/application-enquiry
- FAQs: https://www.guinnessworldrecords.com/records/faqs
- GWR Kids / parent or guardian application information: https://kids.guinnessworldrecords.com/parents

## Evidence package to prepare after the title is approved

- Exact final COM file, byte count, and SHA-256.
- Complete source code and the exact NASM version and build command.
- A clean rebuild showing identical bytes and hash.
- Independent implementation of Othello rules.
- Differential tests over many reachable positions, including all eight directions, multi-disc flips, pass, and terminal positions.
- Full, unedited recordings of complete games showing the executable being launched and used.
- Independent witnesses and any additional evidence requested in the official guidelines.

The repository's GitHub Actions results and build artifacts are supplementary reproducibility records; they do not replace evidence required by Guinness.


## Current prototype status (2026-12-27)

The current verified complete-game prototype is a **378-byte Intel 8086 DOS COM**. It passed a full DOSBox match against an independent Python rules oracle, including forced passes and final score verification. Its SHA-256 is `b797cf4d5aabd6a001e9a2dd4f18ddeeeeb715ada41f7a4ee0e6356499eb679b`; the reproducible CI run is [52037658499](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52037658499).

The engineering goal is **100 bytes for the complete game**, not the 30-byte move fragment. The 100-byte goal is not a Guinness requirement and is not achieved. The 378-byte prototype is development evidence only, not an official attempt or record claim.


## Prototype progress — 347 bytes (2026-12-27)

The most recent verified complete-game build is v4 at **347 bytes**, SHA-256 `9c8964c25dae4f1b5be4f42f92376132db0dfdf5b1d48aaa30e5180e2733691d`. It completed a DOSBox human-vs-CPU match with 11 forced passes and a 2–51 final score, with the final board compared against an independent rules oracle. CI run: [52038036898](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52038036898).

The current internal target remains 100 bytes for the whole runnable game. No Guinness title has been approved and no official record is claimed.


## Prototype progress — 291 bytes (2026-12-27)

The current best verified complete-game executable is **291 bytes**, DOS 8086 COM v8. SHA-256: `1d6828eb4a7473b1135fc6a90e2f38b9aaeb5548ed24a669faabec9c7f0a3ee1`. GitHub Actions run [52038938181](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52038938181) passed a full DOSBox game against an independent Othello rules oracle, including 11 forced passes and a final score of 2–51.

The internal target remains **100 bytes for the complete playable program**; the current prototype is 191 bytes above that target. Selector fragments are excluded. Guinness has not approved the proposed title and no official attempt or record is claimed.


## Prototype progress — 268 bytes (2026-12-27)

The current verified complete-game executable is **268 bytes**, DOS 8086 COM v12. SHA-256: `dc6a2d234684c464cb4735351e7d7e4c7d02ddc506bdd21a2e378337b9461a56`. GitHub Actions [52040164398](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040164398) passed a DOSBox full match with 11 forced passes, final score 2–51, and independent board verification.

The internal goal is **100 bytes** for the complete playable program; 168 bytes remain to be removed. The proposal is still unapproved by Guinness; no official attempt or record is claimed.


## Prototype progress — 257 bytes (2026-12-27)

The current verified complete-game DOS COM is **257 bytes**, v15. SHA-256: `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`. The DOSBox CI run [52040715797](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040715797) completed a human-vs-CPU match with 11 forced passes, a 2–51 final score, and an independent final-board comparison.

The internal target remains 100 bytes for the entire playable game. The 257-byte prototype is still 157 bytes above that target. This is development progress only: Guinness has not approved the title and no official attempt or record is claimed.


## Prototype progress — 257 bytes (2026-12-27)

The current main-branch candidate is v15 at **257 bytes**, SHA-256 `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`. GitHub Actions [52040715797](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040715797) passed a complete DOSBox match against an independent rules oracle (2–51, 11 forced passes, exact final-board comparison).

A previous v14a image tied at 257 bytes and was independently verified; a later v14 variant was 259 bytes. The complete-game engineering target is 100 bytes; 157 bytes remain to remove. This is still prototype research: Guinness has not approved the title, and no official record is claimed.


## Prototype progress — 254 bytes (2026-12-27)

The current verified complete-game DOS COM is **254 bytes**, v17. SHA-256: `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`. GitHub Actions [52041016267](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041016267) passed a complete DOSBox match with 11 forced passes, a 2–51 final score, and exact independent-board comparison.

The internal engineering target remains 100 bytes for the complete playable executable. The current prototype is 154 bytes above this target. Guinness has not approved the proposed title and no official record is claimed.


## Prototype progress — 254 bytes (2026-12-27)

The latest verified complete-game build at this point is DOS 8086 COM v17, **254 bytes**, SHA-256 `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`. GitHub Actions [52041016267](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041016267) passed a complete match with final score 2–51, 11 forced passes, and exact independent board verification.

The internal complete-game target remains 100 bytes, 154 bytes below the current verified prototype. The record title remains unapproved by Guinness.


## Prototype progress — 248 bytes (2026-12-27)

The current verified complete-game DOS COM is **248 bytes**, v20. SHA-256: `752b539c94819e364ad3f3db2c2526f2532cd319c7273ef216b9faefad5bd9dc`. GitHub Actions [52041621500](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041621500) passed a complete DOSBox match with 11 forced passes, a 2–51 final score, and exact independent-board comparison.

The internal engineering target remains 100 bytes for the complete playable executable. The current prototype is 148 bytes above this target. Guinness has not approved the proposed title and no official record is claimed.


## Prototype progress — 244 bytes (2026-12-27)

The current verified complete-game DOS COM is **244 bytes**, v21. SHA-256: `1acb5e9728c5dd610745f26e81e3947ca466f1eee89ff072e3c99f483c64f44e`. GitHub Actions [52041727499](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041727499) passed a complete DOSBox match with 11 forced passes, a 2–51 final score, and exact independent-board comparison.

The internal engineering target remains 100 bytes for the complete playable executable. The current prototype is 144 bytes above this target. Guinness has not approved the proposed title and no official record is claimed.


## Prototype progress — 243 bytes (2026-12-27)

The current verified complete-game DOS COM is **243 bytes**, v22. SHA-256: `4c49cd4291569d76f489f3f7c57272132ac3daab3df001da6ab34c5088e66c5c`. GitHub Actions [52042026765](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52042026765) passed a full DOSBox match with 11 forced passes, a 2–51 final score, and independent board verification.

v22 saves one byte by removing entry `CLD`; its contract assumes DOS enters the COM program with DF=0. The internal target remains 100 bytes for the complete playable executable. Guinness has not approved the proposed title and no official record is claimed.


## Prototype progress — 242 bytes (2026-12-27)

The current verified complete-game DOS COM is **242 bytes**, v23. SHA-256: `23ab1d0c95b4a4d06afc82602a6e19a294219ead4bca97644d3cc322b8c7ef9d`. GitHub Actions [52042203359](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52042203359) passed a complete DOSBox match with 11 forced passes, a 2–51 final score, and exact independent-board comparison.

v23 uses a relative ray offset and relies on the DOS COM DS=SS segment relationship. The 100-byte internal target remains unachieved. Guinness has not approved the proposed title and no official record is claimed.


## Current verified candidate — 229 bytes (v29, 2026-12-27)

The complete human-vs-CPU release is now **229 bytes**, flat DOS COM for Intel 8086. SHA-256: `677debbc8fbfda31f9049d517bc470c0611925a5322f727973a6deefe284f61c`. GitHub Actions [run 52063045015](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52063045015) passed the NASM build and the full DOSBox verification suite. The test image with file-based input/state-export instrumentation is 464 bytes and is not the candidate being measured.

The verified run covers four independent full-game fixtures:
- CPU win with 11 forced passes (seed 0, 2–51);
- human win (seed 11, 51–13);
- human win with a forced pass (seed 13, 52–12);
- draw (seed 25, 32–32).

The oracle checks exact final boards and pass counts, and the release rejects an initially illegal move. v29 removes one redundant two-byte unconditional jump to the immediately following instruction from v28; all game-state transitions remain unchanged. v28 at 231 bytes is preserved as the previous release.

### Exact candidate boundary and runtime assumptions

The measured artifact is the 229-byte `.COM` release file, including all its executable instructions and embedded direction data. It relies on a DOS COM execution environment and DOS services for character input/output; the project test harness uses DOSBox but the emulator and test oracle are not included in the measured file. The repository must disclose those operating-system/runtime dependencies. Guinness may decide that a different platform or artifact boundary is required; do not claim that the DOS image is independent of DOS.

### Revised evidence inventory

- Exact 229-byte release artifact and SHA-256 above.
- Source: `programs/othello/dos8086/othello_game_v29.asm`; reproducible builder: `programs/othello/dos8086/build-game-v29.sh`.
- Toolchain: NASM 3.01, `bits 16`, `cpu 8086`, flat DOS COM output.
- Reproduction workflow: [52063045015](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52063045015); test oracle: `programs/othello/tests/othello_game_v29_oracle.py`.
- Previous candidate retained: v28, 231 bytes and SHA-256 `625d8db1b64f5b724846edc7cda2f3a4cd5f01737226ae8cc4e7fd7d86e7ce89`.
- Independent witness, video format, and any additional evidence will follow the official GWR evidence checklist only after title acceptance.

The historical 100-byte target remains an internal engineering goal; the current verified result is 229 bytes. Do not describe the proposal as submitted, approved, or certified unless that status is actually granted by Guinness World Records.


## Current verified candidate — 228 bytes (v30, 2026-12-27)

The smallest currently tested complete-game image is 228 bytes, flat DOS COM for Intel 8086. SHA-256: d7b1258d9c275f59eb2094a8b76e7324bd4e6e025c2f6a07c5db9e28761678fd. Source: programs/othello/dos8086/othello_game_v30.asm; builder: programs/othello/dos8086/build-game-v30.sh; NASM 3.01. GitHub Actions run 52064255351 passed the exact v30 build and four complete DOSBox games against the independent rules oracle.

The one-byte saving over v29 is the exit sequence: v29 used two-byte INT 20h; v30 uses one-byte RET to return to offset 0000h in the DOS COM PSP, where the terminate stub resides. This depends on the DOS COM startup stack/PSP convention. It is explicitly part of the runtime contract and is not a generic executable exit method.

The 463-byte instrumented test image is not the candidate. Exact test outcomes remain: CPU win, human win, human win with forced pass, draw; final boards/pass counts match the independent oracle and invalid opening moves are rejected. The v29 (229 B) and v28 (231 B) release images are retained as history. The Guinness title remains unapproved, and no application has been submitted.


## Current verified candidate — 224 bytes (v32, 2026-12-27)

The smallest currently tested complete-game image is **224 bytes**, flat DOS COM for Intel 8086. SHA-256: `29d3fad86e51f15f7abd9c898a7617a7c61528348ef3b2015bd6d4462b3cafa3`. Source: `programs/othello/dos8086/othello_game_v32.asm`; builder: `programs/othello/dos8086/build-game-v32.sh`; NASM 3.01. GitHub Actions [run 52066163896](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066163896) passed the dedicated full-game build and DOSBox verification.

The v31 saving moved the candidate-scan pointer increment into the shared invalid-move path (226 bytes). The v32 saving then shares the two-byte carry-return sequence between invalid-candidate and end-of-scan paths (224 bytes). The invalid-candidate path advances DI before falling through; the exhausted scan jumps directly to the same carry-return label without advancing it.

Four full-game fixtures matched the independent oracle exactly: CPU win, two human wins (one forced pass), and a draw. Both final-board state and pass counts were checked. The 459-byte test-only image is instrumented and is not the candidate. v30 228B, v29 229B and v28 231B remain historical releases. Guinness has not approved the title or measurement protocol.


## Current verified candidate — 190 bytes (v46, 2026-12-27)

The smallest currently verified complete Othello game in this repository is **190 bytes**, a flat Intel 8086 DOS COM file. SHA-256: `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`. Source: `programs/othello/dos8086/othello_game_v46.asm`; release builder: `programs/othello/dos8086/build-game-v46.sh`; NASM `-f bin`. Original full-game verification: [GitHub Actions run 52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467), job 160961019204.

The player enters a single byte identifying one of the 64 board squares: `'0'` through `'o'`. The program displays the 8×8 board as direct one-byte console output using DOS CP437-compatible glyph values. The CPU chooses the first legal move in scan order. The game applies eight-direction flips, rejects illegal moves, handles forced passes, terminates when neither side can move, and outputs the winner/draw marker. This is a full human-vs-CPU game, not a move-selector component.

The test-only image is 440 bytes and includes DOS file input/result-dump instrumentation; it is **not** the 190-byte measured executable. The oracle checked all 256 input byte values, the 64 accepted square codes, AAM/AAD conversion, direct output bytes, and four complete games against an independent Python rules engine. The game tests cover a CPU win, human wins, a forced pass and a draw, with exact final-board and pass-count comparison.

Runtime boundary: the 190-byte image is a DOS COM program and relies on DOS startup conventions and DOS console services. It is not independent of an operating system. Guinness must decide whether this execution environment, single-byte move interface and direct console-output scheme fit the accepted title and measurement rules. The older coordinate-input v32 build (224 bytes) remains a historical candidate; the new input convention is a material interface simplification and must be described rather than hidden.
