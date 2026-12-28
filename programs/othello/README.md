# Othello / Reversi

**Current complete-game minimum: 183 bytes (v52)** — a DOS 8086 COM that accepts one printable key per move and prints the 8×8 board through DOS console output. The preferred 64-key alphabet is `@` through `~` for squares 0–62 and `?` for square 63; the low six bits of any other input byte alias to a square. Standard Othello legality checks still reject occupied squares and moves that capture nothing. v52 also accumulates the terminal score during board rendering, eliminating the separate final board scan. SHA-256: `47f5575b5780ac2059c5b582024bb1f0e855d3b719f78b99cb7bd907b8d0009f`. The 433-byte test build is instrumentation only. The smaller 30–47-byte selector fragments documented below are not full games.

Status: playable human-vs-CPU terminal game, readable reference engine, and independently tested size candidates. The original Linux text-protocol selector measured 1,000 bytes. The smallest verified standalone DOS COM candidate with an explicit NO_MOVE result is **47 bytes** (v30; requires ES=DS and DF=0; v24 was 54 bytes). A **45-byte v32 fast path** is available when the caller guarantees at least one legal move, and a **42-byte v33 micro-profile** when the first empty square found by the mailbox scan is already legal, while the smallest candidate retaining explicit PASS-versus-END reporting is **115 bytes** (v2). The 30-byte v37 inline fall-through fragment is the smallest measured Othello code blob, but it is not a callable routine or standalone executable: the caller must preload the scan registers and direction pointer, jump to its entry at offset 8, and continue execution immediately after the blob. The 31-byte v36 callable payload and 47-byte v30 standalone COM remain distinct functional profiles. Separate caller-prepared payloads are 52 bytes (v18) and 48 bytes (v19); they are not standalone COM programs. The corrected v20 caller-prepared payload is 49 bytes; v22 (56 bytes) failed a multi-disc ray test and v23 (57 bytes) fixes that scan logic. These selector profiles are not complete interactive games. A previous complete human-vs-CPU text-mode DOS 8086 COM game was v32 at 224 bytes (SHA-256 `29d3fad86e51f15f7abd9c898a7617a7c61528348ef3b2015bd6d4462b3cafa3`). v46 introduced compact direct-console board output; v47 removed an unconditional ray-loop jump; v50 shortened input conversion by accepting modulo-64 aliases; v51 removed the ASCII subtraction; v52 merged board rendering with score accumulation to remove the final rescan. It remains a DOS COM executable and uses DOS console services; no Guinness title or record is claimed.

## Complete game size history

| Version | Bytes | Change | SHA-256 |
|---|---:|---|---|
| v52 | **183** | Accumulates score while rendering; removes the separate terminal 83-byte score scan | `47f5575b5780ac2059c5b582024bb1f0e855d3b719f78b99cb7bd907b8d0009f` |
| v51 | 184 | Replaces subtract-and-range handling with a low-six-bit square encoding | `6b4a49a1e8ad816a0892e5b531f1e43b42e3142767f70b2b1002ea4f0786b917` |
| v50 | 186 | Removes the range branch; subtracts ASCII '0' then masks to six bits; complete game, original preferred keys preserved | `2428a0d3ad224e863244c908433df8fb4c2234e07ad00581ccb9f78ed14066c0` |
| v49 | 188 | Reverse score scan using terminal DI; same size as v47, not promoted | `1411906f4a6fb6ebdc40be06abc1d61590b8fbf6009674e46a697f1e05b436db` |
| v48 | 188 | Alternate direction-register setup; same size as v47 | `a0e684a8eb3a2480dd3b8bcee1790c33324755b01c3e3f997d1b5d23806ed61e` |
| v47 | 188 | Reorders ray comparisons so a successful bracket falls through to flip handling; removes unconditional jump | `8991b8336dd489455297b7367c8475153c41f28933834c93cb84597ec4b7a610` |
| v46 | 190 | Direct CP437 board output and one-byte input; complete game and oracle-tested | `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18` |
| v32 | 224 | Shares failed-move and end-of-scan carry-return code; full game CI passed | `29d3fad86e51f15f7abd9c898a7617a7c61528348ef3b2015bd6d4462b3cafa3` |
| v31 | 226 | Moves scan pointer advance into the shared invalid path; full game CI passed | `b66fc975e6f59d559e6ffa8c96dfd50b3f25b4e035c9a33e4d88a4d2f96819cc` |
| v30 | 228 | Replaces two-byte INT 20h with one-byte RET to DOS COM PSP termination stub; full game CI passed | `d7b1258d9c275f59eb2094a8b76e7324bd4e6e025c2f6a07c5db9e28761678fd` |
| v29 | 229 | Removes redundant fall-through jump; verified in full game CI | `677debbc8fbfda31f9049d517bc470c0611925a5322f727973a6deefe284f61c` |
| v28 | 231 | Previous verified release | `625d8db1b64f5b724846edc7cda2f3a4cd5f01737226ae8cc4e7fd7d86e7ce89` |

v52 verification: NASM 3.01 default and `-Ox` both produced the same 183-byte executable and SHA-256. Both release images passed five complete DOSBox games in `low6` mode, including a full 64-disc terminal board. The independent oracle also compared the test image's saved running-score byte against the sum of the 83-byte score interval plus the 0x0b bias. GitHub Actions [run 52410383531](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52410383531), Othello regression job 162120689817, succeeded. Release SHA-256: `47f5575b5780ac2059c5b582024bb1f0e855d3b719f78b99cb7bd907b8d0009f`; instrumented test image: 433 bytes.
v53 is retained only as a rejected 183-byte experiment. Its 8-direction table is one byte shorter, but the counter setup and update cost cancel the table saving. More importantly, `DEC CL` overwrites the remaining-square count that `find` passes to `REPNE SCASB`; after the first invalid empty square, the scan count is exhausted and the game stops searching. The 8086 `DEC CL` encoding is two bytes, while the one-byte `DEC r16` form cannot be used because CH holds the probe/apply mode flag. CI asserts the 183-byte measurement and confirms the default and `-Ox` candidates fail the first full-game oracle case for this exact register-contract violation. The v52 183-byte game remains the verified minimum.

v51 verification: NASM 3.01 default and `-Ox` both produced the same 184-byte executable and SHA-256. Both binaries passed five complete DOSBox games against the independent Python rules oracle in the `low6` input mode, including a full 64-disc terminal board. The preferred keys map `@`–`~` to squares 0–62 and `?` to square 63; the oracle also checks all 256 possible input bytes map within the 64-square board. GitHub Actions [run 52409406100](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52409406100), Othello regression job 162117423230, succeeded. Release SHA-256: `6b4a49a1e8ad816a0892e5b531f1e43b42e3142767f70b2b1002ea4f0786b917`; instrumented test image: 434 bytes.

v50 verification: default and `-Ox` both produced 186-byte executables, SHA-256 `2428a0d3ad224e863244c908433df8fb4c2234e07ad00581ccb9f78ed14066c0`. Both passed five complete DOSBox/Python games with the offset64 input alphabet. This preserves the preferred `0`–`o` square keys while allowing other input bytes to alias modulo 64.

v49 is a verified 188-byte alternate, not a size reduction. Its reverse scan uses `XCHG SI,DI` (two bytes) and `STD` (one byte), the same three-byte total as `MOV SI,imm16`; it also leaves DF set at exit, so it is not preferred. Both default and `-Ox` passed all five games. SHA-256: `1411906f4a6fb6ebdc40be06abc1d61590b8fbf6009674e46a697f1e05b436db`.

v47 verification: NASM 3.01 default and `-Ox` both produced the same 188-byte executable and SHA-256.

v48 is a verified same-size alternative (188 bytes), not a reduction. Its attempted `XCHG AX,BP` to `XCHG AX,BX` substitution did not reduce size because both instructions have one-byte encodings on 8086. Default and `-Ox` both passed the five-game oracle; SHA-256: `a0e684a8eb3a2480dd3b8bcee1790c33324755b01c3e3f997d1b5d23806ed61e` ([CI run 52309644858](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52309644858)). Both binaries passed five complete DOSBox games against the independent Python rules oracle, including a full 64-disc terminal board. GitHub Actions [run 52308668106](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52308668106), job 161773398623. Release SHA-256: `8991b8336dd489455297b7367c8475153c41f28933834c93cb84597ec4b7a610`; instrumented test image: 438 bytes.

v46 verification: original candidate and full-game oracle passed in [run 52056993467](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52056993467). The current dedicated workflow `.github/workflows/othello-game-8086-v46.yml` rebuilds the 190-byte release and 440-byte instrumented test image. The oracle checks all 256 input byte values, 64 square encodings, AAM/AAD conversion, CP437 output assumptions, and five complete games including a zero-empty-square ending (both winners and draw), final boards and pass counts. v32 (224 B), v31 (226 B), v30 (228 B), v29 (229 B) and v28 (231 B) remain historical releases.

### NASM optimizer matrix (v46, verified)

The same standalone complete game was assembled with NASM 3.01 using four optimization profiles. **Every candidate passed the same four-game DOSBox/Python oracle before its size was compared** ([CI run 52086933433](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52086933433)).

| Profile | Bytes | SHA-256 |
|---|---:|---|
| default | **190** | `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18` |
| `-O0` | 194 | `53fae3a83d16687cd751a02f99b0f58ce96fa280cc870c18624336c15a77ab4f` |
| `-O1` | 244 | `2abd96911b7886d67143457cff450214ccca1cfc7449c493c880543df616d2e2` |
| `-Ox` | **190** | `859424204e74e5b5f050910c643fca10a37fe8f5f395c3cbef47974072250b18` |

For this source, NASM's `-Ox` output is byte-identical to default. The stronger-sounding `-O1` option is 54 bytes larger, demonstrating why each assembled output must be measured and tested rather than inferred from the option name.

## Minimum-size candidates

| Candidate | Bytes | Contract | SHA-256 |
|---|---:|---|---|
| DOS 8086 COM v30 | **47** | Standalone COM; ES=DS, DF=0; same 10×10 mailbox contract; flag-directed loop | `25ca71f0264309ead566b00476f8fc5917eff90e8473d098d37c6f993a80052b` |
| DOS 8086 COM v33 | **42** | First empty square found in row-major scan must itself be legal; no fallback/no NO_MOVE; ES=DS, DF=0 | `7a236eb0826cdf2dad6253b4329e97540df13b2336d96d23a669ede2a312a177` |
| DOS 8086 COM v34 | 42 | Same first-empty-legal precondition; direct `[DI+BP]` accesses; requires SS=DS | `2170f418924a4bb862c1ceeed85c8f8993b8a26070b1177d76c338d943e36770` |
| DOS 8086 payload v35 | **39** | Not standalone; caller preloads SI with embedded direction table; first empty square must be legal | `d397c5ad2c1f3be4db992760cfe516e0d7fc54b45f22d66e6d905b5b111c80a0` |
| DOS 8086 inline fragment v37 | **30** | Not callable; caller preloads AL/CX/DI/SI, jumps to offset 8; falls through after blob; first empty square must be legal | `7ee2f20d24d0d8e1d8735bbcf97a2a70de0f8f397f1d14940c2b11108c42f5a2` |
| DOS 8086 payload v36 | 31 | Callable raw payload; caller preloads AL/CX/DI/SI; first empty square must be legal | `b2c4bec30a2190a36c54084df540105ccc49d05ef7db3c93cccd37091bb2fe9f` |
| DOS 8086 COM v32 | 45 | Caller guarantees at least one legal move; no NO_MOVE result; same 10×10 mailbox, ES=DS, DF=0 | `86a850d854be055aa6ab13d91fa5fbae8c0bafbf97c2d526b988a7ea880ff14e` |
| DOS 8086 COM v31 | 47 | Same-size alternative; TEST-based opponent check | `b66fc975e6f59d559e6ffa8c96dfd50b3f25b4e035c9a33e4d88a4d2f96819cc` |
| DOS 8086 COM v29 | 49 | Standalone COM; ES=DS, DF=0; 10×10 signed mailbox; DI points one byte past the move; 1064h = NO_MOVE | `856ac4a9e0605e3cbcaf9774edeb068b00a271457c785f32e6c7a7e6ea2252a4` |
| DOS 8086 COM v28 | 50 | Standalone COM; same 8086 mailbox contract; direct memory comparisons | `65e81c08d4bbd150f0700f47d32ecbf09ca32f70365f07aa86e8a3a2576b86e6` |
| DOS 8086 COM v27 | 51 | Standalone COM; same 8086 mailbox contract; BX-based ray pointer | `974570a304a8e679115660e4e6513ed5a60a2847125d7418a2e97fe2fe04d60a` |
| DOS 8086 COM v25 | 52 | Standalone COM; same 8086 mailbox contract; INC-zero-flag terminator | `62aba238054bc0418ec2b1e7bb920716756c2488c99a364be470e3ac600085b9` |
| DOS 8086 COM v24 | 54 | Standalone COM baseline; same 8086 mailbox contract | `3817b659ef03dfecea8cc8b787774ce0d5f5bf2d3e031044ae7fec0f3969584f` |
| DOS 8086 COM v23 | 57 | Standalone COM; ES=DS, DF=0; 10×10 signed mailbox; DI points one byte past the move; 1064h = NO_MOVE | `a9dace255df585b3bc54e92a8198babebb5804fd81037aa83124f2b85ade4b1c` |
| DOS 8086 COM v21 | 58 | Standalone COM; DF=0; SCASB scan; DI returns legal mailbox address | `fe3ed41276ac3883af31ea4866fc92aa32f62968fd7de2733a0a71168d0e8021` |
| DOS 8086 COM v22 | 56 | Failed experiment; biased step breaks rays longer than one opponent disc | `853bf0a0030427f06fb31f1c521458bcc6c46703141ce4a2fd67c4370a6d0680` |
| DOS 8086 COM v17 | 58 | Standalone COM; DF=0 required; 10×10 signed mailbox; mailbox offset or 100 for NO_MOVE | `f040877740cf69bc55fe39ac8ce3ab3c26d65c47b2d00bb25dd286afd91e9277` |
| DOS 8086 COM v10 | 67 | 10×10 normalized mailbox; returns mailbox offset for a legal move or 100 for NO_MOVE; no PASS/END distinction | `4d5357d4f9d1e820c0e2d7277ff044e8369bac9f40535de5e8c7f5107cdbbd7e` |
| DOS 8086 COM v9 | 69 | 10×10 mailbox; mailbox offset or 100 for NO_MOVE; counted direction loop | `0bf8e6d71bf9c171073b12db9949d73219d9a94bb80cc27fa7de93f4f27ee799` |
| DOS 8086 COM v8 | 70 | 10×10 mailbox; mailbox offset or 100 for NO_MOVE; end-of-scan pointer is the NO_MOVE code | `df827e34876bbea6fd6d7a23689dccac271706951c646bd36dac9a5a75168e49` |
| DOS 8086 COM v7 | 71 | Linear 100-byte mailbox scan; mailbox offset or 0 for NO_MOVE | `b954a9be92df865e3b7f15ee3397d45823952fb447cd59e9b276d792923ff03c` |
| DOS 8086 COM v6 | 82 | 8×8 scan; mailbox offset or 0 for NO_MOVE | `6b59a68c007be606c8c923272d09ebf11995e76af4f3c2ca3579ef33bcca4bf0` |
| DOS 8086 COM v3 | 83 | 0–63 legal square; 64 for NO_MOVE | `18f274f2cc6a0a1416f60f9e593d19678107628484f4a680008f85686efbf287` |
| DOS 8086 COM v5 | 83 | Signed-cell encoding; 0–63 legal square; 64 for NO_MOVE | `da4bcfa7b9960f85f01000fa68b39539165dcb5dbbc162a0be562fb9a24fdd81` |
| DOS 8086 COM v4 | 85 | Nested row/column scan; v3 contract | `6611783b4bf1b392881b7e5a911c60e800e6f78a5bd0227f28fc3a6ded8fa170` |
| DOS 8086 COM v2 | **115** | 0–63 legal square; 64 PASS; 65 END | `ba39e2d4e18273f5c1636c7cd041c31c187652371fcb255972bf6891d9188af7` |
| DOS 8086 COM v1 | 124 | 0–63 legal square; 64 PASS; 65 END | `569c275d0984f65dd4a43859bac8efcc016de808ef10b207c5790f734135a737` |
| Linux x86-64 compact binary selector | **424** | Static ELF; 16-byte two-bitboard input; one-byte move/PASS/END output; 8-byte direction-descriptor table | `4d11525c61cfe708fabe964499d43091b5a59e27f4bfe4967170cb6d20d5e3d2` |
| Original Linux text protocol | 1,000 | Static ELF; 64 ASCII cells plus side; coordinate/PASS/END output | `a7dba9c91aad64357550a2bbab638dea5cdab81d41bec8e5c0559b737cd3f6ba` |

The 47-byte v30 candidate uses Intel 8086 instructions only, a flat DOS COM image, no runtime library, and a caller-supplied RAM board. It requires ES=DS and DF=0. The caller places a normalized 10×10 mailbox at DS:1000h with empty=1, current player=0, opponent=0x80, and border=2. The program scans the mailbox in row-major order and checks all eight rays. DI returns the address one byte past the first legal square; if no legal move exists, DI reaches 1064h, one byte beyond the mailbox. The caller converts that pointer to the selected square and queries the opposite side when it needs to distinguish PASS from END. The program does not write a move to DS:1200h, apply flips, retain match history, or render the board.

The 58-byte v17 and v21 candidates remain independently verified alternatives. The 56-byte v22 candidate is retained only as a failed experiment. The 115-byte v2 candidate is larger, but preserves a more informative interface: board cells empty=0, current player=1, opponent=2, border=0x0F; output 0–63 is a move, 64 PASS, 65 END. This is the smallest currently verified DOS candidate with explicit PASS/END differentiation.

The 424-byte Linux ELF and DOS COM candidates use different architectures, executable formats, input representations, and calling conventions. Their byte counts are not a like-for-like ranking. The 47-byte v30 candidate is not directly comparable to the Shogi RAM-input generator of the Shogi 145-byte COM: Shogi emits pseudo-legal move pairs, while this Othello program returns one fully legal move index or NO_MOVE from a differently encoded board.

## Smallest complete-game target — DOS 8086 COM

**Target: 100 bytes total for the complete game executable.** This is an engineering goal, not a current size or a Guinness rule. The code must remain one runnable game with human input, CPU replies, flips, pass handling, and end-game result; move-selection fragments do not qualify.

The current complete-game candidate is `dos8086/othello_game_v52.asm`. Unlike the byte-count selector fragments above, it is one complete executable that starts a match, accepts human moves, plays the CPU side, flips discs, handles passes, and reports the result. The interface is text-only.

The target is an Intel 8086 DOS COM file assembled directly by NASM. The full `.COM` file is the measurement unit; code, messages, and embedded tables are included. Runtime board memory is not stored as a separate data file. The CPU strategy is deliberately basic: it chooses the first legal move in row-major order.

Build and test:

```sh
sh programs/othello/dos8086/build-game-v52.sh /tmp/othello-v52.com
sh programs/othello/dos8086/build-game-v52-test.sh /tmp/othello-v52-test.com
python3 programs/othello/tests/othello_game_v46_oracle.py /tmp/othello-v52.com /tmp/othello-v52-test.com low6 running
```

The test runs the assembled COM in DOSBox and compares a complete human-vs-CPU match against an independent Python rules oracle, including the final board, passes, and winner. NASM, DOSBox, and Xvfb are needed for this test target; they are not part of the distributed COM file.

**The verified complete-game size is 183 bytes (v52)**; v51 (184 bytes), v47 (188 bytes), v46 (190 bytes), v32 (224 bytes), v31 (226 bytes), v30 (228 bytes), v29 (229 bytes) and v28 (231 bytes) are preserved as previous releases. The 30-byte v37 fragment is not eligible for this proposed record because it is only a conditional move-search fragment, not a playable game.

See [the Guinness proposal research](GUINNESS-PROPOSAL.md) for the proposed title, measurement boundary, published precedent, and evidence plan. Guinness must approve the title and issue its rules before any attempt can be called official.

## Play a complete game

Build and run the interactive terminal version from the repository root:

```sh
make -C programs othello-play-build
./programs/othello/reference/othello-play
```

You play X (Black); the CPU plays O (White) and selects the lowest-index legal move. Enter coordinates such as `d3`; enter `q` to quit. The game renders the 8×8 board and score, applies all bracketed flips through the reference rules engine, handles forced passes, and reports the final score and winner. The 183-byte v52 DOS COM is the compact complete-game candidate; the 30-byte v37 fragment and 47-byte v30 COM are only move-selection components.

Run the scripted interactive smoke test with `make -C programs othello-play-test`. CI first checks illegal-move rejection and clean quitting, then plays a complete deterministic match against the CPU. An independent Python rules oracle supplies the human moves and checks the final score and winner. This verifies one complete match path, not every possible game tree.

## Behavior

The readable reference implementation uses two 64-bit bitboards, checks all eight directions, applies every bracketed flip, handles forced passes and terminal positions, and exposes a deterministic first-legal-move policy.

The compact Linux binary profile accepts exactly 16 bytes: two little-endian 64-bit bitboards (side to move first, opponent second). It returns one byte: 0–63 for the lowest-index legal square, 64 for PASS, or 65 for END. It uses Linux x86-64 syscalls and no C library or dynamic loader. The final candidate has no ELF section-header table; the ELF header and program header remain so the Linux kernel can load it.

The DOS COM profiles are position selectors only. They do not flip discs, retain match history, render a board, or read files. The caller supplies a normalized mailbox board and consumes a one-byte or one-byte-in-RAM result.

## Verification

- Linux binary selector: independent Python oracle passed 737 positions; the 424-byte image has no undefined symbols and is built as a one-segment static ELF.
- DOS v1/v2 full-result profiles: 737 deterministic game-position checks and 19 explicit direction/ray-length cases passed.
- DOS v3–v5 narrowed profiles: 737 game-position checks and 19 directional cases passed.
- DOS v6–v10 mailbox-offset profiles: 711 game-position checks and 19 directional cases passed.
- DOS v21 and v23 SCASB profiles: 737 game-position checks and 19 directional cases passed; v22 is intentionally recorded as a failed experiment.
- DOS v24–v31 size series: NASM default and `-Ox` images are byte-identical; each verified candidate passed 737 game-position checks and 19 directional/ray-length cases in the standard-library 8086 emulator. v30 and v31 are both 47 bytes; v30 remains the selected build. These profiles stop after the first NO_MOVE result if the other side also has no move; they therefore do not make the second terminal-side query used by the PASS/END profiles.
- For all recorded DOS revisions, NASM 3.01 default and `-Ox` builds produced identical sizes and hashes.
- The complete DOS COM file size includes executable code and embedded data. The Python test harness and Unicorn emulator are not part of the measured image.

This repository does not claim an official Guinness record. See [the binary protocol](SPEC-BINARY.md), [the DOS COM contract](dos8086/README.md), and the [chronological optimization log](DEVELOPMENT-LOG.md).


The v30 47-byte image is the current verified standalone DOS COM minimum in this experiment series; v24 remains the 54-byte baseline. Default and NASM `-Ox` builds are byte-identical and both pass 737 deterministic game positions plus 19 directional-ray cases. v30 retains the same caller contract as v24 and removes an unconditional direction-loop jump through flag-directed control flow.


## 45-byte v32 fast path — legal move guaranteed

v32 removes the 2-byte branch that exits when the whole mailbox contains no empty cell. This is valid only when the caller has already established that the current side has at least one legal move. The program still scans empty cells in row-major order and returns the first legal square in DI.

- Source: `dos8086/othello_movegen_v32.asm`.
- Size: **45 bytes**; SHA-256: `86a850d854be055aa6ab13d91fa5fbae8c0bafbf97c2d526b988a7ea880ff14e`.
- Same 8086 instruction set and normalized 10×10 mailbox representation as v30.
- Precondition: ES=DS, DF=0, and at least one legal move exists in the supplied position.
- Result: DI points one byte past the first legal square. If no legal move exists, the result is undefined; do not use v32 to detect PASS or END.
- Verification: 720 seeded game positions where a legal move exists, plus 19 directional/ray-length cases. NASM default and `-Ox` outputs are identical.
- GitHub Actions: [v24–v32 comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51949423962).

v30 remains the smallest verified profile that also reports NO_MOVE (47 bytes). v32 is listed separately and is not a like-for-like replacement.


## 42-byte v33 micro-profile — first empty square is legal

v33 removes the direction-table terminator and the fallback to the next empty square. The call is valid only when the first empty square found by the row-major mailbox scan is itself a legal move for the side to move. This is stricter than v32's “there is at least one legal move” precondition.

- Source: `dos8086/othello_movegen_v33.asm`.
- Size: **42 bytes**; SHA-256: `7a236eb0826cdf2dad6253b4329e97540df13b2336d96d23a669ede2a312a177`.
- Preconditions: Intel 8086; ES=DS, DF=0; normalized 10×10 mailbox at DS:1000h; empty=1, own=0, opponent=80h, border=2; the first empty square encountered by `REPNE SCASB` must have a legal bracket in at least one direction.
- Result: DI points one byte past that first empty square. If the first empty square is not legal, or no empty square exists, the result is undefined. It cannot report PASS or END and has no fallback to a later empty square.
- Verification: 146 seeded game positions satisfying the first-empty-is-legal precondition and all 19 directional/ray-length cases passed. NASM default and `-Ox` outputs were byte-identical.
- GitHub Actions: [v24–v33 profile comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51950236874).

Build this specialized profile with `nasm -f bin -o othello-v33.com programs/othello/dos8086/othello_movegen_v33.asm`. The normal 47-byte v30 and 45-byte v32 profiles remain available for their broader contracts.


### v34 — same-size alternate (42 bytes)

v34 reads mailbox cells through `[DI+BP]` instead of forming an absolute ray pointer in BX. On a normal DOS COM entry, SS=DS, so this addressing form reaches the same mailbox. It remains **42 bytes**, tied with v33, and adds SS=DS as an explicit precondition. It does not replace v33.

- SHA-256: `2170f418924a4bb862c1ceeed85c8f8993b8a26070b1177d76c338d943e36770`.
- Verification: 146 first-empty-legal game positions and 19 ray cases passed for NASM default and `-Ox`.
- GitHub Actions: [v24–v34 profile comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51950870001).


## 39-byte v35 caller-prepared payload

v35 removes the `MOV SI,directions` instruction by requiring the caller to preload SI with the address of the eight-byte direction table embedded in the payload. This is a callable code payload, **not a standalone DOS COM executable**, and its contract is narrower than v30.

- Source: `dos8086/othello_movegen_v35.asm`.
- Size: **39 bytes**; SHA-256: `d397c5ad2c1f3be4db992760cfe516e0d7fc54b45f22d66e6d905b5b111c80a0`.
- Preconditions: caller sets SI to the payload's `directions` label; DS:1000h contains the normalized 10×10 mailbox; ES=DS; DF=0; the first empty square found in row-major order is legal.
- Result: DI points one byte past that first empty square. There is no NO_MOVE result or fallback to later empty squares.
- Verification: 146 seeded positions satisfying the precondition plus 19 directional/ray-length cases passed for both NASM default and `-Ox` images.
- GitHub Actions: [v24–v35 profile comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51951549434).

The 39-byte size excludes any caller wrapper or register setup. It must not be compared as a standalone COM image against the 47-byte v30, 45-byte v32, or 42-byte v33.


## 31-byte v36 register-preloaded code payload

v36 removes the initial scan-state setup from v35. The caller prepares all four registers before calling the code payload. The embedded eight-byte direction table remains part of the measured 31-byte file.

- Source: `dos8086/othello_movegen_v36.asm`.
- Size: **31 bytes**; SHA-256: `b2c4bec30a2190a36c54084df540105ccc49d05ef7db3c93cccd37091bb2fe9f`.
- Preconditions: AL=1; CX=100; DI=1000h; SI points to the embedded direction table; ES=DS; DF=0; the first empty square found in row-major order is legal.
- Result: DI points one byte past the first empty square. No NO_MOVE or fallback result is provided.
- Verification: 146 seeded positions satisfying the preconditions and 19 directional/ray cases passed for NASM default and `-Ox` builds.
- GitHub Actions: [v24–v36 profile comparison](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51952095483).
- Reproduce with `sh programs/othello/dos8086/build-register-preloaded.sh`.

The 31-byte figure excludes caller code that sets AL, CX, DI, and SI. It is a callable payload, not a standalone COM executable, and is not comparable with v30/v32/v33 standalone images.


## v37 — 30-byte inline fall-through fragment

v37 removes v36's one-byte near RET by changing the calling convention: it is an inline code fragment, not a callable routine. The eight-byte direction table is placed before the entry point. The caller jumps to offset 8, preloads AL=1, CX=100, DI=1000h, SI=blob base, ES=DS, and DF=0, and execution falls through to the byte immediately after the blob when the first row-major empty square is confirmed legal.

- Source: `dos8086/othello_movegen_v37.asm`.
- Size: **30 bytes** including the eight-byte direction table.
- First empty square must be legal; no NO_MOVE, PASS, END, or invalid-position result.
- The caller must provide executable placement and the continuation immediately after the blob. Caller setup and continuation code are excluded from the 30-byte count.
- Builder: `sh programs/othello/dos8086/build-fallthrough-fragment.sh`.
- Verification is pending the v24–v37 GitHub Actions run; do not treat the size as verified until that run passes.

v37 is a smaller *inline fragment* than v36's callable payload, not a replacement for it. v36 remains the smallest verified callable payload and v30 remains the 47-byte standalone COM.


### Current complete-game minimum: 378 bytes (DOS 8086 COM)

The current target is **100 bytes for the entire playable game**. The verified 378-byte v2 release is a standalone DOS COM using Intel 8086 instructions and a text-only interface. It supports human keyboard input, deterministic CPU replies, all eight-direction flips, forced passes, terminal detection, and winner/draw output.

- Source: [`dos8086/othello_game_v2.asm`](dos8086/othello_game_v2.asm)
- Build: `sh programs/othello/dos8086/build-game-v2.sh`
- Size: **378 bytes**
- SHA-256: `b797cf4d5aabd6a001e9a2dd4f18ddeeeeb715ada41f7a4ee0e6356499eb679b`
- CI: [full-game DOSBox test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52037658499)
- Test result: complete match against an independent rules oracle, final score 2–51, 11 forced passes.

The CI test-only image contains file-input and state-export instrumentation and is not the executable being measured. The uploaded release artifact is the 378-byte COM file. The earlier v1, 383-byte complete game remains in `dos8086/othello_game_v1.asm`.

**The 100-byte target is not yet reached.** The 30-byte v37 fragment remains a move-search fragment and is not included in the complete-game record size.


### v4 complete-game profile — 347 bytes

The current verified complete-game minimum is now **347 bytes**, down from v1's 383 bytes. v4 uses a text-only DOS 8086 COM executable and writes the full board through one DOS standard-output write. The 8×8 board still shows all squares, and the program retains keyboard input, CPU replies, move validation, all flips, passes, and final winner output.

- Source: [`dos8086/othello_game_v4.asm`](dos8086/othello_game_v4.asm)
- Build: `sh programs/othello/dos8086/build-game-v4.sh`
- Size: **347 bytes**
- SHA-256: `9c8964c25dae4f1b5be4f42f92376132db0dfdf5b1d48aaa30e5180e2733691d`
- CI: [complete-game DOSBox test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52038036898)
- Verification: full match, 11 forced passes, final 2–51, independent board comparison.

The 100-byte engineering target remains active and is not yet reached.


### Current complete-game minimum: 291 bytes (DOS 8086 COM v8)

The complete text-only human-vs-CPU game is now **291 bytes**. v8 remains a single flat DOS COM executable targeting the original Intel 8086 instruction set. It supports human coordinate input, deterministic CPU replies, move validation, all eight-direction flips, forced passes, endgame detection, and winner output.

- Source: [`dos8086/othello_game_v8.asm`](dos8086/othello_game_v8.asm)
- Build: `sh programs/othello/dos8086/build-game-v8.sh`
- Size: **291 bytes**
- SHA-256: `1d6828eb4a7473b1135fc6a90e2f38b9aaeb5548ed24a669faabec9c7f0a3ee1`
- CI: [full-game DOSBox test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52038938181)
- Test result: complete match against independent rules oracle; 2–51 final score; 11 forced passes.

The engineering goal is **100 bytes for the entire playable executable**, not for a selector fragment. Current remaining reduction: 191 bytes. The 30-byte v37 move-selection fragment is not eligible for this complete-game size.


### v12 complete-game profile — 268 bytes

The current verified complete-game minimum is **268 bytes**, source [`dos8086/othello_game_v12.asm`](dos8086/othello_game_v12.asm). v12 shares one move routine between legal-move search and disc flipping: X's turn uses check-only mode, while O's CPU turn and the human's selected move use apply mode.

- Release size: **268 bytes**
- SHA-256: `dc6a2d234684c464cb4735351e7d7e4c7d02ddc506bdd21a2e378337b9461a56`
- CI: [complete-game DOSBox test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040164398)
- Verified match: 2–51, 11 forced passes, exact final-board comparison against the independent oracle.

The complete-game goal remains **100 bytes**; 168 bytes of reduction are still needed. Failed v9–v11 experiments are retained and logged, but are not counted as valid candidates.


### Current complete-game minimum — 257 bytes (DOS 8086 COM v15)

The current verified minimum is **257 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v15.asm`](dos8086/othello_game_v15.asm)
- Builder: `sh programs/othello/dos8086/build-game-v15.sh`
- Release size: **257 bytes**
- SHA-256: `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040715797)
- Verification: full DOSBox match, 11 forced passes, 2–51 final result, final board compared with the independent oracle.

v15 uses the same complete-game scope as v12: standard initial board, human coordinate input, deterministic legal CPU move, all eight-direction flips, pass handling, and terminal winner output. The 100-byte target remains in progress; 157 bytes remain to be removed.


### v15 complete-game profile — 257 bytes

The current main-branch minimum is **257 bytes**, with the v15 source.

- Source: [`dos8086/othello_game_v15.asm`](dos8086/othello_game_v15.asm)
- Build: `sh programs/othello/dos8086/build-game-v15.sh`
- Size: **257 bytes**
- SHA-256: `68f82dfc88d11cebf7d01a69d9c9fa5c5a501271cab33799f2d181747a325e47`
- CI: [complete-game DOSBox verification](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040715797)
- Result: full match, final score 2–51, 11 forced passes, final board matched to the independent oracle.

A previous v14a build also measured 257 bytes and passed independently; a later v14 rebuild measured 259 bytes. v15 is the current reproducible source. The 100-byte complete-game target remains **157 bytes away**.


### Current complete-game minimum — 254 bytes (DOS 8086 COM v17)

The current verified minimum is **254 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v17.asm`](dos8086/othello_game_v17.asm)
- Builder: `sh programs/othello/dos8086/build-game-v17.sh`
- Release size: **254 bytes**
- SHA-256: `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041016267)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v17 reuses the zeroed CX register for the eight-row initialization loop. The 100-byte target remains active; 154 bytes remain to be removed.


### v17 complete-game profile — 254 bytes

The current verified complete-game minimum is **254 bytes**, v17.

- Source: [`dos8086/othello_game_v17.asm`](dos8086/othello_game_v17.asm)
- Build: `sh programs/othello/dos8086/build-game-v17.sh`
- Size: **254 bytes**
- SHA-256: `7ef5c893095d43cb1d30ce96d380f118d6d55c78108a6a61ddf0295049b653bc`
- CI: [complete-game DOSBox test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041016267)
- Result: full match, 2–51, 11 forced passes, exact final-board oracle match.

The full-game target is 100 bytes; 154 bytes remain to remove.


### Current complete-game minimum — 252 bytes (DOS 8086 COM v19)

The current verified minimum is **252 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v19.asm`](dos8086/othello_game_v19.asm)
- Builder: `sh programs/othello/dos8086/build-game-v19.sh`
- Release size: **252 bytes**
- SHA-256: `5031edd0cc3d3cb55146c1d754615433c759533102e186355fd07fd16e05c14c`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041477143)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v18 and v19 reduce setup instructions by reusing the known-zero high byte of CX for the final score scan and move scan. The 100-byte target remains active; 152 bytes remain.


### Current complete-game minimum — 248 bytes (DOS 8086 COM v20)

The current verified minimum is **248 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v20.asm`](dos8086/othello_game_v20.asm)
- Builder: `sh programs/othello/dos8086/build-game-v20.sh`
- Release size: **248 bytes**
- SHA-256: `752b539c94819e364ad3f3db2c2526f2532cd319c7273ef216b9faefad5bd9dc`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041621500)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v20 compresses centre-disc initialization and coordinate offset arithmetic. The 100-byte target remains active; 148 bytes remain.


### Current complete-game minimum — 244 bytes (DOS 8086 COM v21)

The current verified minimum is **244 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v21.asm`](dos8086/othello_game_v21.asm)
- Builder: `sh programs/othello/dos8086/build-game-v21.sh`
- Release size: **244 bytes**
- SHA-256: `1acb5e9728c5dd610745f26e81e3947ca466f1eee89ff072e3c99f483c64f44e`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041727499)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v21 uses DOS fast-console output for the text board. The 100-byte target remains active; 144 bytes remain.


### Current complete-game minimum — 243 bytes (DOS 8086 COM v22)

The current verified minimum is **243 bytes** for the complete runnable human-vs-CPU game.

- Source: [`dos8086/othello_game_v22.asm`](dos8086/othello_game_v22.asm)
- Builder: `sh programs/othello/dos8086/build-game-v22.sh`
- Release size: **243 bytes**
- SHA-256: `4c49cd4291569d76f489f3f7c57272132ac3daab3df001da6ab34c5088e66c5c`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52042026765)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v22 omits the entry `CLD` and requires DF=0 at DOS COM entry. The 100-byte target remains active; 143 bytes remain.


### Historical complete-game baseline — 242 bytes (DOS 8086 COM v23; superseded by v46)

At the time of the v23 experiment, the verified build measured **242 bytes**. This historical build has been superseded by v32 (224 B) and v46 (190 B).

- Source: [`dos8086/othello_game_v23.asm`](dos8086/othello_game_v23.asm)
- Builder: `sh programs/othello/dos8086/build-game-v23.sh`
- Release size: **242 bytes**
- SHA-256: `23ab1d0c95b4a4d06afc82602a6e19a294219ead4bca97644d3cc322b8c7ef9d`
- CI: [complete-game test](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52042203359)
- Verification: complete DOSBox match, 11 forced passes, 2–51 final score, independent final-board comparison.

v23 tracks each ray as a BP offset from the candidate and uses DS=SS segment semantics. The 100-byte target remains active; 142 bytes remain.
