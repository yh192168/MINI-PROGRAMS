# Shogi microcomponent size matrix

Research snapshot: 2026-12-30. These are **measured helper payloads/subroutines**, not standalone Shogi games. They are deliberately listed by input contract and included data rather than sorted into one misleading leaderboard.

## Verified measurements

| Image | CPU / format | Bytes | What it does | Included in the image | Caller-supplied state not counted | Verification |
|---|---|---:|---|---|---|---|
| `shogi_single_source.asm` | Z80 raw binary, ORG 8000h | **21 B** | Tests one caller-selected Black piece's one-step destinations using its vector list | 11 B loop + 10 B shared vector data (8 common offsets + 2 Knight offsets) | Source selection; HL/C/DE/B setup; board initialization; loader or BASIC stub | 71 independent oracle cases; SHA-256 `a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e`; [CI run 52669668077](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077) |
| `shogi_mask_direction_xlat3.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **27 B** | Tests one caller-selected Black piece against a caller-supplied 10-bit direction mask | 17 B code + 10 B direction offsets | Source selection; piece-to-mask conversion; register setup; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `1f1b9af7b6173412e5d568e353ac9c1c17931a020dcf061fc20e586bbea1897a`; [CI run 52667698024](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52667698024) |
| `shogi_single_source_xlat.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **45 B** | Tests one caller-selected Black piece using a compact piece class | Code + 7 B mask table + 10 B direction table | Source selection; register setup; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `4b75a0d3f224fabe608b504b7d7532a16f37cf1a6ac60207a6e409cf3ac5ddaf`; [CI run 52666568010](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52666568010) |
| `shogi_first_move_xlat3.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **61 B** | Scans the caller's 10×13 mailbox and returns a Black one-step candidate | Code + piece-mask and direction tables | Register setup; original-board-to-occupancy conversion; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65`; [CI run 52665408568](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568) |
| `shogi_first_move_compact.asm` | 8086 DOS COM entry profile, NASM 3.01 | **75 B** | Initializes its scan registers and scans a caller-provided compact mailbox for one Black one-step candidate | Code + lookup data | Board initialization and caller's compact-board construction | 71 cases; ordinary and `-Ox` identical; SHA-256 `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`; [CI run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703) |

## Exact calling contracts

### Z80 21-byte vector-list selector

The code is 11 bytes:

```asm
ld a,(de)
inc de
add a,c
ld l,a
ld a,(hl)
cp 0x80
ret z
djnz selector
ret
```

The 10 data bytes are one shared eight-direction sequence plus the two Knight jumps. The caller points DE at the correct contiguous slice and sets B to its length. HL is the source address and C preserves its low byte; H remains the page for all candidate targets. The board uses `80h` for an empty or White-occupied square and any other value for a blocked square. A found destination returns with Z set and HL equal to the destination. No found destination returns with Z clear and B equal to zero. The caller must also provide a valid return address on the stack (normally by CALL) and a usable SP.

The code depends on the caller keeping the source and candidate target squares in the same 256-byte page because only L is updated. The vector list is read through DE and may reside elsewhere in the 64KB address space. The 21-byte image does not select a source piece, choose its vector slice, initialise a board, read input, display a move, trace slider rays, handle promotion/hands/drops/check, or start itself through a platform loader.

Zilog's official manual specifies that DJNZ decrements B, uses a two-byte relative encoding, and leaves condition flags unaffected. That is the key to this loop: the Z flag from `CP 80h` survives DJNZ, so the same one-byte `RET Z` can signal a found candidate without a separate status instruction. See [Zilog Z80 CPU User Manual, DJNZ, page 278](https://www.zilog.com/docs/z80/um0080.pdf#page=292).

### 8086 27-byte mask selector

The caller provides the 10-bit direction mask in DX. The routine scans a 10-byte signed-offset table with LODSB and SHR DX,1, computes candidate low-byte addresses, and returns the first destination whose byte is exactly `80h`. It returns the target in BX. CX is the status: positive if a target was found before all ten directions were exhausted, zero if no target was found. CF is not part of this ABI.

Because the address update is `ADD BL,AL`, not a full 16-bit ADD, the source and all candidate destinations must remain in the same 256-byte page. The tested mailbox satisfies this. The caller must build the mask from the selected piece kind; that work is excluded from 27 bytes. In the DOS COM test contract the register state is preloaded and RET returns to the DOS termination stub at PSP:0000; this is a flat payload, not a normal callable function ABI.

### 8086 45-byte piece-aware selector

The caller supplies the selected source address and a compact piece-class code. The image includes a seven-byte mask table and ten direction offsets. It returns target in BX, source in DI, and CF=0 on success (CF=1 if no destination). It does not scan the full board for a source piece.

### 8086 61-byte full-board selector

The caller provides a compact 10×13 occupancy-only board: Black piece classes use 00h..06h, empty squares and all White pieces are collapsed to 80h, and sentinels use FFh. DS must address the board and tables; BX points to the mask table, BP to the direction table, DI to the first mailbox byte, CX=130 and DF=0. It returns target in DI, source in BX and CF=0, or CF=1 if no candidate. The ABI intentionally loses White-piece identity and does not distinguish an empty destination from a capture.

### 8086 75-byte entry profile

This is the smallest self-initialising DOS COM entry profile in the current 8086 series. It sets its own scan pointer/count/direction flag, but it still expects the caller to prepare the compact mailbox at the documented address. It is not a standalone playable Shogi game.

## Execution and return conventions

The Z80 21-byte image is a true subroutine payload: the test harness places a
return address on the stack (a caller would normally use CALL), and the
routine RETurns to that address. It has no board setup or loader.

The 8086 27-byte, 45-byte and 61-byte images are tested as flat DOS COM-format
payloads with the entry registers preloaded by the emulator. The harness places
a DOS termination stub at PSP:0000 and a zero return word on the stack; their
final RET exits to that stub. This validates the exact payload under the
declared register contract, but it does not make them ordinary callable
subroutines or self-contained applications. The 75-byte profile is the
separate COM entry profile whose scan registers are initialized by the image.

## What the sizes do not mean

- The 21 B, 27 B, 45 B, 61 B and 75 B entries implement different calling conventions and different amounts of source selection. Their raw helper sizes are useful engineering measurements, but they are **not directly comparable as complete programs**.
- The 21 B and 27 B routines test one selected piece. Their caller must select a source and provide a piece-specific direction representation.
- The 61 B routine scans a board but does not provide board setup, move input/output, turn management, full move rules, or game adjudication.
- The 75 B image is an entry-point COM profile but still relies on caller-provided board state.
- None implements promotion, hands/drops, slider rays, king-safety filtering, checkmate, repetition, or complete Shogi.
- The smallest verified human-playable standard-start terminal engine remains 4,144 B; it is a different and substantially broader contract.

The proposed Guinness title is for a standalone program that plays Shogi. These component measurements are engineering benchmarks, **not Guinness record attempts or evidence that a complete Shogi game fits in these byte counts**. The final accepted metric, platform and evidence requirements must come from Guinness-specific guidelines.
