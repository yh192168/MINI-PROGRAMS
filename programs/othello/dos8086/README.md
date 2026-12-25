# Othello DOS COM v1 - RAM-input move selector

## Executable
- CPU: Intel 8086 instruction set only.
- Format: flat DOS COM, assembled with NASM -f bin, org 100h.
- No DOS file input, C runtime, dynamic loader, or external library.

## Caller contract
- DS and SS point to the COM program's segment (the normal DOS COM startup arrangement; BP-based board reads use SS).
- The caller places a 10x10 mailbox board at DS:1000h.
- Border cells (row/column 0 and 9) are 0Fh.
- The 8x8 playable area uses 00h for empty, 01h for side-to-move, and 02h for opponent.
- The input is a normalized position: side-to-move is always code 1.
- The program checks all eight rays. The mailbox border stops rays without per-step row/column checks.
- The first legal square in row-major order is returned at DS:1200h.
- Output is one byte: 0-63 = move index, 64 = PASS, 65 = END.
- The COM terminates through DOS INT 20h.

## Scope
This is a position-to-move selector, not a complete playable game. It does not apply flips, retain match history, render a board, or read files. The caller normalizes the side-to-move and supplies the mailbox. This is deliberately comparable in style - not yet in exact functionality - to the Shogi 145-byte RAM-input pseudo-legal generator.

## Verification
The DOS image is executed in a 16-bit x86 emulator with poisoned general-purpose registers, DF=1, and independent Othello rules oracle positions. The measured file includes the complete flat COM image; the emulator and test harness are not part of it.


## Subsequent minimum-size profiles

The v1 124-byte protocol above remains the full PASS/END contract. Later variants intentionally reduce the output contract:

| Source | Bytes | Caller-side board | Output |
|---|---:|---|---|
| `othello_movegen_v2.asm` | **115** | 10×10 mailbox; empty=0, own=1, opponent=2, border=0x0F | 0–63 move, 64 PASS, 65 END |
| `othello_movegen_v3.asm` | 83 | Same normalized mailbox | 0–63 move, 64 NO_MOVE |
| `othello_movegen_v4.asm` | 85 | Same as v3 | Same as v3 |
| `othello_movegen_v5.asm` | 83 | Empty=0, own=0x80, opponent=1, border=0 | 0–63 move, 64 NO_MOVE |
| `othello_movegen_v6.asm` | 82 | Same as v3 | Mailbox offset 11–88, 0 NO_MOVE |
| `othello_movegen_v7.asm` | 71 | Same as v3 | Linear mailbox offset, 0 NO_MOVE |
| `othello_movegen_v8.asm` | 70 | Same as v3 | Mailbox offset, 100 NO_MOVE |
| `othello_movegen_v9.asm` | 69 | Same as v3 | Counted direction loop; mailbox offset, 100 NO_MOVE |
| `othello_movegen_v10.asm` | **67** | Empty=1, own=0, opponent=0x80, border=2 | Mailbox offset, 100 NO_MOVE |

The v6–v10 formats return one move or NO_MOVE only; they deliberately do not differentiate a forced pass from a terminal position. The caller must check the other side if it needs that distinction. The 67-byte v10 image is Intel 8086 code in a flat DOS COM file, with no runtime library or loader.

The v10 result was measured with NASM 3.01. The default and `-Ox` builds are both 67 bytes with SHA-256 `4d5357d4f9d1e820c0e2d7277ff044e8369bac9f40535de5e8c7f5107cdbbd7e`. Its independent Unicorn tests passed 711 seeded game-position checks and 19 targeted ray cases. The narrower game harness stops once it observes NO_MOVE for both sides, so it performs fewer terminal-side calls than the full PASS/END tests.

The Shogi 145-byte RAM-input program emits pseudo-legal move pairs. Othello v10 returns one legal move mailbox offset. Their interfaces and board semantics differ; the raw byte counts are not a functionally matched comparison.


## v11–v17 standalone COM results

| Source | Bytes | Important precondition/result |
|---|---:|---|
| `othello_movegen_v11.asm` | 62 | Signed-cell one-move/NO_MOVE |
| `othello_movegen_v12.asm` | 60 | LEA first-ray setup |
| `othello_movegen_v13.asm` | 59 | Returns 16-bit pointer at DS:1200h |
| `othello_movegen_v14.asm` | 59 | Direct indexed load; mailbox byte result |
| `othello_movegen_v15.asm` | 60 | Sentinel direction list |
| `othello_movegen_v16.asm` | 62 | Branch layout |
| `othello_movegen_v17.asm` | **58** | Requires DF=0; move mailbox offset or 100 NO_MOVE |

v17's signed mailbox tags are empty=1, own=0, opponent=0x80, border=2. The caller passes DS=SS and a 10×10 board at DS:1000h. v17 is a standalone flat DOS COM binary, but its DF=0 precondition is part of the documented execution contract. It passed 711 seeded game-position checks and 19 targeted directional cases.

## v18–v19 caller-prepared payloads

| Source | Bytes | Caller preconditions | Result |
|---|---:|---|---|
| `othello_movegen_v18.asm` | 52 | BX=1000h, CX=100, DF=0, DS=SS | Writes BL to DS:1200h |
| `othello_movegen_v19.asm` | **48** | BX=1000h, CX=100, DF=0, DS=SS | Returns BL |

These files are code payloads called with registers already prepared by a wrapper. They are not normally launched standalone as DOS COM programs. The two payloads passed the independent emulator tests over 711 randomized positions and 19 directional cases. Their smaller byte counts must not be reported as standalone COM executable sizes.

v20's first draft omitted a per-empty-square direction-counter reset and failed; the corrected version is under CI verification.


## v20 caller-preloaded direction pointer payload

- Source: `othello_movegen_v20.asm`.
- Size: 49 bytes; SHA-256 `a5c73463ba15a7b7162ace01927693723cec6fe621cafc6c99b39de78df6cd31`.
- Caller preloads BX=1000h, CX=100, SI=direction-table address, DF=0, DS=SS.
- The result is returned in BL. The payload preserves SI using PUSH/POP because LODSB advances it through the table.
- Passed 711 deterministic positions and 19 ray cases in the 16-bit emulator. NASM default and `-Ox` were identical.
- At 49 bytes it is one byte larger than v19's 48-byte register-return payload, so it does not replace v19.
