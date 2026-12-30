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

- 71 deterministic cases passed.
- Includes the standard-position pawn and lance, all 14 piece kinds (including promoted minors, Horse and Dragon), a fully blocked knight, and 60 seeded random boards.
- The binary was uploaded as a GitHub Actions artifact in the same run.

## Limits and comparison

This component does not scan the board for a source piece. The caller must select the piece, choose the direction-list pointer and count, and initialize the registers. It handles Black-side piece kinds 1 through 14. The caller maps promoted minors to the Gold direction list and Horse/Dragon to the eight-neighbor list; this works because the selector only needs one adjacent legal destination. It does not initialize a board, read input, print output, enumerate every move, handle promotion choice, drops, hands, king safety, check/checkmate, repetition, or game management.

The 26-byte 8086 comparator in `../dos8086/shogi_single_source_abi.asm` implements the same selected-source operation and passed the same 71-case oracle suite. Its full 16-bit address addition is less restrictive than the Z80 candidate's same-page layout. The 91-byte 8086 selector is a different, larger contract: it scans the board and selects the first move itself. Do not rank these as identical interfaces.

The smallest verified human-playable standard-rule-oriented Shogi program remains the separate 4,144-byte freestanding Linux x86-64 terminal game. The 20-byte result is a component measurement only.
