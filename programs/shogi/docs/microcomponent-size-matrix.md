# Shogi microcomponent size matrix

Last reviewed: 2026-12-31

This matrix compares **small helper components**, not complete Shogi games. A component's byte count is meaningful only with its caller ABI, board encoding, memory assumptions, supported move rules, and test contract. The rows below are not interchangeable implementations.

## Measured candidates

| Target | Raw image | Code + embedded data | Caller work excluded | Verification |
|---|---:|---:|---|---|
| Z80 one-source selector, strict base instruction set | **20 B** | 10 B code + 10 B direction data | Caller selects source piece and per-piece vector list, supplies count/registers and same-page board address | 71 independent one-step oracle cases passed; SHA-256 `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`; [CI run 52911161352](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911161352) |
| Z80 integrated mailbox selector | **77 B** | 67 B code/descriptors + 10 B direction data | Caller supplies 130-byte mailbox and stack; 00=empty/White, 01..08=Black, FF=sentinel | Scans mailbox, dispatches 8 unpromoted piece kinds and returns first one-step pseudo-legal candidate; 71 oracle cases passed; SHA-256 `a756c4e6213d82e1b4ff87dec4721477fecc892467505ce61846f2d49fa72743`; [CI run 52911526881](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911526881) |
| MOS 6502, NMOS-compatible | **28 B** | 18 B code + 10 B direction data | Selects source piece and vector-list slice; sets zero-page pointer, source offset and Y count | 71 independent oracle cases; CI run [52678136003](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52678136003) |
| 8086 DOS COM selector | **91 B** | Code and piece-direction tables in one COM image | Scans the 130-byte mailbox to find a source; fixed Black-side selector ABI | 71 independent oracle cases; CI run [52048388353](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52048388353) |
| 8086 DOS COM RAM-input move generator | 145 B | Code and tables | Caller supplies board and side; emits all pseudo-legal board moves | 69 independent board cases |
| Linux x86-64 text-only human game | **4,144 B** | Stripped, one-load ELF | No GUI; human input, ASCII board/hands, deterministic legal CPU reply | Extended terminal interaction and size-matrix CI run [52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778) |

The 20-byte Z80 image is the smallest current size candidate, but it is not yet a verified test result. The 28-byte 6502 component is the smallest fully verified image in this table. Neither is a standalone game. Their callers supply the selected piece and movement-list metadata. The 91-byte 8086 component performs a board scan itself, so its larger size includes work that is external to the 8-bit routines. Do not claim that the 20-byte image is a 20-byte Shogi game.

The 4,144-byte Linux executable is the relevant small, human-playable candidate in this set. It is not byte-for-byte comparable to the raw Z80/6502 subroutines: it includes input/output, position state, move legality, and the game loop. It starts from the standard position and has documented limits on SFEN, repetition history, and tournament adjudication. See [terminal/README.md](../terminal/README.md).

## Why the Z80 candidate is currently smallest

The 20-byte Z80 image contains this routine:

```asm
selector:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        or a
        ret z
        djnz selector
        ret
```

The instruction sequence is 10 bytes. The embedded direction vectors add 10 bytes. The routine uses the fact that the board and source share a 256-byte page: adding the signed square offset to the source's low byte is enough to form the target address in L, while H remains unchanged. The board encoding makes zero mean empty or White-occupied, so `OR A` followed by `RET Z` tests whether the candidate is available. `DJNZ` combines the loop counter decrement and branch in two bytes.

This is a representation/ABI optimization, not evidence that Z80 is universally superior. The caller must already know which piece is being considered, where its direction list starts, and how many offsets it contains. The test also verifies only adjacent one-step candidates; sliding rays are not traced.

## Why the 6502 candidate is 28 bytes

The 6502 version uses indirect-indexed vector loading, zero-page state, and a compact backwards loop. `DEY/BPL` terminates when the 8-bit count underflows, avoiding an explicit zero comparison. It uses a JSR/RTS calling convention and returns the candidate offset in X with success in carry. Its board base is arranged so source and candidate squares can be addressed in one page.

The 6502 routine and Z80 routine share a similar caller-supplied-source contract, but their board encodings and ABIs differ. Their raw sizes can be compared as implementation artifacts; they are not yet a perfectly identical instruction-for-instruction benchmark.

## Architecture decision

For the **smallest selector component**, continue optimizing the Z80 20-byte candidate first, but do not promote it to the verified-baseline column until the fixed 71-case harness passes. Keep the verified 6502 28-byte version as an independent architecture comparator and the 8086 91-byte version as the integrated board-scanning comparator.

For a **standalone playable game**, keep the freestanding Linux terminal build as the correctness-oriented baseline. DOS COM, Z80, or 6502 should only replace it after the same complete interaction and legal-move contract has been implemented and independently tested. A flat binary format removes executable headers and runtime dependencies, but it does not remove the bytes needed for board initialization, input/output, game state, or Shogi rules.

## Next experiments, ordered by expected information gain

1. **Z80 instruction/data split:** inspect the exact 20-byte image and test whether the direction table can be shared, overlapped with unreachable bytes, or represented by a smaller per-piece encoding without increasing caller-side requirements. Count caller code if the calling convention changes.
2. **Z80 board-scan compression:** reduce the 77-byte image by combining descriptor lookup with direction-table offsets, using fall-through layouts, and measuring whether a different board encoding removes tests without growing caller code. Keep the 77-byte image as the verified integrated baseline.
3. **Sliding pieces:** add ray traversal for lance, bishop, and rook, then horse/dragon extensions. Keep the one-step result as a separate baseline; do not call it a full move generator.
4. **Full game parity:** add board setup, text input/output, move application, hands, promotions, legal-move filtering, and end conditions on each candidate architecture. Compare only binaries that pass the same reference transcript suite.
5. **Compiler/assembler sweep:** record exact assembler versions, raw image hashes, and ordinary/optimized builds. Do not assume a flag helps unless the resulting bytes change and all tests still pass.

## Prior art and references

- [LeanChess](https://leanchess.github.io/) reports a 288-byte DOS COM chess program and discusses 80186 `PUSHA/POPA` instruction-size savings. Its author notes that 8-bit CPUs can encode some equivalent operations more compactly. Chess is not Shogi, and its rule set is not a directly comparable benchmark.
- [Super Micro Chess Engine](https://smmax.sourceforge.net/) reports 455 bytes for a reduced DOS assembly chess program and 583 bytes for its full-FIDE version. These figures show how much the behavior contract affects size.
- [Toledo Atomchess](https://github.com/nanochess/Toledo-Atomchess) documents 326-byte x86 code and a separate 779-byte fuller-movement edition. Again, these are chess implementations, not Shogi.
- [NASM documentation: flat binary output](https://www.nasm.us/doc/nasm09.html) explains that `bin` output contains only the bytes authored for the image, making it suitable for DOS COM and other raw-binary use cases.

## Acceptance rule

A candidate is accepted only when the exact emitted image is measured, hashed, and executed by an independent oracle. Report code bytes, embedded data, caller code, external workspace, loader/runtime assumptions, and supported behavior separately. No result in this document is a Guinness World Records claim or approval.
