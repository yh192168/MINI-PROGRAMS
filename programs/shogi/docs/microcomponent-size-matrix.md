# Shogi microcomponent size matrix

Research snapshot: 2026-12-30. These are **measured helper payloads/subroutines**, not standalone Shogi games. They are deliberately listed by input contract and included data rather than sorted into one misleading leaderboard.

## Verified measurements

| Image | CPU / format | Bytes | What it does | Included in the image | Caller-supplied state not counted | Verification |
|---|---|---:|---|---|---|---|
| `shogi_precomputed_target_scan.asm` | Z80 raw binary, ORG 8000h | **9 B** | Scans a caller-precomputed candidate-target list and returns the first available square | 9 B scan code; no vector data | Source selection, movement geometry, target-list construction, board page setup, loader | 71 oracle cases; SHA-256 `38f88f800278a0b301a692f29ffd0d1d511d73daa9f6fb80fdd0facc9ba8f236`; [CI run 52687703490](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52687703490) |
| `shogi_single_source_v2.s` | SM83 raw linked code/data image, SDCC 4.5.0 at 8000h | **20 B** | Selected-source one-step selector; HL+ advances vector list, DE addresses board | 10 B code + 10 B direction data | Source selection; HL/C/D/B setup; board initialization; Game Boy startup/header/ROM wrapper | 71 oracle cases; SHA-256 `35c27ca419f3c9219ef6f4861428fda5b7a9751d888b72a60ad57fbafa0294d4`; [CI run 52689583139](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52689583139) |
| `shogi_first_move_compact_df0.asm` | 8086 DOS COM entry profile, NASM 3.01 | **74 B** | Scans caller-provided compact mailbox for one Black one-step candidate | Code + lookup data; same image as 75 B variant minus `CLD` | Compact-board construction; entry must have DF=0 | 71 oracle cases; SHA-256 `69d9eac1882a7c19d49e708b4b8b7d42fc0da75ea091bedd7a0178edd8f0b88f`; [CI run 52688770796](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688770796) |
| `shogi_single_source.asm` | Z80 raw binary, ORG 8000h | **21 B** | Tests one caller-selected Black piece's one-step destinations using its vector list | 11 B loop + 10 B shared vector data (8 common offsets + 2 Knight offsets) | Source selection; HL/C/DE/B setup; board initialization; loader or BASIC stub | 71 independent oracle cases; SHA-256 `a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e`; [CI run 52669668077](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077) |
| `shogi_single_source.s` | SM83 raw linked code/data image, SDCC 4.5.0 at 8000h | **21 B** | Same selected-source one-step selector using SM83 instructions | 11 B code + 10 B shared vector data | Source selection; HL/C/DE/B setup; board initialization; Game Boy startup/header/ROM wrapper | 71 oracle cases in a Z80 emulator for the shared base-opcode subset; SHA-256 `6b01c894961d04971bf1fa8be4d1232a22539103dd765b2a8faa5a3f79c2bedc`; [CI run 52679561877](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52679561877) |
| `shogi_single_source_v2.asm` | Z80 raw binary, ORG 8000h | **20 B** | Same selected-source one-step selector, with zero-empty board encoding | 10 B loop + 10 B shared vector data | Source selection; vector-list pointer/count and HL/C setup; board compaction/initialization; loader | 71 independent oracle cases; SHA-256 `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`; [CI run 52671906430](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52671906430) |
| `shogi_single_source.asm` Intel 8080 port | Intel 8080 COM-format raw image, ORG 0100h | **22 B** | Same selected-source one-step selector using 8080 instructions | 12 B loop + 10 B shared vector data | Source selection; vector-list pointer/count and HL/C setup; board compaction/initialization; ROM/RAM loader | 71 independent oracle cases; SHA-256 `5174d3aefde6c642a70a3faa7568155fd08d1ca4e157701de4beed57bf772da1`; [CI run 52674336090](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52674336090) |
| `shogi_single_source.s` MOS 6502 port | MOS 6502 raw binary, ORG 8000h | **28 B** | Same selected-source one-step selector using a zero-page vector pointer and an indexed board page | 18 B code + 10 B shared vector data | Source selection; vector pointer/source-low/Y setup; board initialization; loader | 71 independent oracle cases; SHA-256 `71f182c139ea7ff6e7c4d192b0337f4f6b19a641a1bc69d9a4eceded30cf382d`; [CI run 52678136003](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52678136003) |
| `shogi_mask_direction_xlat3.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **27 B** | Tests one caller-selected Black piece against a caller-supplied 10-bit direction mask | 17 B code + 10 B direction offsets | Source selection; piece-to-mask conversion; register setup; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `1f1b9af7b6173412e5d568e353ac9c1c17931a020dcf061fc20e586bbea1897a`; [CI run 52667698024](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52667698024) |
| `shogi_single_source_xlat.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **45 B** | Tests one caller-selected Black piece using a compact piece class | Code + 7 B mask table + 10 B direction table | Source selection; register setup; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `4b75a0d3f224fabe608b504b7d7532a16f37cf1a6ac60207a6e409cf3ac5ddaf`; [CI run 52666568010](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52666568010) |
| `shogi_first_move_xlat3.asm` | 8086 DOS COM-format preloaded payload, NASM 3.01 | **61 B** | Scans the caller's 10×13 mailbox and returns a Black one-step candidate | Code + piece-mask and direction tables | Register setup; original-board-to-occupancy conversion; board initialization | 71 cases; ordinary and `-Ox` identical; SHA-256 `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65`; [CI run 52665408568](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568) |
| `shogi_first_move_compact.asm` | 8086 DOS COM entry profile, NASM 3.01 | **75 B** | Initializes its scan registers and scans a caller-provided compact mailbox for one Black one-step candidate | Code + lookup data | Board initialization and caller's compact-board construction | 71 cases; ordinary and `-Ox` identical; SHA-256 `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`; [CI run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703) |

## Exact calling contracts

### Z80 20-byte zero-empty vector-list selector

The 20-byte variant uses the same 10-byte vector data and a 10-byte loop.
It changes the target-board contract so that empty squares and every White
piece are encoded as `00h`, Black pieces remain nonzero, and sentinels remain
`FFh`. This allows replacing the two-byte `CP 80h` with the one-byte
`OR A`.

The return status can be read directly from **Z**. If an available target is
found, `RET Z` returns with Z=1 while B is still positive. If all vector
entries are blocked, the final `OR A` leaves Z=0 and `DJNZ` preserves that
flag while reducing B to zero. Thus Z=1 means found and Z=0 means no candidate;
B=0 also confirms that the full list was exhausted. The 71-case test checks
both the result flag and the remaining counter.

- Image: `programs/shogi/z80/shogi_single_source_v2.asm`
- Size: **20 bytes** (10 code + 10 data)
- SHA-256: `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`
- CI: [run 52671906430](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52671906430)

The 20-byte image has the same same-page source/target constraint and the same
caller-selected source/list contract as the 21-byte version. Board conversion
to the zero-empty encoding is extra caller work and is not in the 20-byte
image. It is therefore the smallest measured Z80 selector payload here, not
the smallest complete Shogi program.

### SM83 21-byte Game Boy single-source selector

The SM83 image was assembled with SDCC 4.5.0 `sdasgb` and linked by SDCC
for the `-msm83` target at 8000h. The raw linked code/data segment is
**21 bytes**: 11 bytes of code and 10 bytes of the shared vector data.

The loop uses `DEC B; JR NZ,selector` instead of the Z80's two-byte
`DJNZ`; this costs one extra byte. SM83 `DEC B` updates Z, so when the final
direction is exhausted, B=0 and Z=1. A successful early `RET Z` leaves B
positive. The caller must use **B=0** as the no-candidate status; Z alone is
not sufficient.

- Image: `programs/shogi/sm83/shogi_single_source.s`
- Toolchain: SDCC 4.5.0, `sdasgb`, `sdcc -msm83`
- Size: **21 bytes** (11 code + 10 data), linked at 8000h
- SHA-256: `6b01c894961d04971bf1fa8be4d1232a22539103dd765b2a8faa5a3f79c2bedc`
- Tests: 71 oracle cases passed in [CI run 52679561877](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52679561877)

The execution test used the Z80 emulator to run only the shared base-opcode
subset: LD A,(DE), INC DE, ADD A,C, LD L,A, LD A,(HL), OR A, RET Z, DEC B,
JR NZ and RET. It validates the linked SM83-target bytes against the oracle
for that subset, but it is **not** a full SM83 emulator boot test. It does not
boot a Game Boy, validate cartridge startup/header/BIOS, or test display and
hardware timing. This is a 21-byte SM83 helper payload, not a complete ROM or
a standalone Shogi program.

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

### MOS 6502 28-byte selected-source selector

The 6502 port uses the same zero-empty mailbox encoding and the same 10-byte
direction data as the 20-byte Z80 and 22-byte 8080 profiles. It is assembled
with ca65/ld65 and executed with py65; the test drives a real JSR/RTS call.

The 18-byte code uses a zero-page vector pointer, a zero-page source offset,
Y as the reverse loop index, and absolute-indexed board reads:
`LDA (vector_ptr),Y; CLC; ADC source_low; TAX; LDA board_page,X; BEQ found;
DEY; BPL selector; SEC; RTS; found: CLC; RTS`.

The caller places the selected list pointer in zero page $00/$01, the source
offset in $02, and count-minus-one in Y. The source and all target squares
must fit the one 256-byte board page at $2001. The routine returns target
offset in X and status in carry (C=0 found, C=1 no candidate). Direction data
is 8 common offsets plus two Knight jumps.

- Image: `programs/shogi/mos6502/shogi_single_source.s`
- Size: **28 bytes** (18 code + 10 data)
- Toolchain: cc65 2.19 ca65/ld65; emulator: py65 1.2.0
- SHA-256: `71f182c139ea7ff6e7c4d192b0337f4f6b19a641a1bc69d9a4eceded30cf382d`
- Verification: 71 independent cases passed in [CI run 52678136003](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52678136003).

The 6502 version is 8 bytes larger than the 20-byte Z80 version and 6 bytes
larger than the 22-byte 8080 translation under the measured ABI. It is not a
full-board scanner or standalone application.

### Intel 8080 22-byte selected-source selector

The 8080 version implements the same zero-empty mailbox contract as the
20-byte Z80 version. Its code is 12 bytes and the shared direction data is
10 bytes. The loop is:

```asm
ldax d
inx d
add c
mov l,a
mov a,m
ora a
rz
dcr b
jnz selector
ret
```

The caller provides HL=source square, C=source low byte, DE=selected vector
list and B=its length (1..8); H must be the page shared by source and all
candidate squares. A found candidate returns with B>0 and Z=1. When all
candidates are blocked, B=0. B is the authoritative status: DCR sets Z when
it decrements the last count from one to zero, so Z=1 can also occur on the
no-candidate path. The caller must not use Z by itself to distinguish success.

The Z80 version uses `DJNZ` (two bytes) for decrement-and-branch. The 8080
requires `DCR B` (one byte) plus `JNZ address` (three bytes), so the loop is
two bytes larger while the shared vector data remains the same. Both exact
images passed the same 71-case independent oracle.

- Image: `programs/shogi/i8080/shogi_single_source.asm`
- Size: **22 bytes** (12 code + 10 data)
- Assembler: Suite8080 0.5.0; CPU emulator: `z80==1.2.0` I8080Machine
- SHA-256: `5174d3aefde6c642a70a3faa7568155fd08d1ca4e157701de4beed57bf772da1`
- CI: [run 52674336090](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52674336090)

The 8080 image is a real subroutine with a normal stack return address; it is
not a DOS COM payload that exits through a DOS stub.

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

The Z80 20-byte and 21-byte images, the SM83 21-byte image, the Intel
8080 22-byte image, and the MOS 6502 28-byte image are true subroutine
payloads. The Z80/SM83/8080 harnesses provide a valid return address on the
stack for RET; the 6502 harness enters through JSR and returns through RTS.
They have no board setup or loader. The SM83 test exercises the shared base
opcode subset in a Z80 emulator, not a full Game Boy startup environment.

The 8086 27-byte, 45-byte and 61-byte images are tested as flat DOS COM-format
payloads with the entry registers preloaded by the emulator. The harness places
a DOS termination stub at PSP:0000 and a zero return word on the stack; their
final RET exits to that stub. This validates the exact payload under the
declared register contract, but it does not make them ordinary callable
subroutines or self-contained applications. The 75-byte profile is the
separate COM entry profile whose scan registers are initialized by the image.

## What the sizes do not mean

- The 9 B Z80 precomputed-target scanner, 20 B Z80 and SM83 vector-list selectors, 21 B predecessor selectors, 22 B 8080 and 28 B 6502 helpers, and 27/45/61/74/75 B 8086 profiles implement different entry conventions and different amounts of source selection. Their raw helper sizes are useful engineering measurements, but they are **not directly comparable as complete programs**.
- The 20 B Z80/SM83, 21 B Z80/SM83 predecessor, 22 B 8080, 28 B 6502, 27 B 8086 and 45 B 8086 helpers test one selected piece. Their caller must select a source and provide a piece-specific direction representation. The 9 B Z80 scanner goes further in narrowing its contract: the caller supplies an already-expanded candidate-target list.
- The 61 B routine scans a board but does not provide board setup, move input/output, turn management, full move rules, or game adjudication.
- The 74 B and 75 B images are entry-point COM profiles but still rely on caller-provided board state; the 74 B variant additionally requires DF=0 on entry.
- None implements promotion, hands/drops, slider rays, king-safety filtering, checkmate, repetition, or complete Shogi.
- The smallest verified human-playable standard-start terminal engine remains 4,144 B; it is a different and substantially broader contract.

The proposed Guinness title is for a standalone program that plays Shogi. These component measurements are engineering benchmarks, **not Guinness record attempts or evidence that a complete Shogi game fits in these byte counts**. The final accepted metric, platform and evidence requirements must come from Guinness-specific guidelines.


## Verified narrow-ABI experiment — 9-byte Z80 precomputed-target scan

The source [`z80/shogi_precomputed_target_scan.asm`](../z80/shogi_precomputed_target_scan.asm) assembled to **9 bytes** with the Z80 assembler. The exact image is `1A 13 6F 7E B7 C8 10 F8 C9`, SHA-256 `38f88f800278a0b301a692f29ffd0d1d511d73daa9f6fb80fdd0facc9ba8f236`. It passed 71 independent oracle cases in [CI run 52687703490](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52687703490).

Unlike the 20-byte vector-list helper, it receives caller-precomputed candidate target low bytes and contains no direction data. The caller therefore performs source-relative address generation and geometric candidate-list construction outside the measured helper. It is a narrower scan primitive, not an equivalent 9-byte replacement for the 20-byte helper. See [the experiment's ABI and accounting notes](z80-precomputed-target-scan.md).

## Verified 8086 DF=0 entry-state experiment

The source `dos8086/shogi_first_move_compact_df0.asm` is identical to the verified 75-byte compact entry source except that it removes the one-byte `CLD` at entry. NASM 3.01 produced **74 B**; the `-Ox` image was byte-identical. The 74-byte image passed 71 oracle cases with DF=0; the 75-byte control passed 71 cases with DF=1. CI: [run 52688770796](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688770796). SHA-256: `69d9eac1882a7c19d49e708b4b8b7d42fc0da75ea091bedd7a0178edd8f0b88f`.

This saves one byte solely by narrowing the entry-state contract. The DF=0 precondition must be supplied by the caller/platform; it is not guaranteed by this routine. A DF=1 caller makes `LODSB` traverse the direction table in reverse. The 75-byte version remains the safe choice where entry DF is unspecified. See [the verified 74-byte DF=0 notes](100-byte-target.md#verified-74-byte-dos-com-variant-with-df0-precondition-2026-12-30).

## Verified 20-byte SM83 auto-increment selector

The Game Boy SM83 source `sm83/shogi_single_source_v2.s` uses `LD A,(HL+)` to load a direction byte and increment the vector pointer in one instruction. The board page is kept in D, the target low byte is placed in E, and the board square is read with `LD A,(DE)`.

- Exact image: **20 B** (10 B code + 10 B direction data).
- Code bytes: `2A 81 5F 1A B7 C8 05 20 F7 C9`.
- Caller ABI: HL=direction-list pointer; C=source low byte; D=board-page high byte; B=direction count (1..8); E is overwritten.
- Return: B>0 and DE=target when found; B=0 when all candidates are blocked.
- SHA-256: `35c27ca419f3c9219ef6f4861428fda5b7a9751d888b72a60ad57fbafa0294d4`.
- CI: 71 oracle cases passed in [run 52689583139](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52689583139).

This is a verified one-byte reduction from the prior 21-byte SM83 helper. It is not a complete Game Boy ROM or a playable Shogi program; it remains a caller-selected, one-step pseudo-legal selector.
