# First measured size baselines

Measurement run: [GitHub Actions #51771614157](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51771614157)  
Source commit: `0a1895c4d0c48cdac91bb55a7108dba22be355bd`  
Target: Linux x86-64  
Compiler: `cc (Ubuntu 15.2.0-16ubuntu1) 15.2.0`  
Common size flags:

```text
-std=c11 -Os -flto -ffunction-sections -fdata-sections
-fno-ident -fno-stack-protector -fno-pie
-fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer
-no-pie -Wl,--gc-sections -Wl,--build-id=none -s
```

## Results

| Candidate | Bytes | Executable format / runtime | SHA-256 |
|---|---:|---|---|
| Othello freestanding | **1,000** | Static x86-64 ELF; Linux syscalls; one RX load segment | `a7dba9c91aad64357550a2bbab638dea5cdab81d41bec8e5c0559b737cd3f6ba` |
| Othello C runtime | 14,336 | Dynamic x86-64 ELF; glibc and ELF interpreter | `81b158d0319ac0baf1a0c20964c7a2b12113ccfde925cb0ab8a8409975fd77a5` |
| Chess legal-move opponent | 14,368 | Dynamic x86-64 ELF; glibc and ELF interpreter | `e95234dc94fa70922089de1ae042ecab4fd45e451bc0ff990ee886ae669f2e83` |
| Pong terminal game | 14,456 | Dynamic x86-64 ELF; glibc, POSIX terminal APIs | `0532dd6e07aee781239817c4f552bf18aa02d9c7e417fe511f75daa4fac16ee9` |

The Othello freestanding build additionally uses `-ffreestanding -fno-builtin -nostdlib -static -no-pie -Wl,-e,_start -Wl,-T,programs/othello/tiny/elf-x86_64.ld`. It has no C-library or dynamic-loader dependency. Its input/output still depends on the Linux x86-64 syscall ABI; this is not a bare-metal executable.

## What the sizes mean

- **Othello 1,000 B** is a position-to-move selector. It reads a 64-square position and side to move, then returns the lowest-index legal move, `PASS`, or `END`. It does not implement interactive board input, disc-flipping state updates, or a graphical interface. The readable reference engine supplies the full move-application API.
- **Chess 14,368 B** reads FEN and returns one legal UCI move. It includes legal-move filtering, castling, en passant, and promotion as defined in `programs/chess/SPEC.md`; draw-history adjudication remains out of scope.
- **Pong 14,456 B** is the complete POSIX terminal game, including keyboard input, rendering, CPU paddle, scoring, and game end.

The dynamic executable sizes exclude the separately installed C runtime and dynamic loader. Therefore, these figures must not be compared directly with the statically linked 1,000-byte Othello ELF, DOS COM files, Z80 binaries, or each other as if they implemented the same behavior. The table is a reproducible first baseline, not a smallest-program record.

## Verification

The Othello libc and freestanding candidates both passed the independent Python differential protocol test over **737 positions**. The chess reference tests passed standard perft depth 3 (`8,902`) and Kiwipete depths 1 and 2 (`48`, `2,039`), plus castling, en passant, promotion, checkmate, and stalemate fixtures. Pong's deterministic kernel tests passed wall/paddle collisions, scoring, serve, CPU movement, and win-condition cases.
