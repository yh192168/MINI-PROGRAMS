# Shogi microcomponent size matrix

Last reviewed: 2026-12-31

This matrix compares **small helper components**, not complete Shogi games. A component's byte count is meaningful only with its caller ABI, board encoding, memory assumptions, supported move rules, and test contract. The rows below are not interchangeable implementations.

## Measured candidates

| Target | Raw image | Code + embedded data | Caller work excluded | Verification |
|---|---:|---:|---|---|
| Z80 one-source selector, strict base instruction set | **20 B** | 10 B code + 10 B direction data | Caller selects source piece and per-piece vector list, supplies count/registers and same-page board address | 71 independent one-step oracle cases passed; SHA-256 `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`; [CI run 52911161352](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911161352) |
| Z80 integrated mailbox selector v6 | **63 B** | 37 B instructions + 16 B descriptors + 10 B direction data | Caller supplies a 130-byte mailbox and stack; 00=empty/White, 01..08=Black, FF=sentinel | Reverse scan; scan loop passes precomputed `A=2*(kind-1)` into selector; 8 unpromoted kinds; 72 oracle cases passed; SHA-256 `bebfcb38b55148b518277a6a0edf51b2def4c64aa0db110d4d5143336326139c`; [CI run 52922001313](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52922001313) |
| Z80 integrated mailbox selector v10 | **55 B** | 29 B instructions + 16 B descriptors + 10 B direction data | Same 256-byte page: image 8000h..8036h; leading guard 807Dh; mailbox 807Eh..80FFh | `LD D,H` shares page; forward scan wraps at 00h; explicit guard catches upper-left knight -21 offset; 72 oracle cases passed; SHA-256 `f5062d4f58805454745240e30fbb8aad9a1133bdf141bdf8f4febf83a5dc2c09`; [CI run 52924434680](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52924434680) |
| Z80 integrated mailbox selector v9 | **57 B** | 31 B instructions + 16 B descriptors + 10 B direction data | Board encoding: Black kinds 00h..07h; empty/White C0h..CFh; sentinel 80h | `ADD A,A / JR C` maps Black piece code to descriptor offset and skips non-Black cells; `BIT 6,(HL) / RET NZ` detects legal destinations; 72 oracle cases passed; SHA-256 `ed4c52e12711934b7be8ed88be8b9d80743114942faf84e2a900a575aab7ff16`; [CI run 52923827325](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52923827325) |
| Z80 integrated mailbox selector v7 | **58 B** | 32 B instructions + 16 B descriptors + 10 B direction data | Caller supplies 130-byte mailbox and stack; 00=empty/White, 01..08=Black, FF=sentinel | Inlined single-use selector into reverse scan; eight unpromoted piece kinds; 72 oracle cases passed; SHA-256 `fdf3143db4cfe2dbdb8f3c01571c9d902de4d7d59453d54a03a7bd5384730594`; [CI run 52922335582](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52922335582) |
| Z80 shared-page layout experiment v8 | **59 B** | 33 B instructions + 16 B descriptors + 10 B direction data | Board at 8001h–8082h, code starts at 8083h; caller supplies mailbox and stack | 72 oracle cases passed; SHA-256 `3876c5748da1a4726d1b2827e4b9c4011e3f56c7e4ec0c41db3f6e5804d32904`; [CI run 52922817451](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52922817451); 1 byte larger than v7 |
| Z80 integrated mailbox selector v5 | **66 B** | 40 B instructions + 16 B descriptors + 10 B direction data | Same board/stack contract; scan pointer restored from C on failed source search | Removes caller PUSH/POP/EX sequence; 72 oracle cases passed, including a multi-rejected-source regression; SHA-256 `74ac6ea133b2bbb0f50f2fec3b2f34594c6b32234ff885b9511892ed722ed1cf`; [CI run 52921854662](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52921854662) |
| Z80 integrated mailbox selector v4 | **68 B** | 42 B instructions + 16 B descriptors + 10 B direction data | Caller supplies a 130-byte mailbox and stack; 00=empty/White, 01..08=Black, FF=sentinel | Reverse board scan; descriptor order [count,pointer]; preserves H=20h from caller; 8 unpromoted piece kinds; 71 oracle cases passed; SHA-256 `f677049cd1a9606585e6ed639785e54fdcf8d34d50af93cebc92d2e697b1fb2d`; [CI run 52921517074](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52921517074) |
| Z80 integrated mailbox selector v3 | **71 B** | 45 B instructions + 16 B descriptors + 10 B direction data | Same mailbox/stack contract; reverse scan | Reverse scan ends on low-byte wrap; 71 oracle cases passed; SHA-256 `f16859a33bc3d3502b7a1692540a87c0bb1c4c0ff33b50cc38b5db657c25d5e8`; [CI run 52921241771](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52921241771) |
| Z80 integrated mailbox selector v2 | **75 B** | 49 B instructions + 16 B descriptors + 10 B direction data | Caller supplies a 130-byte mailbox and stack; 00=empty/White, 01..08=Black, FF=sentinel | Board scan + dispatch of 8 unpromoted piece kinds; 71 oracle cases passed; SHA-256 `4db7b7436a0f2eda22cf488a8a78406d4eba94f8b256dca1b43d34be35bcd242`; [CI run 52911959252](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911959252) |
| Z80 integrated mailbox selector v1 | **77 B** | 51 B instructions + 16 B descriptors + 10 B direction data | Same 130-byte mailbox/stack contract as v2 | Verified predecessor; 71 oracle cases passed; SHA-256 `a756c4e6213d82e1b4ff87dec4721477fecc892467505ce61846f2d49fa72743`; [CI run 52911526881](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911526881) |
| MOS 6502, NMOS-compatible | **28 B** | 18 B code + 10 B direction data | Selects source piece and vector-list slice; sets zero-page pointer, source offset and Y count | 71 independent oracle cases; CI run [52678136003](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52678136003) |
| 8086 DOS COM selector | **91 B** | Code and piece-direction tables in one COM image | Scans the 130-byte mailbox to find a source; fixed Black-side selector ABI | 71 independent oracle cases; CI run [52048388353](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52048388353) |
| 8086 DOS COM RAM-input move generator | 145 B | Code and tables | Caller supplies board and side; emits all pseudo-legal board moves | 69 independent board cases |
| Linux x86-64 text-only human game | **4,144 B** | Stripped, one-load ELF | No GUI; human input, ASCII board/hands, deterministic legal CPU reply | Extended terminal interaction and size-matrix CI run [52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778) |

The 20-byte Z80 image is the smallest verified *caller-assisted subroutine* in this table; it requires the caller to choose a source square and supply the piece-specific direction-list pointer and count. The 55-byte Z80 v10 image is the smallest verified integrated mailbox selector. Its code, descriptors and direction data share page 80h with the mailbox: the image occupies 8000h..8036h, the leading guard is 807Dh, and the 130-byte mailbox occupies 807Eh..80FFh. It scans forward until the low byte wraps from FFh to 00h, uses `LD D,H` to share the page register, and retains the explicit guard for the extreme -21 knight offset. The 57-byte v9, 58-byte v7, 59-byte shared-page v8, 63-byte v6, 66-byte v5, 68-byte v4, 71-byte v3, 75-byte v2, and 77-byte v1 images are preserved as measured predecessors/experiments. Under this narrow first-Black-one-step-selection contract, v10 is 36 bytes (39.6%) smaller than the 91-byte 8086 board-scanning selector. The board encodings and return ABIs differ, so this is not a perfectly identical binary comparison. The 28-byte 6502 result remains historical: its source and test are absent from the current main tree, so it is not presently reproducible. None of these selector artifacts is a playable Shogi game.

The 4,144-byte Linux executable is the relevant small, human-playable candidate in this set. It is not byte-for-byte comparable to the raw Z80/6502 subroutines: it includes input/output, position state, move legality, and the game loop. It starts from the standard position and has documented limits on SFEN, repetition history, and tournament adjudication. See [terminal/README.md](../terminal/README.md).

## Why the Z80 candidates are small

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

For the **smallest caller-assisted subroutine**, the 20-byte Z80 routine is the verified leader. For the **integrated board-scanning selector**, use the 55-byte Z80 v10 as the active baseline; retain 57-byte v9, 58-byte v7, 59-byte shared-page v8, 63-byte v6, 66-byte v5, 68-byte v4, 71-byte v3, 75-byte v2, and 77-byte v1 as measured predecessors or experiments. The 91-byte 8086 selector remains a second architecture. Compare byte counts together with board encoding, ABI, and exact move-generation contract. The 28-byte 6502 claim is historical until its source and test are restored.

For a **standalone playable game**, keep the freestanding Linux terminal build as the correctness-oriented baseline. DOS COM, Z80, or 6502 should only replace it after the same complete interaction and legal-move contract has been implemented and independently tested. A flat binary format removes executable headers and runtime dependencies, but it does not remove the bytes needed for board initialization, input/output, game state, or Shogi rules.

## Next experiments, ordered by expected information gain

1. **Z80 instruction/data split:** inspect the exact 20-byte image and test whether the direction table can be shared, overlapped with unreachable bytes, or represented by a smaller per-piece encoding without increasing caller-side requirements. Count caller code if the calling convention changes.
2. **Z80 board-scan compression:** reduce the 55-byte image below its current baseline by fusing descriptor lookup with vector-table offsets, overlapping data only where execution cannot enter it, and measuring board-encoding alternatives without moving hidden work into caller code.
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
