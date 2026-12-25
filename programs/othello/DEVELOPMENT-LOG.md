# Othello minimum-size development log

## Verified size history

| Candidate | Bytes | Contract / result |
|---|---:|---|
| Initial Linux ASCII protocol | 1,000 | Text board and side in; move/PASS/END out |
| First Linux binary protocol | 776 | Explicitly assembled two 64-bit input values |
| Linux direct-read + compact ELF | **520** | ELF section-header table removed; 737 positions passed |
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

## Active experiment

- `dos8086/othello_movegen_v11.asm` combines v10's signed tags with a shared epilogue for both success and no-move. Its NASM measurement and differential test are pending.
- All prior candidate sources are retained so that successful and unsuccessful optimization paths remain reproducible.
