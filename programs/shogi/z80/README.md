# Z80 Shogi single-source selector v2

**Measured binary: 20 bytes**  
**SHA-256:** `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`  
**CI:** [Z80 Shogi size probe #27](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52677886344)

This is the smallest currently verified Shogi-related component in this repository. It is a flat Z80 code/data image assembled at `ORG 0x8000`. It is a callable selector component, **not a standalone program or a playable Shogi game**.

## Exact caller contract

The caller must select a valid Black piece and supply its direction-list selection:

- `H`: high byte of the source square address.
- `C`: low byte of the source square address.
- `HL`: source square address; the routine uses `H` as the board page and replaces `L` with each candidate target.
- `DE`: pointer to the first signed direction byte.
- `B`: number of direction bytes to examine, from 1 through 8.

The board and source must fit within the same 256-byte page. Board values are encoded as:

- `00h`: empty or White-occupied; either is a candidate destination.
- `01h..08h`: Black pieces; blocked.
- `FFh`: sentinel / off-board; blocked.

On success, the Z flag is set and `HL` is the target address. If no direction is available, the Z flag is clear and `B=0`. The caller already knows the source square.

## Why it is 20 bytes

The binary consists of a 10-byte selector and 10 bytes of shared direction data.

| Part | Bytes | Reason |
|---|---:|---|
| Selector routine | 10 | One loop reads a signed offset, adds the source low byte, checks the target, and returns on the first open square |
| Common direction data | 8 | Shared by pawn, lance, silver, gold, bishop, rook and king |
| Knight direction data | 2 | The two forward knight jumps |
| **Total** | **20** | Flat binary; no header or relocation table |

The key instruction-level advantage is that Z80 can perform the central operations in single-byte instructions: `LD A,(DE)`, `INC DE`, `ADD A,C`, `LD L,A`, `LD A,(HL)`, `OR A`, and conditional `RET Z`. `DJNZ` supplies the compact bounded loop.

For sliders, ray tracing is unnecessary when the contract asks only for one available move: if the first square along a ray is empty or enemy-occupied, that adjacent move is already a valid pseudo-legal move; if it is blocked by a friendly piece or sentinel, no farther square on that ray can be reached.

## Verification

The maintained test uses the independent, emulator-independent Shogi move oracle. It assembles the exact source, checks the 20-byte output, executes it in the Z80 emulator, and compares the returned target with the oracle.

- 77 deterministic cases passed.
- Includes the standard-position pawn and lance, all 14 piece kinds (including promoted minors, Horse and Dragon), a fully blocked knight, and 60 seeded random boards.
- The binary was uploaded as a GitHub Actions artifact in the same run.

## Full-board selector variants

Eight Z80 profiles now search the compact board for the first source
piece with an available one-step candidate. These remove the requirement that
the caller select a source square before calling the helper.

| Source | Size | Caller board format | Oracle tests | SHA-256 |
|---|---:|---|---:|---|
| `shogi_first_move_compact_meta.asm` | **47 B** | Reordered vector table; count in low nibble, offset in high bits; B status | 132 | `d5a13ea8cb9a10a13a9cdbb4f459ea301a3f228a87080088502dca9fdd0ce0cf` |
| `shogi_first_move_status_b.asm` | 48 B | Sign-packed board; B>0 found, B=0 no move; special final sentinel | 132 | `93b43a4aac6d3f7948310d0bef135302aafd5799dea018644235dbb83d7265bc` |
| `shogi_first_move_signpacked_carry.asm` | **48 B** | Carry-propagating sentinel scan; C=source, HL=target | 132 | `f41f411150704b36102095bd52d29b62cc3b11c832020e2d66bed28e6d035e79` |
| `shogi_first_move_signpacked_ret.asm` | **49 B** | Direct `RET Z` on target found; C=source, HL=target | 132 | `e0f730bd9e6892dccb02ae8a2ea177a487c0865062370e6a533cd8d1868ffe65` |
| `shogi_first_move_signpacked.asm` | **51 B** | Sign-bit board classification; packed count/offset; returns source low byte in C | 132 | `24af795d9cd4933d6c5a863460da8340045f7d63a8193377fc20a941936c8d28` |
| `shogi_first_move_inline.asm` | **53 B** | Same packed board; inlined candidate loop; returns source low byte in C | 132 | `5924415c21dd5772ec9083163bfd8c775833ab65a8cedac7ae1fe49da2d4cd37` |
| `shogi_first_move_packed.asm` | **60 B** | Packed direction-count/offset metadata in each Black piece byte | 132 | `60757bc740b39ddfe39b0984e27bd161c9d6e729c2134771d359d78bf3f720ce` |
| `shogi_first_move.asm` | **79 B** | Compact piece classes 1..7, with an embedded class-to-vector table | 132 | `f7713a24a3bfd9db87358ef270f91627723755a81cd359065b08aa8a07b1d40a` |

All are raw Z80 code/data images assembled at ORG `8000h`, scanned against a
256-byte page at `2000h`, and compared with the independent Shogi move oracle.
The exact candidates and their 132-case test runs are in
[Z80 CI run #50](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52679636034) and [the later inlined-selector run](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52680415210).

### 47-byte compact-metadata B-status profile

This is the smallest verified full-board Z80 selector in the current matrix.
It changes the direction data order and metadata layout so both fields can be
decoded without an increment instruction.

- Size: **47 bytes**.
- SHA-256:
  `d5a13ea8cb9a10a13a9cdbb4f459ea301a3f228a87080088502dca9fdd0ce0cf`.
- Verification: 132 independent oracle cases passed in
  [Z80 CI run #133](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52684635552).
- Entry: `first_move` at `800Ah`; 10 bytes of vector data precede it.
- Board page: `2000h..20FFh`.
- Return: `B>0` means a candidate was found; `B=0` means no candidate.
  On success, C is the source low byte and HL is the target address.

The direction data is reordered to place the two Knight offsets first, followed
by the eight common offsets:

`EB ED FF 01 0A F6 F5 F7 09 0B`

The piece byte stores the vector-data offset in bits 4..6 and the direction
count (1..8, not count-minus-one) in bits 0..3. Bit 7 remains the Black-piece
marker. This gives the following encoding:

| Piece class | Byte | Vector offset | Count |
|---|---:|---:|---:|
| Pawn / Lance | `D1h` | 5 | 1 |
| Knight | `82h` | 0 | 2 |
| Silver | `D5h` | 5 | 5 |
| Gold / promoted minor | `A6h` | 2 | 6 |
| Bishop | `E4h` | 6 | 4 |
| Rook | `A4h` | 2 | 4 |
| King / Horse / Dragon | `A8h` | 2 | 8 |

Empty/White squares are `00h`; ordinary sentinel and unused padding bytes
are `7Fh`. Offset `FFh` is reserved for a dummy one-entry marker `81h`.
Its direction is Knight offset `FFh` (−21), so it checks offset `EAh`,
which is ordinary `7Fh` padding and cannot be accepted. This final dummy
entry forces B to decrement to zero after an exhaustive scan with no move.
When a real target is found, `RET Z` exits before DJNZ, leaving B positive.

The size reduction comes from two related encoding choices. First, moving
the Knight vectors to offset zero makes the remaining shared vectors start at
offset two, so all piece lists begin at offsets 0, 2, 5, or 6. These fit in
three bits. Second, storing the direction count directly as 1..8 in the low
nibble removes the `INC A` required by the earlier count-minus-one encoding.
The source byte is preserved in E temporarily; the sign-bit test uses
`ADD A,A; JR NC`, and the two packed fields are then extracted into E/B.

This uses a different ABI from the 48-byte carry-return variant: the no-move
status is in B rather than carry, and the final board byte must be the
`81h` dummy marker with `7Fh` at the preceding `EAh` target cell. The
caller must build this exact 256-byte page representation.

### 48-byte carry-propagating sign-packed profile

The 48-byte profile retains the 51-byte board encoding and direct success
return, then removes the explicit `SCF` used by the no-candidate path.

- Image size: **48 bytes**.
- SHA-256:
  `f41f411150704b36102095bd52d29b62cc3b11c832020e2d66bed28e6d035e79`.
- Verification: 132 oracle cases passed in
  [Z80 CI run #104](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52683152942).

The scan tests the source byte using `CP 80h; JR C,scan_next`. Empty squares
(`00h`) and the sentinel/padding (`7Fh`) are below `80h`, so the compare
sets carry and the branch skips them. Black-piece metadata bytes are
`80h..FFh`, so they proceed to candidate checking.

Candidate target checking uses `OR A; RET Z`. `OR A` clears carry before
the successful return, so a found move returns with carry clear. If no
candidate is found, the scan is guaranteed to reach board offset `FFh`,
which the caller must reserve as `7Fh` sentinel/padding. The final
`CP 80h` sets carry, and the subsequent `INC L` / `JR NZ` preserve it
when L wraps to zero. The ordinary final `RET` therefore returns carry set
for no move. This replaces the 49-byte variant's explicit `SCF` with a
carry value already produced by the required final sentinel check.

This ABI has a strict memory precondition: all 256 bytes of the scan page
must be supplied, and offset `FFh` must be non-Black sentinel/padding. A
caller that uses a different page layout must preserve that final sentinel.

### 49-byte direct-return sign-packed profile

The 49-byte candidate is the 51-byte sign-packed version with the successful
branch shortened. The inner test is `OR A; RET Z` rather than
`OR A; JR Z,scan_found` followed by a separate `RET`. The target address
already resides in HL, and `OR A` also guarantees carry clear on success.

- Image size: **49 bytes**.
- SHA-256:
  `e0f730bd9e6892dccb02ae8a2ea177a487c0865062370e6a533cd8d1868ffe65`.
- Verification: 132 oracle cases passed in
  [Z80 CI run #104](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52683152942).

### 51-byte sign-packed profile

The 51-byte candidate uses the same direction data, inline scan/check loop,
and return ABI as the 53-byte profile. It changes only the compact board
encoding and the source-piece skip test.

- Entry: `first_move` at `800Ah`; the first 10 bytes are direction data.
- Board: 256 bytes at `2000h`.
- Empty / White piece: `00h`.
- Sentinel and unused page padding: `7Fh`.
- Black piece byte: bit 7 set; bits 4..6 contain direction-count minus one;
  bits 0..3 contain the direction-vector offset.
- Found: C = source low byte, HL = target address, carry clear.
- No candidate: carry set.
- Size: **51 bytes**; SHA-256
  `24af795d9cd4933d6c5a863460da8340045f7d63a8193377fc20a941936c8d28`.
- Verification: 132 independent oracle cases passed in
  [Z80 CI run #90](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52682557651) and [the six-candidate Z80 run](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52683152942).

The board scan uses `OR A; JP P,scan_next`: both zero-valued empty/White
squares and the positive `7Fh` sentinel are skipped in four bytes. Every
Black piece has bit 7 set, so it falls through to candidate processing. This
replaces the 53-byte profile's six-byte empty/sentinel pair of checks.
The new count encoding costs one extra byte to decode (the high nibble stores
count-minus-one), leaving a net saving of two bytes.

| Piece | Packed byte | Count | Vector offset |
|---|---:|---:|---:|
| Pawn / Lance | `83h` | 1 | 3 |
| Knight | `98h` | 2 | 8 |
| Silver | `C3h` | 5 | 3 |
| Gold / promoted minor | `D0h` | 6 | 0 |
| Bishop | `B4h` | 4 | 4 |
| Rook | `B0h` | 4 | 0 |
| King / Horse / Dragon | `F0h` | 8 | 0 |

### 53-byte inlined packed-board profile

The 53-byte image uses the same packed 256-byte board as the 60-byte profile,
but removes the helper `CALL`/return boundary. The direction-check loop is
inlined into the board scan. It also avoids saving and restoring the source
pointer on the stack: the source page is fixed at `20h`, the source's low
byte is retained in C, and the target is returned in HL.

- Entry: `first_move` at `800Ah` (the first 10 bytes are direction data).
- Caller board: 256 bytes at `2000h`, with the packed metadata values in the
  60-byte profile.
- Found: C = source low byte, HL = target address, carry clear.
- No candidate: carry set.
- Size: **53 bytes**; SHA-256
  `5924415c21dd5772ec9083163bfd8c775833ab65a8cedac7ae1fe49da2d4cd37`.
- Verification: 132 independent oracle cases passed in
  [Z80 CI run](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52680415210).

The 7-byte reduction from 60 to 53 bytes comes from replacing
`CALL selector; JR Z,found` and the separate selector's two return
instructions with a single inline loop, then using C as the source-low-byte
return instead of pushing the source pointer and popping it into DE. This is
a narrower return ABI than the 60-byte profile, which returns the full source
address in DE.

### 60-byte packed-board profile

The 60-byte image begins with the 10-byte direction data. The entry point is
`first_move` at `800Ah`; call that address, not the vector-data base at
`8000h`.

The caller prepares a 256-byte board page at `2000h`. Empty squares and White
pieces are encoded as `00h`; sentinels and unused page padding are `FFh`.
Black piece bytes encode the direction-list length in the high nibble and
the start offset in the low nibble:

| Piece class | Byte | Direction slice |
|---|---:|---|
| Pawn / Lance | `13h` | Common table + 3, count 1 |
| Knight | `28h` | Knight table + 0, count 2 |
| Silver | `53h` | Common table + 3, count 5 |
| Gold / promoted minor | `60h` | Common table + 0, count 6 |
| Bishop | `44h` | Common table + 4, count 4 |
| Rook | `40h` | Common table + 0, count 4 |
| King / Horse / Dragon | `80h` | Common table + 0, count 8 |

The program initializes the direction-table page register, scans the full
256-byte board page, decodes the two nibbles from the piece byte, and calls
the same short selector loop. On success it returns source address in DE,
target address in HL, and carry clear. If no source has an available
candidate, carry is set. The caller must preserve the compact board encoding
and the page layout.

The key reduction from 79 to 60 bytes is **removing the 14-byte piece lookup
table**. The 79-byte version reads a class ID and looks up an offset/count
pair. The 60-byte version stores that pair directly in the board byte, so
the decode replaces table addressing. This saves 19 executable/data bytes
at the cost of a more specialised caller-side board representation.

### 79-byte compact-class profile

This version stores a simple class ID (1..7) in the board, then uses an
embedded 14-byte table of offset/count pairs. It enters at `8000h`, scans
the same 256-byte page, and has the same source/target return convention.
Its board format is easier to construct than the nibble-packed variant, but
the executable includes the extra mapping table.

### Scope boundary

Neither full-board selector is a complete Shogi game or a full legal-move
generator. All eight select the first *one-step pseudo-legal* candidate. Sliding
pieces are represented by their first adjacent step only; there is no ray
tracing, promotion choice, hand/drop logic, king-safety filtering, check
evasion, uchifuzume, repetition, text input/output, turn loop, or game-end
adjudication. Board construction and conversion into the compact 256-byte
representation are caller work and are not counted in the executable.

The 47-byte compact-metadata B-status result is currently the smallest full-board selector. The 48-byte carry-return variant is an alternative ABI that avoids the special dummy marker and returns status in carry. The 49-byte direct-return and 51-byte sign-packed profiles provide alternative status/return ABIs; the 53-byte and 60-byte packed profiles provide alternative metadata/return ABIs. The 60-byte result is smaller than the 79-byte version under its specified
prepacked-board ABI. It is not automatically smaller once caller-side board
conversion is included. The 4,144-byte Linux x86-64 terminal game remains
the separate human-playable standard-start profile.

## Limits and comparison

This component does not scan the board for a source piece. The caller must select the piece, choose the direction-list pointer and count, and initialize the registers. It handles Black-side piece kinds 1 through 14. The caller maps promoted minors to the Gold direction list and Horse/Dragon to the eight-neighbor list; this works because the selector only needs one adjacent legal destination. It does not initialize a board, read input, print output, enumerate every move, handle promotion choice, drops, hands, king safety, check/checkmate, repetition, or game management.

The 26-byte 8086 comparator in `../dos8086/shogi_single_source_abi.asm` implements the same selected-source operation and passed the same 71-case oracle suite. Its full 16-bit address addition is less restrictive than the Z80 candidate's same-page layout. The 91-byte 8086 selector is a different, larger contract: it scans the board and selects the first move itself. Do not rank these as identical interfaces.

The smallest verified human-playable standard-rule-oriented Shogi program remains the separate 4,144-byte freestanding Linux x86-64 terminal game. The 20-byte result is a component measurement only.
