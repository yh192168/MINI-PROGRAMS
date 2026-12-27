# DOS 8086 Chess optimization log

## 2026-12-27 — Platform decision

- Primary minimum-size target changed from Linux x86-64 ELF to 16-bit DOS COM / 8086 assembly.
- Flat COM avoids ELF/MZ headers, C runtime startup, dynamic loading, and linker metadata.
- Toolchain: NASM -f bin; DOS character I/O for the eventual complete game.
- Existing Linux terminal game remains a reference profile.

## 2026-12-27 — Knight pseudo-legal component, measured experiments

- 44 B prototype: source square in SI; internally loaded direction table and count; output count in CX. GNU as / objcopy probe measured 44 B.
- 37 B revision: removed the DX output counter and final CX copy. Caller derives output count from the DI pointer difference. NASM default and -Ox builds matched; 1,064 independent board cases passed. SHA-256: 1866839ea400548fd9754357b19594858371592f5a244ebd6eed0a3dba94548d.
- 35 B revision: source square moved to caller-preloaded BP, removing MOV BP,SI. NASM default and -Ox builds matched; 1,064 independent board cases passed. SHA-256: 2ff98d6571ee01853ca2c1ac6b234d32946d2d4c55fa541bf6f0986dff48a924.
- 27 B register-preloaded revision: caller provides BP, BX, SI, CX; embedded eight-byte direction table remains included in the count. NASM default and -Ox builds matched; 1,064 independent board cases passed. SHA-256: b9df521b2245cde43de5c673b342490949c1e821d3a4aa78ec1c7293e685d791.
- Output representation: destination squares are emitted as one-byte 0x88 indices using STOSB rather than 16-bit words. The output buffer requirement is eight bytes instead of sixteen.
- NASM/Unicorn CI run 52041134734 passed the current 35 B, 27 B, 31 B, and 23 B byte-output files. Each passed NASM default vs -Ox byte comparison and 1,064 independent board cases. SHA-256 values: 35 B `760009b7cca7badbbb7ca58fbd6a3965c0ac98b59854f086286e52b545a3b033`; 27 B `9af0308ca9a1c76f36d6a82cf4ea46f0e41b22e2b60414745ba312bfeb840f1`; 31 B `f4701a8a0d5f83f02eec58a557f93f120badc28104a9b1b045af5ece88bba3e8`; 23 B `118e2c982a93e46878ac98c0d627bb9ad13e9879f3b818cb62fcd929b3d48c94`.

## 2026-12-27 — Sentinel-border optimization

- The explicit 0x88 range check can be removed when the caller supplies a 256-byte board where every invalid mailbox cell and every byte 80h..FFh contains the friendly-blocker value 1.
- A 31 B standard-register version and a 23 B register-preloaded version were added. Both include their full eight-byte direction table.
- This moves boundary validation from instructions into caller-provided board data. The additional 128 board bytes are an external memory precondition, not hidden executable code.
- A 22 B inline fall-through variant removes RET and places the direction table before the entry point. It requires caller-preloaded registers and a defined continuation immediately after the fragment. It is not a callable routine or standalone COM game.
- The 22 B inline fall-through candidate has its direction table before its entry and has no RET. It requires caller-preloaded registers and an immediate continuation after the fragment; it is not a callable routine or standalone executable. Current CI verification is pending.
- A generic 35 B knight/king leaper image was added: 19 B shared code plus 8 B knight offsets and 8 B king offsets. The caller selects the table through SI and supplies CX=8. This consolidates two leaper move classes in one image but does not test whether a king destination is attacked. NASM/Unicorn run 52041838982 passed 2,128 independent cases (1,064 for each move class). SHA-256: a4d3a1199f9fdb1061070cd3b53d65059fca805901f446357b013cef3d08ee6b.
- A 31 B sentinel-border shared leaper image was also added: 15 B code plus 16 B of tables. It uses the 256-byte padded board to eliminate the explicit 0x88 boundary test. Current CI verification is pending.
- A 36 B shared ray kernel for bishop, rook, and queen was added. It uses 28 B code and an 8 B direction table: bishop uses entries 0–3, rook 4–7, and queen all 8. It emits the first enemy capture then stops at the next blocker. It does not check king safety or pins. CI verification is pending.
- An 87 B bundle was added, combining the shared leaper kernel (15 B), ray kernel (28 B), pawn kernel (16 B), and all 28 B of tables. It provides seven caller-selected profiles: knight, king, bishop, rook, queen, white pawn, and black pawn. Pawn behavior is limited to one-step pushes and diagonal captures. It excludes check legality, castling, pawn double-step, promotion, and en passant. NASM/Unicorn verification is pending; even if it passes, the bundle is not a standalone or playable chess program.

## Scope

All current candidates generate only knight pseudo-legal destination squares. They do not test whether the source contains a knight, whether moving exposes the king, whether a king destination is attacked, or any other piece's movement. None is a complete playable chess game. The eventual complete DOS game must be measured and reported as a separate binary profile.
