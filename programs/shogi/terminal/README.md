# MINI-SHOGI terminal player

A text-only, human-versus-computer Shogi game. The board and both hands
use plain ASCII. There is no GUI, terminal UI library, C runtime, dynamic
library, or external engine. The computer chooses the first legal action;
it does not search or evaluate strategy.

You play Black. Enter USI moves such as `7g7f`, drops such as `P*7f`,
add `+` to request promotion, and enter `q` to quit.

## Smallest verified playable profile

The current smallest complete, human-playable candidate is the **3,892-byte
Linux i386 ELF32 executable**.

- CPU/ABI: Intel 80386 instruction set, Linux i386 system-call ABI.
- Toolchain: GCC 15.2.0, `-m32 -march=i386 -Oz -flto -fjump-tables -DMINI_SHOGI_REPLY_DIRECT_SAFE`.
- Format: static ET_EXEC ELF32, one PT_LOAD segment; section metadata removed.
- System calls: direct `int 0x80` read/write/exit; no libc or dynamic loader.
- Build: freestanding; `-nostdinc` with minimal `stddef.h` / `stdint.h`
  wrappers based on GCC intrinsic type definitions. No multilib libc headers
  or runtime libraries are linked.
- SHA-256: `5af34520f4ed72d3f1759e3a9f482d4989aa23c0eb47209a465a7738b3d8f964`.
- Verification: [GitHub Actions run 52906644115](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52906644115).
  The binary was tested before stripping, after stripping, and after ELF
  section-metadata removal. The exact 3,892-byte artifact passed all terminal
  interaction tests. ELF32 structure, i386 machine type, single PT_LOAD and
  absence of undefined symbols were checked.
- CI artifact: `mini-shogi-terminal-i386` in the run above.

Reproduce from this directory on a Linux host with a GCC toolchain capable of
emitting i386 code and GNU binutils:

```sh
make terminal-i386-build
make terminal-i386-test
make terminal-i386-size
make terminal-i386-matrix
./mini-shogi-terminal-i386
```

The build does not require 32-bit libc development headers or a 32-bit
userspace runtime. Running the resulting executable requires a Linux kernel
that supports the i386 system-call ABI (or IA-32 compatibility on an x86-64
kernel).

### Why jump tables save 40 bytes

The mailbox move generator dispatches piece movement through
`switch (kind)` in `src/movegen.c`. Under the earlier `-fno-jump-tables`
profile, GCC emitted a chain of comparisons and conditional branches for
the piece-kind cases. With `-fjump-tables`, it emits a bounds check, an
index calculation and an indirect jump through a table of case addresses.
The jump table adds data, but it replaces enough repeated branch code to
reduce the final ELF by 40 bytes overall. The resulting indirect dispatch is
visible in the disassembly as an indexed jump through `[ecx*4 + table]`.
This was measured and tested, not assumed: all twenty-five compiler/ABI and reply-path candidates passed the same terminal interaction test after stripping and
ELF32 metadata removal.

The selected matrix candidate is now 3,892 B using `MINI_SHOGI_REPLY_DIRECT_SAFE`. `-Os` produced 4,068 B;
`-Oz` without LTO 4,369 B; disabling inlining 4,172 B; retaining the frame
pointer 4,484 B; and disabling dominator/tail-merge optimizations 3,952 /
3,960 B. The new stack-boundary and code-alignment variants also remained
3,904 B; `-mregparm=3` produced the same 3,904-byte image as the baseline
jump-table profile. Disabling cross-jumping increased the result to 4,180 B. Batching the nine board rows into one output buffer increased it to 3,928 B; disabling GCC switch conversion increased it to 4,024 B; disabling IPA identical-code folding made no difference. The in-place legal-move variant produced 3,940 B; direct attack detection produced 4,568 B; combining direct attacks with in-place application produced 4,604 B.
The 3,892-byte result is the smallest verified candidate in this 25-profile
matrix. The fixed-start initial-move-check elimination candidate was 3,912 B
(8 B larger), despite removing a source-level check. The guarded
impossible-promotion-attempt candidate was 4,012 B (108 B larger): its
rank/kind checks cost more than the skipped retry path saved. Direct
in-place CPU reply application measured 3,928 B (24 B larger), as the
rollback implementation cost more than the caller-side copy it removed.
Transactional direct CPU reply application (`MINI_SHOGI_REPLY_DIRECT_SAFE`)
measured 3,892 B (12 B smaller than the 3,904-byte jump-table baseline):
`reply()` now calls the existing copy-then-commit legal-move validator on the
live position, eliminating the extra caller-side position copy without
changing failure semantics. All twenty-five candidates passed the same
interaction test.

## x86-64 comparison profile

The previous **4,144-byte** profile remains available for native Linux
x86-64 systems. It uses GCC 15.2.0 and direct x86-64 `syscall` instructions;
its SHA-256 is
`da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`.
It was verified by
[terminal run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778).

| Profile | Final bytes | Unstripped / intermediate | Notes |
|---|---:|---:|---|
| Linux i386 ELF32 with jump table + transactional direct reply | **3,892 B** | 5,152 B initially; 4,076 B after strip | Current smallest playable build |
| Linux i386 ELF32 with jump table (previous) | 3,904 B | 5,164 B initially; 4,088 B after strip | Superseded by direct reply path |
| Linux i386 ELF32 without jump table | 3,944 B | Previous verified baseline; 52 B larger | Superseded by `-fjump-tables` |
| Linux x86-64 ELF64 | 4,144 B | 5,816 B initially | Native 64-bit alternative |

The i386 result is 252 bytes (about 6.1%) smaller than x86-64. The earlier i386 build without jump tables was 3,944 bytes; the selected profile is 52 bytes smaller, including the 40-byte jump-table saving and a further 12-byte saving from transactional direct reply. The ELF32 header plus
program-header table is 84 bytes (52 + 32), compared with 120 bytes for ELF64
(64 + 56). The remaining reduction comes from the architecture-specific
machine code and data layout. This measurement does not prove that every
Shogi implementation is smaller on i386; it is the measured result for this
same implementation and behavior contract.

## Preserved behavior and declared limits

The human plays Black and the program plays White. Both sides use the same
first-legal-action search path: the human-side check runs on a temporary
position copy, while the CPU selects and applies its first legal action on
the live position. It includes standard movement, captures, promotion and
mandatory-promotion checks, king safety, hand inventory, drops, nifu,
dead-rank restrictions and pawn-drop-mate checks.

The 523-slot generator buffer is proven sufficient for the terminal profile:
board pseudo-legal destinations are bounded at 308 across the full physical
piece inventory; drops are bounded at 523. The reference generator keeps its
defensive capacity checks. The terminal-only capacity assumption is not
enabled in the general-purpose reference engine.

Human board moves are checked against generated pseudo-legal candidates
before the trusted terminal-only application path is used. Drop legality is
still validated. The interaction tests reject pseudo-illegal `7g7e`, an
unavailable promotion `7g7f+`, and an unavailable pawn drop `P*7f`, then
verify a legal move, CPU reply, board/hands display and clean exit.

The compact profile starts only from the standard initial position. It does
not load arbitrary SFEN positions, track repetition/perpetual-check history,
or adjudicate every tournament ending. It is a minimal playable opponent,
not a strong engine or complete tournament arbiter. It requires the Linux
kernel and is not a bare-metal executable.
