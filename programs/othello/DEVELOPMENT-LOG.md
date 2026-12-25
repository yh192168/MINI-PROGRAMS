# Othello minimum-size development log

## Verified milestones

| Milestone | Bytes | Result |
|---|---:|---|
| Initial Linux ASCII protocol | 1,000 | Verified baseline |
| First Linux binary protocol | 776 | Verified; decoded input bytes explicitly |
| Linux direct-read + compact ELF | **520** | Verified; section-header table removed; 737-position differential test passed |
| DOS 8086 COM RAM-input v1 | 124 | Verified; 737 random-game positions and 19 directional-ray cases passed |
| DOS 8086 COM RAM-input v2 | **115** | Verified; 737 random-game positions and 19 directional-ray cases passed |
| DOS 8086 COM v1 with NASM -Ox | 124 | Same bytes and SHA-256 as default NASM build |

### Linux ELF, 520 bytes

- SHA-256: `3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927`
- GitHub Actions: `51854245948`, job `reference-tests`.
- Direct loading of the two 64-bit bitboards replaced the earlier byte-by-byte reconstruction.
- The linker emits one loadable segment. `minimize_elf.py` removes the non-loadable section-header table and clears its ELF header references. The ELF and program headers remain.
- Before section metadata removal: 736 bytes. After removal: 520 bytes.
- Differential result after minimization: 737 positions passed.
- Contract: Linux x86-64 static ELF; 16-byte binary position input; one-byte move/PASS/END output; position selector, not a complete match engine.

### Failed Linux experiment: fully unrolled direction kernel

- Source retained as `tiny/linux_binary_unrolled.c`.
- The attempt expanded all eight directions in the C source to remove the direction loop.
- It crashed with SIGSEGV during the independent differential test.
- It was removed from the active Makefile test gate. It is retained as a failed experiment, not a candidate.

### DOS COM v1, 124 bytes

- Source: `dos8086/othello_movegen.asm`.
- SHA-256: `569c275d0984f65dd4a43859bac8efcc016de808ef10b207c5790f734135a737`.
- GitHub Actions: `51854350413`, job `assemble-test-measure`.
- NASM 3.01 default and `-Ox` both produced 124 bytes with identical hashes.
- Independent Unicorn 16-bit emulation passed 737 positions over deterministic games, plus 19 explicit ray-direction/length cases.
- The harness poisons general registers and starts with DF=1; the COM clears DF before using LODSB.
- Contract: caller supplies a 10×10 sentinel-bordered board at DS:1000h; own/opponent codes are 1/2; output is one byte at DS:1200h.
- The COM is a position-to-move selector. It does not apply flips, render a board, or manage match history.

### DOS COM v2, 115 bytes

- Source: `dos8086/othello_movegen_v2.asm`.
- SHA-256: `ba39e2d4e18273f5c1636c7cd041c31c187652371fcb255972bf6891d9188af7`.
- GitHub Actions: `51854589257`, job `assemble-test-measure`.
- NASM 3.01 default and `-Ox` both produced 115 bytes with identical hashes.
- Independent Unicorn 16-bit emulation passed 737 deterministic game positions and 19 explicit ray cases for both builds.
- Optimization: carry flag reports whether a move was found; the side/opponent bytes are stored together as a word.
- Contract remains the v1 one-byte move/PASS/END selector with caller-supplied normalized mailbox.

## Current experiments

- `dos8086/othello_movegen_v3.asm` deliberately narrows the output contract to legal move or NO_MOVE (64). It omits pass-versus-game-over distinction, and is being measured separately; its byte count must not be compared as equivalent to v2.
- More compact board traversal and direction-loop encodings remain under experiment. Verified v1/v2 sources are retained unchanged.
