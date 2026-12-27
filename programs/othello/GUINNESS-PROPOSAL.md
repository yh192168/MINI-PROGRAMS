# Guinness World Records proposal research

Status: **proposal research only**. No title has been approved, and no record is claimed.

Research date: 2026-12-27.

## Proposed title

**Smallest fully playable Othello (Reversi) computer game program**

Japanese description: 人間とコンピュータが標準ルールで最後まで対局できる、最小サイズのオセロ（リバーシ）プログラム。

The single measurement would be the complete executable file size in bytes. Interface style, graphics quality, source-code line count, CPU strength, and runtime speed are not record measurements.

## Current verified complete game — 2026-12-27

The latest verified complete-game candidate is DOS 8086 COM **v46 at 190 bytes**. SHA-256: `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`. Test-image SHA-256: `d1e7e959e0720e9f2e84e122714b309b69cce75f71a14ea10d4006ee8faa3701`. GitHub Actions run [52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467) completed successfully. NASM built candidates v28–v47; the independent DOSBox oracle passed full matches for each, including CPU wins, human wins, draws, forced passes, illegal-move rejection, exact final-board equality and pass-count equality. v46 additionally exports and verifies the terminal BX score-seed invariant.

This is the smallest complete-game size verified in this project so far. It is **not** a Guinness record claim. The proposed title remains unapproved and official measurement/evidence rules have not been issued. The internal 100-byte goal remains a development target only.

v47 also passed the full-game oracle but assembled to 191 bytes, so it was removed as larger than v46. v48 was removed because its `DEC CH` replacement is the same two-byte length as `MOV CH,DL` and saves no bytes.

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


## Verified reduction through v47 — 2026-12-27

GitHub Actions run [52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467) assembled candidates v28–v47 and passed each complete DOSBox oracle. The latest project minimum is **v46 at 190 bytes**, SHA-256 `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18`. v47 also passed but measured 191 bytes.

The v43–v47 renderer emits internal board values directly as bytes (human 7Eh, empty 7Fh, CPU 80h) and literal CR/LF. The oracle validates the emitted byte stream; actual high-byte glyph appearance remains dependent on DOSBox's VGA font/CP437 display behavior and is not claimed as a tested visual property.

v46's 190-byte result uses the terminal direction-walk invariant BX=000Bh as the seed for the final score accumulator. The test build exports and checks this invariant for each tested outcome. v47's corrected zero-sentinel detection needs `TEST BP,BP`, producing a 191-byte image; it is retained as a tested alternative, not the new minimum.

This remains project verification only. The proposed Guinness title is not approved and no official record is claimed.
