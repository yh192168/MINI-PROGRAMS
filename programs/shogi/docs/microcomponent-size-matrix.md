# Shogi microcomponent size matrix

## Latest verified cross-architecture results — 2026-12-31

The measurements below supersede the earlier 20/21/22/28-byte and 27-byte helper rows
in the historical comparison sections that follow. The previous binaries and
hashes remain useful as reproducible baselines.

| CPU / artifact | Code | Direction data | Total | SHA-256 | Verification |
|---|---:|---:|---:|---|---|
| Z80 zero-empty selector v2 | 10 B | 8 B | **18 B** | `713339038b9a12b19723e2796565210a3b3e931fbe26b77e7e1b1877d9fc5cf2` | 89 oracle cases; [CI run 52888604703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888604703) |
| SM83/Game Boy selector | 11 B | 8 B | **19 B** | `0e2051c4b0f451b50d581af504e354164fd0dafbc54284bf4256e5ca9df86744` | 89 oracle cases; [CI run 52888618309](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888618309) |
| Intel 8080 selector | 12 B | 8 B | **20 B** | `6e21a0f1e59630e39a5f0ebe391e72f674ce7e64c84b833c2cb68eb37204ea47` | 89 oracle cases; [CI run 52888611736](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888611736) |
| MOS 6502 selector | 15 B | 8 B | **23 B** | `c1ad92721dfbc72b030bdd338e1e9d88002f522952568788cf035b749a51ecf5` | 89 oracle cases; [CI run 52889010836](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52889010836) |
| 8086 mask selector v2 | 17 B | 8 B | **25 B** | `d413cf3ce547a5a1804495528f38f596d4b28e308e39e3a357198be15a6042d2` | 89 oracle cases; ordinary and `-Ox` identical; [CI run 52889758949](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52889758949) |

### Why the two-byte Knight table disappeared

The mailbox stride is ten cells. The Knight's forward jumps are therefore
`-21` and `-19`, which equal `-10 + (-11)` and `-10 + (-9)`. The eight-byte
common direction table already contains `-11` and `-9`. Instead of storing
`EB ED` as a second table, the caller biases the source-low register by -10
for Knights and points to the common table's two-byte slice. For every other
piece, the original source-low value is passed unchanged.

This is a data-layout optimization rather than a compiler guess: the
coordinate identity proves that the two Knight offsets can be represented
using existing bytes. The Z80 code remains 10 bytes; the SM83 code remains
11 bytes; the 8080 code remains 12 bytes. Their only image-size reduction is
the two removed table bytes. Each test harness independently supplies the
biased register value and compares the actual machine result with the shared
Python Shogi mailbox oracle.

The 6502 version also has a compact return ABI. The common eight-byte table
is retained; its 15-byte code returns the page-relative target in X. A found
zero byte sets Z=1/N=0, while exhausting the list underflows Y and sets N=1.
One shared RTS handles both paths. The board page is aligned at `$2000`, with
the playable mailbox beginning at `$2001`; the test converts the returned
page-relative offset back to the oracle's mailbox-relative square number.

The 8086 helper preserves its 17-byte mask-driven loop but reduces the
direction list from ten bytes to eight. Its old table was ordered
`-11,-10,-9,-1,+1,+9,+10,+11,-21,-19`, with the Knight mask selecting the
last two values. The new mask selects entries 0 and 2 (`-11,-9`), while the
caller supplies DI as the source address minus 10 for a Knight. Therefore the
candidate offsets remain exactly `-21` and `-19`. Other pieces keep their
unmodified source address and mask bits. The loop now examines eight bits;
the source-selection and piece-to-mask conversion are still outside the
payload.

The 25-byte DOS COM-format helper passed 89 oracle cases. The suite checks
each piece on both file edges, Knight positions at both top corners, blocked
destinations, the initial position, and deterministic randomized boards.
The test confirms ordinary NASM and `-Ox` produce byte-identical images.
Because the code uses `ADD BL,AL`, its source and candidate addresses must
remain within the same 256-byte page; the 10×13 test mailbox and the Knight
bias satisfy that contract. CI: [run 52889758949](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52889758949).
SHA-256: `d413cf3ce547a5a1804495528f38f596d4b28e308e39e3a357198be15a6042d2`.

The 8086-specific result uses a slightly different input ABI from the
Z80/8080 helpers: DI is the caller-supplied source pointer, DX is an eight-bit
direction mask, SI points to the eight-byte vector table, and CX starts at
eight. For Knights only, DI is pre-biased by -10 and the mask selects the
existing -11/-9 table entries. The helper uses ADD BL,AL, so this caller bias
must keep the selected source and all candidate targets in the same 256-byte
page. The 89-case Unicorn run verifies both file edges and top-corner Knight
positions under that page-local mailbox contract.

The 89 cases per current helper include the initial position, each unpromoted
piece class, blocked candidates, both file edges, Knight top-corner
no-move cases, and deterministic randomized boards. The SM83-linked image
is executed with a Z80 emulator for the shared base-opcode subset; that is not
a full Game Boy boot test.

**Scope reminder:** these are selected-source, one-step pseudo-legal helper
payloads. They do not scan for a source piece, trace sliding rays, implement
promotions, drops, king safety, checkmate, repetition, USI, input/output,
board initialization, or a playable game. They cannot be compared as whole
Shogi applications or used as a standalone Guinness record claim.

---

Research snapshot: 2026-12-30. These are **measured helper payloads/subroutines**, not standalone Shogi games. They are deliberately listed by input contract and included data rather than sorted into one misleading leaderboard.

## Verified measurements

| Image | CPU / format | Bytes | What it does | Included in the image | Caller-supplied state not counted | Verification |
|---|---|---:|---|---|---|---|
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

- The 20 B Z80, 21 B Z80, 21 B SM83, 22 B 8080, 28 B 6502, 27 B 8086, 45 B 8086, 61 B 8086 and 75 B 8086 entries implement different entry conventions and different amounts of source selection. Their raw helper sizes are useful engineering measurements, but they are **not directly comparable as complete programs**.
- The 20/21 B Z80, 21 B SM83, 22 B 8080, 28 B 6502, 27 B 8086 and 45 B 8086 helpers test one selected piece. Their caller must select a source and provide a piece-specific direction representation.
- The 61 B routine scans a board but does not provide board setup, move input/output, turn management, full move rules, or game adjudication.
- The 75 B image is an entry-point COM profile but still relies on caller-provided board state.
- None implements promotion, hands/drops, slider rays, king-safety filtering, checkmate, repetition, or complete Shogi.
- The smallest verified human-playable standard-start terminal engine remains 4,144 B; it is a different and substantially broader contract.

The proposed Guinness title is for a standalone program that plays Shogi. These component measurements are engineering benchmarks, **not Guinness record attempts or evidence that a complete Shogi game fits in these byte counts**. The final accepted metric, platform and evidence requirements must come from Guinness-specific guidelines.
