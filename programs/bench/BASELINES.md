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


## Freestanding Chess and Pong candidates — GitHub Actions #51775454261

Source commit: `0a29b8af79b5e528b8dfe5cc1c12018a240aa2b0`  
Target: Linux x86-64  
Compiler: `cc (Ubuntu 15.2.0-16ubuntu1) 15.2.0`  
Common flags: `-std=c11 -Os -flto -ffunction-sections -fdata-sections -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer`. Freestanding builds add `-ffreestanding -fno-builtin -nostdlib -static -no-pie`, a custom `_start`, section garbage collection, stripping, and the shared single-segment linker script.

| Candidate | Bytes | Executable format / runtime | SHA-256 |
|---|---:|---|---|
| Chess freestanding FEN → UCI | **4,248** | Static x86-64 ELF; Linux `read`/`write`/`exit` syscalls; no libc or dynamic loader | `b0296e2c41ba3553f4bca73a15a011f931cec7b6766b0af28cebfcc2a50e3f69` |
| Chess C-runtime FEN → UCI | 14,320 | Dynamic x86-64 ELF; glibc and ELF interpreter | `247d901792a37c6f7784feb4b35e67f8684c70720819602380903449d09cff04` |
| Pong freestanding terminal game | **1,728** | Static x86-64 ELF; Linux `ioctl`/`read`/`write`/`nanosleep`/`exit` syscalls; no libc or dynamic loader | `6f684797446ebbc05153245a49765897b84bad04ce5f28cbb5130211113d0d3a` |
| Pong C-runtime terminal game | 14,456 | Dynamic x86-64 ELF; glibc and POSIX terminal APIs | `0532dd6e07aee781239817c4f552bf18aa02d9c7e417fe511f75daa4fac16ee9` |

Chess's FEN tokenizer and decimal parser are local bounded routines, replacing ctype/stdlib/string calls. Pong's tiny front-end uses direct Linux kernel syscalls for TTY mode changes, input, output, timing, and exit. Both share the Othello custom linker script.

Verification in the same CI run:
- Chess reference perft depth 3: `8,902`; Kiwipete depths 1 and 2: `48`, `2,039`; castling, en passant, promotion, checkmate, stalemate, and check fixtures passed.
- Freestanding Chess matched the reference executable on **7 FEN positions**.
- Pong kernel tests passed; the freestanding PTY integration test sent `q`, observed the score display, and verified cursor restoration.
- CI checked that both freestanding executables have no undefined external symbols.

These static files depend on the Linux x86-64 kernel syscall and TTY interfaces; they are not bare-metal images. Dynamic and freestanding sizes have different loader/runtime assumptions and must not be conflated. These are measured engineering candidates, not Guinness record results.


## Calculator freestanding candidate — GitHub Actions #51848767969

Target: Linux x86-64  
Format: static ELF with one RX load segment  
Compiler: `cc` from the Ubuntu 26.04 GitHub Actions runner  
Build: `-std=c11 -Os -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s`

| Candidate | Bytes | Runtime / contract | SHA-256 |
|---|---:|---|---|
| Calculator freestanding | **880** | Linux x86-64 syscalls only; one bounded expression; signed 32-bit operands; 64-bit result | `e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400` |

The independent test script passed 13 cases covering all four operations, negative operands, signed input limits, 64-bit results, division truncation, division by zero, malformed expressions, and unsupported operators. `nm -u` reported no undefined symbols. The measured file excludes the Python test harness and compiler, but includes the complete ELF headers and code.

This is an initial candidate, not a minimum-size claim or Guinness record. The input contract is deliberately bounded to one expression in one read of at most 63 bytes. The executable depends on the Linux x86-64 syscall ABI; it is not a bare-metal or bootable standalone image.


## Othello compact selector candidates — GitHub Actions

Linux candidate:
- Workflow run: [`51854245948`](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51854245948)
- Platform: Linux x86-64, freestanding static ELF; Linux kernel syscalls only.
- Interface: 16-byte input (two little-endian 64-bit bitboards), one-byte move/PASS/END output.
- Final file: **520 bytes**, after removing the non-loadable ELF section-header table; ELF header and one PT_LOAD program header remain.
- SHA-256: `3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927`.
- Verification: independent Python differential test passed 737 positions after ELF minimization.

DOS COM candidate:
- Workflow run: [`51854350413`](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51854350413)
- Platform: Intel 8086, flat DOS COM, NASM 3.01.
- Interface: caller-supplied 10×10 sentinel-bordered mailbox at DS:1000h; one-byte move/PASS/END output at DS:1200h.
- Final file: **124 bytes**.
- SHA-256: `569c275d0984f65dd4a43859bac8efcc016de808ef10b207c5790f734135a737`.
- Verification: 737 deterministic game positions and 19 explicit directional-ray cases passed in Unicorn 16-bit emulation. NASM `-Ox` produced the identical 124-byte image and hash.

These two candidates have different architectures, executable formats, and caller-side board representations. Their raw sizes are recorded separately and are not a like-for-like performance or functionality comparison. Both return one legal move/PASS/END for a supplied position and do not apply flips or manage a complete match.

## Othello reduced DOS COM profiles — GitHub Actions

The files below are position selectors over caller-supplied RAM. These byte counts include the entire flat COM image; the test harness and emulator are excluded.

| Candidate | Bytes | Result protocol | SHA-256 |
|---|---:|---|---|
| Othello DOS COM v2 | **115** | 0–63 move, 64 PASS, 65 END; 10×10 mailbox | `ba39e2d4e18273f5c1636c7cd041c31c187652371fcb255972bf6891d9188af7` |
| Othello DOS COM v3 | 83 | 0–63 move, 64 NO_MOVE | `18f274f2cc6a0a1416f60f9e593d19678107628484f4a680008f85686efbf287` |
| Othello DOS COM v4 | 85 | Same v3 contract; larger experiment | `6611783b4bf1b392881b7e5a911c60e800e6f78a5bd0227f28fc3a6ded8fa170` |
| Othello DOS COM v5 | 83 | Same v3 contract; signed-cell tags | `da4bcfa7b9960f85f01000fa68b39539165dcb5dbbc162a0be562fb9a24fdd81` |
| Othello DOS COM v6 | 82 | Mailbox offset; 0 NO_MOVE | `6b59a68c007be606c8c923272d09ebf11995e76af4f3c2ca3579ef33bcca4bf0` |
| Othello DOS COM v7 | 71 | Mailbox offset; 0 NO_MOVE | `b954a9be92df865e3b7f15ee3397d45823952fb447cd59e9b276d792923ff03c` |
| Othello DOS COM v8 | 70 | Mailbox offset; 100 NO_MOVE | `df827e34876bbea6fd6d7a23689dccac271706951c646bd36dac9a5a75168e49` |
| Othello DOS COM v9 | 69 | Mailbox offset; 100 NO_MOVE | `0bf8e6d71bf9c171073b12db9949d73219d9a94bb80cc27fa7de93f4f27ee799` |
| Othello DOS COM v10 | **67** | Mailbox offset; 100 NO_MOVE; signed-cell classification | `4d5357d4f9d1e820c0e2d7277ff044e8369bac9f40535de5e8c7f5107cdbbd7e` |

v2 is the smallest profile in this table that explicitly reports PASS separately from END. v10 is the smallest raw file, but requires the caller to infer PASS/END and uses a different cell encoding. Its 711 game-position checks and 19 directional-ray cases passed in the 16-bit emulator. NASM default and `-Ox` generated identical 67-byte images.


## Othello 8086 DOS COM progression — verified CI measurements

Standalone DOS COM profiles:
| Revision | Bytes | Contract note | SHA-256 |
|---|---:|---|---|
| v11 | 62 | Signed mailbox; move offset or NO_MOVE; shared exit | `67a9860b7bc0a748f644884610a1dcbc2b953d66fd68abd310ccc6af9b648592` |
| v12 | 60 | Same profile; LEA pointer setup | `bd325f3059caff0fd06fb2ca030dd289d75b9e267100b541ed12ea2fd2b7f48e` |
| v13 | 59 | 16-bit pointer result; separate contract | `226fd11959b0619eb14d30385b38d5b69784b3d4068716b070d3a98b0b8f1f20` |
| v14 | 59 | Byte mailbox offset result | `56c814d35d1526872aa9602583590a6990605b86e3269577e0f786b056ebab7d` |
| v15 | 60 | Sentinel direction list; no win | `b5af0e94b4c48cf10b47ad4ae0437f1a5d8fe96e9c7e1fabae86ab6fdf6c10c8` |
| v16 | 62 | Branch layout; larger | `8202b15cc5755418c67033483e1a5b51e7026c79841a75039bcc9d922fef05cd` |
| v17 | **58** | Standalone COM, DF=0 precondition, mailbox offset or 100 NO_MOVE | `f040877740cf69bc55fe39ac8ce3ab3c26d65c47b2d00bb25dd286afd91e9277` |

Verified payloads (caller-prepared code, not standalone executables):
| Revision | Bytes | Output | SHA-256 |
|---|---:|---|---|
| v18 | 52 | Move mailbox offset or NO_MOVE in caller RAM | `c35afd92ca1a5838d1ef6d435918ae6b58b2e395f3df3c2c14f2d9e15d14f2ec` |
| v19 | **48** | Move mailbox offset or NO_MOVE in BL | `5b587908a8fa99dcfdea637d30f6c2b1299fa29ae20272e8004651ac112d0865` |

All standalone v11–v17 candidates passed their documented 16-bit emulator oracle tests. v18 and v19 passed 711 randomized positions and 19 directional cases each. NASM default and `-Ox` builds matched size and SHA for all verified profiles. v20 is pending and not yet included in the baseline.


## Othello preloaded-register payload v20

- Workflow run: [`51857936291`](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51857936291)
- Target: Intel 8086, NASM flat binary payload, not a standalone COM entry program.
- Size: **49 bytes**; NASM default and `-Ox` are identical.
- SHA-256: `a5c73463ba15a7b7162ace01927693723cec6fe621cafc6c99b39de78df6cd31`.
- Caller preloads BX=1000h, CX=100, SI=direction table address, DF=0, and DS=SS. Result is returned in BL.
- Independent 16-bit emulator tests: 711 deterministic game positions and 19 directional-ray cases passed.
- The PUSH/POP needed to restore SI at each candidate makes this 49 bytes, one byte larger than v19. It is recorded as a tested no-win branch, not the new minimum.
