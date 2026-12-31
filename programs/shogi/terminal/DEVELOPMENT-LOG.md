# Terminal Shogi development log

## 2026-12-27 — Freestanding text-only human game

### Objective

Add a human-versus-computer Shogi game with no graphical interface or terminal UI
library. The executable itself should be the measured artifact.

### Implementation

- Added `terminal/tiny_terminal.c` and `terminal/start.S`.
- The human plays Black; the program plays White.
- The board and both hands are displayed as plain ASCII.
- The human enters USI move strings such as `7g7f`, `7g7f+`, or `P*7f`.
- Human moves are passed through the existing legal move and drop validators.
- The computer selects the first legal board move or drop. It has no search or
  strategic evaluation.
- The executable uses direct Linux x86-64 system calls and freestanding C; no
  libc, dynamic loader, GUI framework, or runtime library is intended.
- The profile starts from the standard initial position. Repetition and
  tournament draw adjudication are not part of this compact game profile.

### Build experiment and correction

The first GitHub Actions compile caught an invalid C operation: the parser
attempted to take addresses of packed `Move` bit-fields. The parser was changed
to parse into ordinary `uint8_t` temporaries and then assign the packed fields.

- Initial failing run: [52036157093](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52036157093)
- Corrective source commit: `fc65cf4f7e937d25ee29fe4ee2d53bfe9dc23cea`
- The corrected build/test/size workflow is pending at this log revision.

### Verification status

Not yet marked complete. The candidate must pass compilation, a human legal move,
an engine reply, an illegal-move rejection, a quit path, a post-strip rerun, and
a check for unresolved external symbols. The exact stripped byte count and
SHA-256 are to be added only after the successful CI run.


## 2026-12-27 — First verified playable terminal executable

GitHub Actions run [52036540169](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52036540169) passed.

Measured with Ubuntu 26.04 x86-64, GCC 15.2.0, NASM not used:
- unstripped Linux ELF: 6,896 bytes;
- `strip --strip-all`: **5,232 bytes**;
- SHA-256: `82444d1cd678222ec3410d2d30562689232d2bde95975326bc23dba9059dfbb7`.

Verification ran the same interaction test against both the unstripped and stripped executables:
- accepted human move `7g7f`;
- produced a computer reply;
- rendered the board and both hands;
- rejected illegal move `7g7e`;
- quit cleanly;
- confirmed there are no undefined external symbols.

The candidate is a real text-only human-vs-computer Shogi game, but it is not a full tournament arbiter: it has no search, does not track repetition, and does not adjudicate all tournament endings. The byte count does not include the Linux kernel.

The first attempt to remove ELF section metadata using the shared Othello ELF trimmer failed because this ELF has more than one program header. That trimming step was removed from the terminal profile rather than claiming an invalid smaller number. The reproducible primary measurement is therefore the exact stripped ELF file length, 5,232 bytes.

## 2026-12-27 — Target revised to 300 bytes

The user revised the stretch target from 100 bytes to **300 bytes**, with the requirement that the measured artifact be one runnable executable that lets a human play against the computer. The active definition is in `docs/300-byte-target.md`; the earlier 100-byte move-generator target is preserved as historical research.

A compiler/rule-path matrix script was added at `terminal/size-matrix.sh` to compare GCC optimization variants and alternate legal-move paths. These experiments must all run the terminal interaction tests after stripping. The 145-byte and 209-byte DOS COM move generators remain component-only baselines and are not counted as playable games.

No 300-byte human-playable candidate has been built or measured yet. Standard Shogi features must not be silently removed to meet the byte target.


## 2026-12-27 — GCC size-matrix reduction to 5,216 bytes

The compiler/rule-path matrix was added to `terminal/size-matrix.sh` and run
in GitHub Actions [run 52040050255](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040050255).
All candidates were stripped, checked for undefined external symbols, and run
through the human-interaction test.

The smallest tested candidate was:

- GCC 15.2.0, Ubuntu 26.04, Linux x86-64;
- `-std=c11 -Oz -flto -fno-jump-tables -fno-tree-dominator-opts -fomit-frame-pointer`;
- freestanding static ELF using the direct Linux syscall entry;
- stripped executable: **5,216 bytes**;
- SHA-256: `dda2986da213e57d52249538d5d69fc4da975b319db9e89197a9c32369efebf6`.

This is 16 bytes smaller than the 5,232-byte baseline. The same flag was added
to the normal terminal build. The 5,232-byte measurement remains a historical
baseline; the current build target is the 5,216-byte profile.


## 2026-12-27 — One-load ELF reduction to 4,816 bytes

A custom linker script, `terminal/elf-x86_64.ld`, combines the executable
into a single `PT_LOAD` segment. The size matrix builds the candidate,
strips it, removes non-loadable ELF section metadata, and runs the exact final
file through `terminal/test.py`.

GitHub Actions [run 52040374277](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040374277)
passed the matrix. Its `gcc-one-load` candidate measured:

- Platform: Ubuntu 26.04, Linux x86-64;
- Compiler: GCC 15.2.0;
- Optimization: `-std=c11 -Oz -flto -fno-jump-tables -fno-tree-dominator-opts -fomit-frame-pointer`;
- Linking: freestanding static ELF, one load segment via `terminal/elf-x86_64.ld`;
- Final measured artifact: stripped ELF with non-loadable section metadata removed;
- Size: **4,816 bytes**;
- SHA-256: `50ed9081649462f86b6a535d92e53fb320ef52c70d1f8c5f4110c50fa5bfed4f`.

The final trimmed candidate passed the human move, computer reply, illegal-move,
board rendering, hand display, and quit interaction tests. It has no undefined
external symbols. This is 400 bytes smaller than the prior 5,216-byte ELF.

The normal Makefile terminal build has been switched to this linker script and
the size target repeats the strip/metadata-removal/test sequence. The normal
target was independently verified in CI run [52040571961](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040571961): the terminal job and size-matrix job both passed.


## 2026-12-27 — Normal Makefile build reproduces 4,816 bytes

GitHub Actions [run 52040571961](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040571961)
passed both jobs:

- `terminal`: build, raw interaction test, strip, ELF metadata trimming,
  final trimmed interaction test, size and SHA-256;
- `size-matrix`: compiler/rule-path comparisons, including the one-load ELF
  candidate.

The normal `make terminal-size` target reported:
- unstripped ELF: 6,672 bytes;
- stripped ELF before metadata removal: 5,096 bytes;
- final one-load stripped ELF after metadata removal: **4,816 bytes**;
- SHA-256: `50ed9081649462f86b6a535d92e53fb320ef52c70d1f8c5f4110c50fa5bfed4f`.

The exact final 4,816-byte file passed `terminal/test.py`. This confirms that
the normal Makefile build reproduces the matrix result, rather than relying
only on a separate experiment script.


## 2026-12-27 — Compact ASCII display experiment

- Replaced the padded 21-byte display rows and separate file-heading line with 11-byte rows: one rank label, nine piece glyphs, and a newline.
- Removed inter-square spaces while retaining distinct one-character glyphs for promoted/unpromoted piece kinds and side case.
- Shortened fixed prompts and status strings. USI move input, hand display, standard-start setup, move legality, promotion, drops, king-safety checks, and the deterministic first-legal-reply policy are unchanged.
- Updated the interaction test to check the compact board shape, a computer reply, hand display, illegal-move rejection, and the quit path.
- GitHub Actions [run 52062239445](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52062239445) passed both the terminal job and the compiler/rule-path matrix.
- Normal release build: unstripped **6,512 B**; after strip and ELF section-metadata removal **4,656 B**.
- SHA-256: `4eca752cff75d831d8bd90749305044e18a83b8c81d8013792e8630fa2fa7cbf`.
- The exact trimmed release passed the interaction test after stripping; no undefined external symbols were found.
- The matrix's baseline-flag `gcc-one-load` variant measured **4,672 B**. The selected `gcc-one-load-no-tail` variant added `-fno-tree-tail-merge` and measured **4,656 B**. This separates the source/display saving from the compiler-pass saving: 144 B from the compact UI under the prior flag profile, then another 16 B from the selected GCC option.
- Relative to the previous verified 4,816-byte release, the new current build is **160 B (3.32%) smaller**.
- The compact UI does not change move parsing, piece rules, legal-move validation, hand handling, promotion/drop rules, or CPU move selection.


## 2026-12-27 — Compact Shogi release verified at 4,656 bytes

GitHub Actions [run 52062239445](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52062239445) passed the terminal build/test job and the full size matrix.

- Platform: Linux x86-64, Ubuntu 26.04.
- Compiler: GCC 15.2.0.
- Release profile: freestanding one-load ELF, `-Oz -flto -fno-jump-tables -fno-tree-dominator-opts -fno-tree-tail-merge -fomit-frame-pointer`, direct Linux syscalls.
- Unstripped executable: **6,512 bytes**.
- Stripped and section-metadata-trimmed executable: **4,656 bytes**.
- SHA-256: `4eca752cff75d831d8bd90749305044e18a83b8c81d8013792e8630fa2fa7cbf`.
- Verification: exact stripped executable accepted legal move `7g7f`, produced a legal computer response, rejected illegal move `7g7e`, displayed the board and both hands, and exited cleanly. The same checks passed after stripping. CI found no undefined external symbols.
- Matrix result: the same source using the previous `gcc-one-load` flag profile measured 4,672 bytes; the selected `gcc-one-load-no-tail` profile measured 4,656 bytes. This makes the 144-byte interface reduction and 16-byte GCC-option improvement separately visible.
- Overall this is 160 bytes (3.32%) below the previous verified 4,816-byte release. The earlier 4,816-byte artifact and hash remain historical baselines.

The change shortens the board output to one rank label plus nine piece glyphs, removes inter-square padding and the column-heading row, and shortens prompts/status labels. Game rules and move processing were not intentionally reduced. Repetition and tournament draw adjudication remain outside this compact profile.


## 2026-12-27 — Trusted-generated-move application path: 4,496 bytes (verified)

Hypothesis: the compact game repeatedly verified computer moves against the same pseudo-legal generator that had produced them. The terminal-only profile can avoid this duplicate membership scan, as long as untrusted human board-move input is first checked against the generated source/destination pairs.

Implementation on branch `size/shogi-trusted-movepath-20261227`:
- The human board-move path explicitly calls `generate_pseudo_legal()` and checks that the requested source/destination pair exists before calling the legal-move application path.
- `MINI_SHOGI_TRUST_GENERATED_MOVES` is enabled only for the compact terminal target. The normal reference engine and general C11 builds do not use this assumption.
- The trusted path is used only after generator output: CPU first-legal reply, legal-move/checkmate search, and the board-reply check used by uchifuzume validation. Drop handling still uses the full drop validator, including hand inventory, occupancy, nifu, dead-rank restrictions, king safety and pawn-drop-mate.
- The terminal test now rejects three distinct invalid human requests: pseudo-illegal `7g7e`, an unavailable promotion `7g7f+` from the starting position, and a pawn drop `P*7f` when Black has no pawn in hand. It then accepts `7g7f`, checks a legal computer reply, board/hand rendering, and clean exit.

GitHub Actions [run 52063672076](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52063672076) passed both terminal and size-matrix jobs.
- Unstripped executable: **6,328 bytes**.
- Stripped and section-metadata-trimmed executable: **4,496 bytes**.
- SHA-256: `ee8e4bce3f2d8003c3852132a6fdbb2d3a3caab5094cc539e36769e4b105b5c7`.
- Matrix profile: `gcc-one-load-trust-generated`, **4,496 bytes**, same SHA-256. All matrix candidates are stripped and run through the terminal interaction test before measurement.
- The prior `gcc-one-load-no-tail` profile applied to the generic validating path measured 4,656 bytes. The trusted-generated variant saves another **160 bytes (3.44%)**.
- Overall, the current 4,496-byte binary is **320 bytes (6.64%)** below the older 4,816-byte release.
- The exact stripped measured executable passed the extended interaction test; the full reference tests and the broad repository tests are run separately in C11/root workflows.

This is a size-optimization profile with an explicit precondition: only generated moves can reach the trusted apply path. Human board input is checked against the generator, and drops retain the full validation path. It is not claimed to implement repetition or all tournament end adjudication.


### Follow-up size-matrix alternatives (run 52064027628)

- `gcc-one-load-trust-generated-inplace`: 4,560 bytes, SHA-256 `7808d52088405b25ced4366dd63f98bed8a19cc6a60b86a877daf830af34ef3c`. Passed the same post-strip interaction test, but is 64 bytes larger than the selected profile.
- `gcc-one-load-trust-generated-batched-board`: 4,512 bytes, SHA-256 `3e42180ea35215eacb498eacbbe20992d2affb4e10e81a24a1cf05977b1e4517`. Passed the same test, but is 16 bytes larger.
- The selected `gcc-one-load-trust-generated` candidate remains 4,496 bytes with SHA-256 `ee8e4bce3f2d8003c3852132a6fdbb2d3a3caab5094cc539e36769e4b105b5c7`.
- GitHub Actions [run 52064027628](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52064027628) passed both terminal and size-matrix jobs. The exact measured build and every alternative in the matrix were stripped and tested before measurement.


## 2026-12-27 — Shared legal-action search: 4,208 bytes (verified)

Design hypothesis: the previous terminal build used one loop to check whether the human side had any legal action, and a second very similar loop to choose the CPU's first legal action. The shared helper now searches through a Position pointer. The terminal pre-turn check searches on a temporary copy; after a human move, the same helper applies the first legal reply to the live game. This lets the linker discard the separate position_has_legal_move implementation and shares promotion/drop legality traversal.

Implementation on branch size/shogi-shared-legal-search-20261227:
- Refactored reply to accept Position *p and output text. It can either mutate the live game or operate on a local Position copy for an existence check.
- Enabled MINI_SHOGI_SHARE_MOVE_SEARCH only in the compact terminal build. Standard C11/reference builds retain the reference path.
- Kept MINI_SHOGI_TRUST_GENERATED_MOVES terminal-only; human board moves are still explicitly checked against pseudo-legal source/destination candidates. CPU candidates are generator-produced. Drop legality and king-safety remain active.
- Existing extended interaction tests reject pseudo-illegal 7g7e, illegal promotion 7g7f+ outside the promotion zone, and unavailable drop P*7f; then they accept 7g7f, verify CPU's first legal response, board/hands output and clean exit.

GitHub Actions run 52064466075 passed terminal and size-matrix jobs.
- Unstripped executable: 5,880 bytes.
- Stripped ELF before non-loadable section metadata removal: 4,488 bytes.
- Final stripped one-load ELF after section metadata removal: 4,208 bytes.
- SHA-256: 6700d52a10de3b71caed95501837af26d730dbc679db05f008de82f2e907b889.
- Matrix minimum: gcc-one-load-shared-move-search, 4,208 bytes with the same hash. The exact final executable passed the interaction test after stripping.
- The earlier generic trusted-generated path was 4,496 bytes. The shared-search design saves another 288 bytes (6.41%). Compared with the original 4,816-byte release, the current file saves 608 bytes (12.62%).
- Other measured variants remain larger: in-place rollback 4,560 B; batched board output 4,512 B. The shared search is the selected minimum.

No repetition/perpetual-check history or complete tournament-end adjudication is added by this size optimization. Those limitations remain disclosed in the terminal README and record proposal.


## 2026-12-27 — Default GCC pass profile: 4,176 bytes (verified)

The size matrix was extended with three combinations of compiler pass flags and one in-place alternative. The smallest result used the regular GCC 15.2.0 pass settings (no explicit `-fno-tree-dominator-opts` and no `-fno-tree-tail-merge`). This is now also the normal `TERMINAL_FLAGS` in `programs/shogi/Makefile`.

- Release: **4,176 bytes**, stripped one-load Linux x86-64 ELF with non-loadable section metadata removed.
- SHA-256: `e577a0d8a5bec8ddc66a2cc396dba03f33c5292d3281d9e3ddbbd3bf0ad67bc0`.
- Compiler: GCC 15.2.0, Ubuntu 26.04.
- Terminal run: [52065245299](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52065245299), terminal and size-matrix jobs successful.
- Exact release build: unstripped 5,848 bytes; final ELF before section metadata removal 4,456 bytes; final file 4,176 bytes. The exact stripped file passed the interactive test.
- Matrix results (all candidates passed the same post-strip interaction test):
  - `gcc-one-load-shared-search-default`: **4,176 B**, SHA-256 `e577a0d8a5bec8ddc66a2cc396dba03f33c5292d3281d9e3ddbbd3bf0ad67bc0` (selected).
  - `gcc-one-load-shared-search-no-dom`: 4,192 B, SHA-256 `5b10a342435fea248399eed80f69627fe51d6c5fa2c407b12342b1d761f05950`.
  - `gcc-one-load-shared-search-no-tail`: 4,192 B, SHA-256 `0f323f953825b88f014d0b90c63fd71ad1de833fee1f02b434463140e53b5414`.
  - `gcc-one-load-shared-search-inplace`: 4,272 B, SHA-256 `d4c437d6e587746dacc0b547e1432fe70c29f3c33e697da2b019a5b45b3e73f4`.
- Compared with the previous 4,208-byte shared-search build, this saves another **32 bytes (0.76%)**. Compared with the 4,816-byte original compact release, it saves **640 bytes (13.29%)**.
- The matrix's best candidate and the normal Makefile release are byte-identical by SHA-256.

This is still a standard-start-only game profile. Repetition/perpetual-check history and complete tournament adjudication remain excluded and disclosed.


## 2026-12-27 — Proven move-generator capacity experiment (pending)

The terminal's move-generation calls always receive a valid live/copy position, a non-null stack output array, and capacity `SHOGI_MAX_MOVES=523`. The terminal starts from `position_start()`, and only commits valid generated/legal moves, so side_to_move remains 0 or 1. Under those preconditions, generator return values cannot be negative.

The 523-element capacity also exceeds a conservative physical-piece upper bound for board pseudo-legal moves (at most 308 candidate destinations when every physical Shogi piece is counted and each is assigned its maximum movement envelope) and the exact upper bound for pseudo-legal drop candidates:
- Pawn: at most 72 squares (last rank excluded).
- Lance: at most 72 squares (last rank excluded).
- Knight: at most 63 squares (last two ranks excluded).
- Silver, gold, bishop, rook: at most 79 each (one king-occupied square assumed; the loose 80-empty-square bound is also below 523).
- Sum: 72 + 72 + 63 + 4×79 = 523.

The experiment adds `MINI_SHOGI_ASSUME_MOVE_CAPACITY` only to the terminal build candidate and omits the three repeated `count < 0 || count > SHOGI_MAX_MOVES` checks in the human move, board-reply and drop-reply paths. Generic reference functions and the normal public generator API retain their defensive behavior.

This remains pending until the exact stripped executable and reference rule tests pass. The candidate is selected only if it is smaller than 4,176 bytes. The capacity argument and terminal state preconditions must remain documented if adopted.


## 2026-12-27 — Proven 523-slot generator capacity: 4,144 bytes (verified)

The terminal always calls the pseudo-legal board/drop generators with a valid game Position, side_to_move 0 or 1, a non-null stack array, and capacity `SHOGI_MAX_MOVES=523`. The position is initialized by `position_start()` and changes only after validated moves. Therefore the generator's negative return (reserved for invalid position/side or invalid output arguments) is unreachable in this terminal path.

The 523 capacity is also a provable upper bound:
- Board pseudo-legal moves: count every physical piece in a Shogi set, even though only the moving side's pieces are generated. A conservative max is 18 pawns×6 + 4 lances×8 + 4 knights×6 + 4 silvers×6 + 4 golds×6 + 2 bishops×20 + 2 rooks×20 + 2 kings×8 = **308** destinations. A promoted pawn/lance/knight/silver moves as a gold (six); an unpromoted lance has at most eight forward squares; a horse or dragon has at most 16 sliding destinations plus four one-step destinations.
- Drop candidates: at most 72 pawn squares + 72 lance squares + 63 knight squares + 79 each for silver, gold, bishop and rook = **523**. The 79-square allowance assumes at least the kings occupy two squares; this deliberately uses a loose, safe bound for the four unrestricted kinds. Each kind is enumerated at most once regardless of how many pieces of that kind are in hand.
- Existing rule test `tests/rules_test.c` constructs the maximum drop scenario and asserts `count == 523` and `count <= SHOGI_MAX_MOVES`.

The terminal-only macro `MINI_SHOGI_ASSUME_MOVE_CAPACITY` removes the three duplicate negative/overflow result checks from human board input, CPU board replies, and CPU drop replies. The standard/public generator API, generic reference engine and non-terminal builds still retain defensive validation. The macro is applied only to `TERMINAL_FLAGS` in the normal Makefile.

GitHub Actions [terminal run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778) passed the terminal and matrix jobs; [reference-and-size run 52066917782](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917782) also passed.
- Unstripped terminal executable: **5,816 bytes**.
- Final stripped one-load ELF after section-metadata removal: **4,144 bytes**.
- SHA-256: `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`.
- Matrix minimum: `gcc-shared-search-proven-capacity`, **4,144 bytes**, identical SHA-256. The exact stripped artifact passed the expanded interaction test.
- Reduction from the 4,176-byte release: **32 bytes (0.77%)**. Reduction from the original 4,816-byte release: **672 bytes (13.95%)**.

This change relies on the declared standard-start-only terminal state and fixed capacity. It does not add SFEN support, repetition/perpetual-check history or complete tournament-ending adjudication.


## 2026-12-31 — i386 ELF32 profile reduces the playable game to 3,944 bytes

### Hypothesis

The 4,144-byte x86-64 terminal player already avoids libc and the dynamic
loader, but its ELF64 metadata and 64-bit ABI still carry fixed overhead.
Rebuilding the same C rules/UI implementation for 32-bit i386 should reduce
pointer/argument widths, use the compact ELF32 header/program-header layout,
and retain the same game behavior.

### Implementation

- Added an i386 Linux syscall backend in `terminal/tiny_terminal.c` using
  `int 0x80` for read, write and exit.
- Added `terminal/start-i386.S` and `terminal/elf-i386.ld` for a freestanding
  i386 entry point and one-PT_LOAD ELF32 image.
- Added minimal `stddef.h` and `stdint.h` definitions based on GCC intrinsic
  types. The i386 build uses `-nostdinc`; no 32-bit libc headers, runtime,
  dynamic loader or multilib library is linked.
- Added `terminal/verify_elf32.py` and `terminal/minimize_elf32.py` to
  verify the ELF32 ET_EXEC/i386 header and remove non-loadable section
  metadata.
- Added `terminal-i386-build`, `terminal-i386-test` and
  `terminal-i386-size` Makefile targets plus a dedicated CI job.

### Verified result

- CPU: Intel 80386 instruction set (`-m32 -march=i386`).
- Compiler: GCC 15.2.0; `-std=c11 -Oz -flto`; freestanding, no libc.
- Unstripped ELF: **5,204 bytes**.
- After `strip --strip-all`: **4,128 bytes**.
- Final after ELF32 section-metadata removal: **3,944 bytes**.
- SHA-256: `498f4bb02dea587e78b86d98136b38a2a8e03a61537d6418d746038e9bda8001`.
- Verification: [GitHub Actions run 52890894155](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52890894155) succeeded. The ELF32 structural verifier confirmed i386 ET_EXEC and exactly one PT_LOAD. `nm -u` returned no undefined symbols. The exact executable passed the human-interaction tests before stripping, after stripping, and after final metadata removal. The final artifact was uploaded as `mini-shogi-terminal-i386`.

### Comparison and reasoning

The previous freestanding Linux x86-64 build is 4,144 bytes
(`da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`).
The i386 build is 200 bytes smaller, a reduction of approximately 4.8%,
while using the same Shogi logic and text interface. ELF32's ELF header and
single program header occupy 84 bytes (52 + 32), versus 120 bytes for ELF64
(64 + 56). That accounts for 36 bytes of fixed-format difference; the
remaining measured reduction is due to the compiler's i386 code/data output.
This is an observed result for this program, not a universal claim that
32-bit executables are always smaller.

### Runtime boundary

The binary requires a Linux kernel that supports the i386 system-call ABI.
On x86-64 Linux this means IA-32 compatibility must be enabled. The candidate
is not a bare-metal image and does not remove the kernel dependency. The
4,144-byte x86-64 version remains available as a native 64-bit alternative.


## 2026-12-31 — GCC jump-table dispatch reduces i386 Shogi to 3,904 bytes

### Hypothesis

The i386 profile had explicitly disabled jump tables. The mailbox move
generator dispatches piece movement through `switch (kind)`; on this small
target, a compact indexed jump table may occupy fewer bytes than a chain of
piece-kind comparisons and conditional branches. This needed a size matrix
and full interaction tests because jump tables add data and are not always
smaller.

### Reproducible compiler/ABI matrix

Added `terminal/i386-size-matrix.sh`, `terminal-i386-matrix` and an Actions
artifact. Each candidate was built as a freestanding i386 ELF32, stripped,
trimmed to its single PT_LOAD segment, structurally checked, and run through
the same `terminal/test.py` human-interaction suite.

| i386 candidate | Final bytes | SHA-256 |
|---|---:|---|
| `-Oz -flto -fno-jump-tables` | 3,944 B | `498f4bb02dea587e78b86d98136b38a2a8e03a61537d6418d746038e9bda8001` |
| `-Os -flto` | 4,068 B | `19f0767068c77e4403048bef185e54ca3449f181884fd03f858ea1d2fb45e545` |
| `-Oz` without LTO | 4,369 B | `2bdab1ab9ab497a993ad5da883e36d83e3129229362dbcceff9192423d9f3811` |
| `-Oz -fno-inline` | 4,172 B | `c086bd425fbbd27e04fb508433925fe0e93a717adef996c0fc5d6f484a3b8483` |
| `-Oz -fno-inline-small-functions` | 3,944 B | `ec1f65f5b7cb31a9f093358d24026cade39777b0f2af6b53586b3bd56e2f2be2` |
| `-Oz -fno-omit-frame-pointer` | 4,484 B | `229020fb0f8739eafaa80ed1ace8681b941a31ca13b9f87533e6d1d04bc74138` |
| `-Oz -mregparm=3` | 3,944 B | identical to baseline |
| `-Oz -fno-tree-dominator-opts` | 3,952 B | `785dddad9306c5f5ed7d2f2c9eba921aa43d5691ae59ef080a2ce33181707eb5` |
| `-Oz -fno-tree-tail-merge` | 3,960 B | `0677918a185f4bc7716b287ba4b3605419ce85a90bc7acae2239bfbe9ff15be7` |
| `-Oz -fjump-tables` | **3,904 B** | `853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f` |
| `-Oz -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2` | 3,904 B | `ccb89a10590901490864bfa3239ffd3603f7c83790cb2966f5f06331e9e3644a` |
| `-Oz -fjump-tables -falign-functions=1 -falign-jumps=1 -falign-loops=1` | 3,904 B | identical to jump-table base |
| `-Oz -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2` plus alignments set to 1 | 3,904 B | identical to stack-boundary candidate |
| `-Oz -fjump-tables -mregparm=3` | 3,904 B | identical to jump-table base |
| `-Oz -fjump-tables -DMINI_SHOGI_BATCH_BOARD_OUTPUT` | 3,928 B | `3afb057a1e2e0ed8e118609612469df46c7ef74918441dd638b64b30e2f71d5c` |
| `-Oz -fjump-tables -fno-tree-switch-conversion` | 4,024 B | `29b6cfbccf118e698ba28cbfa0f43f85025aea8c4956a638c89234fddbe7ba71` |
| `-Oz -fjump-tables -fno-ipa-icf` | 3,904 B | identical to jump-table base |
| `-Oz -fjump-tables -DMINI_SHOGI_INPLACE_LEGAL_MOVE` | 3,940 B | `d3d0e4cfe70fad2854f410c827c2e8b323e162ab8a54ecb634e35a05c4c89fc9` |
| `-Oz -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK` | 4,568 B | `8a058fd4ce285d1c120aac8e2bb5a9d74c36baf88853b927f98bbe9b06265230` |
| `-Oz -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE` | 4,604 B | `a1d7588b4bf39f8a71b70e43bebcf692f49aedee7be0f98913a2f6f5a400ccdb` |
| `-Oz -fjump-tables -fno-crossjumping` | 4,180 B | `1c512eecd7baf2f5dd278bce9a1a392f35d98dcec8e97876d613aa78a321d532` |

The smallest candidate was `-Oz -flto -fjump-tables`, **3,904 bytes**.
It is 40 bytes smaller than the no-jump-table i386 baseline and 240 bytes
(about 5.8%) smaller than the 4,144-byte x86-64 alternative.

### Why this particular flag helps

In `src/movegen.c`, the mailbox pseudo-legal move generator dispatches the
piece kinds with `switch (kind)`. With `-fno-jump-tables`, GCC emitted a
longer set of comparisons and conditional branches. With `-fjump-tables`,
the final code uses a bounds check, an index calculation and an indexed
indirect jump through a table of case addresses. The table adds bytes, but
removes more repeated dispatch code; the complete measured ELF shrinks by
40 bytes. The disassembly of the final image contains the form
`jmp DWORD PTR [ecx*4 + table]`. This is an observed property of this
particular Shogi move generator and GCC build, not a universal rule that
jump tables always save space.

### Final candidate verification

- Compiler: GCC 15.2.0; `-m32 -march=i386 -Oz -flto -fjump-tables`.
- Unstripped ELF32: **5,164 bytes**.
- After `strip --strip-all`: **4,088 bytes**.
- After removing non-loadable section metadata: **3,904 bytes**.
- ELF: ET_EXEC/i386, exactly one PT_LOAD; `nm -u` is empty.
- SHA-256: `853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f`.
- Verification: [GitHub Actions run 52904375183](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52892557881) passed the normal x86-64 terminal job, i386 build/test/size/matrix job, and compiler matrix job. The exact 3,904-byte final executable passed the interaction tests before stripping, after stripping, and after section-metadata removal. All twenty-one matrix outputs also passed the same post-minimization test.
- The 3,944-byte no-jump-table i386 build remains documented as the previous verified baseline; the 4,144-byte x86-64 build remains a native 64-bit alternative.



## 2026-12-31: linked-symbol size diagnostics and three additional profiles

The matrix builder now emits a linker map and a sorted unstripped-symbol
size report for each candidate. This makes the next optimization target
evidence-based rather than inferred from source line count. In the selected
3,904-byte image, the largest linked functions are:

| Symbol | Linked size |
|---|---:|
| `tiny_terminal_main` | 691 B |
| `generate_pseudo_legal.constprop.0` | 632 B |
| `reply` | 486 B |
| `position_apply_legal_move` | 431 B |
| `position_apply_drop_if_king_safe` | 211 B |
| `drop_is_pseudo_legal` | 170 B |
| `hand` | 153 B |
| `side_has_legal_board_reply` | 129 B |
| `mailbox_slide.constprop.0` | 119 B |
| `mailbox_step` | 109 B |

The 18-profile matrix added three code-generation experiments:
`MINI_SHOGI_BATCH_BOARD_OUTPUT` (3,928 B), `-fno-tree-switch-conversion`
(4,024 B), and `-fno-ipa-icf` (3,904 B). None beats the 3,904-byte
baseline. All 18 candidates passed the exact same post-minimization
interaction test. The map and symbol reports are retained in the CI
artifact for run 52904186990.


The final three i386 code-path experiments showed that the in-place legal
move implementation is 36 B larger than the selected baseline. The direct
attack implementation is 664 B larger; combining it with in-place move
application is 700 B larger. This is consistent with the selected profile's
compact attack detection through the pseudo-legal move generator. Neither
alternative is retained as the smallest candidate.


## 2026-12-31: fixed-start initial move check experiment

The terminal game always calls `position_start()` and does not load arbitrary
positions. Therefore the first side-to-move is known to be the standard
initial position, which has legal moves. Added
`MINI_SHOGI_ASSUME_INITIAL_MOVES` to compile out the redundant initial
`position_has_legal_move()` / shared `reply()` probe before the first user
input. This optimization is valid only for the fixed-start terminal profile;
it must not be enabled in a general position-loading engine.

The candidate was built and passed the same terminal interaction suite in
GitHub Actions run 52904614455. Its final ELF was **3,912 bytes**, 8 bytes
larger than the 3,904-byte selected baseline. This is an important negative
result: removing a source-level operation does not guarantee a smaller
machine-code image, because it changes GCC/LTO inlining and code layout.
The candidate remains in the matrix as a reproducible measurement, but is
not selected. The best verified executable remains 3,904 bytes.

## 2026-12-31: guarded promotion-attempt elimination experiment

The CPU reply loop normally tests each generated board move first without
promotion, then retries the same move with promotion enabled. A new
compile-time candidate, `MINI_SHOGI_SKIP_IMPOSSIBLE_PROMOTION`, uses the
moving piece kind and source/destination ranks to skip that second attempt
unless the piece is promotable and either square is in its promotion zone.
The test is limited to the terminal reply path and retains the normal
legality validator for every attempted move.

GitHub Actions run [52905728019](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52905728019)
built the candidate and ran the same terminal interaction suite. The result
was **4,012 bytes**, SHA-256
`a8d779a8a33b30b0f5da04074dd315e3fb75887fb561f27e8d9f132e21848956`.
This is 108 bytes larger than the selected 3,904-byte build. The additional
rank, side, and piece-kind conditions cost more machine code than the
omitted promotion retries save in this build. The candidate is retained in
the size matrix as a measured negative result, not selected for release.

The 23-profile i386 matrix completed successfully. Its best remains
`gcc-i386-oz-jump-tables` at **3,904 bytes**, SHA-256
`853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f`.
Both the candidate and the selected artifact passed the terminal test suite.

## 2026-12-31: direct in-place CPU reply experiment

The usual CPU reply loop copies the full `Position` before trying a candidate,
then copies the accepted position back. The legal-move function also creates
its own transactional copy. Added `MINI_SHOGI_REPLY_INPLACE` together with
`MINI_SHOGI_INPLACE_LEGAL_MOVE` to test applying candidates directly to the
live position and relying on the in-place validator to roll back rejected
moves.

The candidate passed the terminal interaction suite and the i386 ELF checks
in GitHub Actions run
[52906312644](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52906312644).
It measured **3,928 bytes**, SHA-256
`acf7f7ea2047a9ff1c8ac2cae289c34d92a555bff616da3d31a878e226de5c2c`,
24 bytes larger than the selected 3,904-byte baseline. The approach is not
selected. The result suggests that the explicit rollback implementation
costs more code than the outer copy/commit sequence it removes.

The i386 matrix now contains 24 profiles. The selected
`gcc-i386-oz-jump-tables` executable remains **3,904 bytes** with SHA-256
`853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f`.

## 2026-12-31: transactional direct reply path selected at 3,892 bytes

The in-place rollback candidate measured 3,928 B, so it was not selected.
A more compact variant was then tested: `MINI_SHOGI_REPLY_DIRECT_SAFE`
makes `reply()` call `position_apply_legal_move(p, move)` directly on the
live position, without creating a caller-side `Position next` copy.
The normal legal-move validator remains transactional: it creates its own
temporary position and commits to `p` only after all legality checks pass.
A rejected candidate therefore leaves the live position unchanged; the
explicit rollback path and `MINI_SHOGI_INPLACE_LEGAL_MOVE` are not needed.

The candidate measured **3,892 bytes**, SHA-256
`5af34520f4ed72d3f1759e3a9f482d4989aa23c0eb47209a465a7738b3d8f964`.
It saves 12 B relative to the prior 3,904-byte jump-table build, 52 B
relative to the 3,944-byte no-jump-table build, and 252 B relative to the
4,144-byte x86-64 build.

The selected option was added to `TERMINAL_I386_FLAGS` in
`programs/shogi/Makefile`, so the ordinary `terminal-i386-build`,
`terminal-i386-test`, and `terminal-i386-size` targets now reproduce the
smaller result. GitHub Actions run
[52906644115](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52906644115)
verified the exact production Makefile build: ELF32 i386 ET_EXEC, one
PT_LOAD segment, no undefined symbols, and **3,892 bytes** after stripping
and removal of non-loadable section metadata. The exact artifact passed the
terminal interaction tests before and after minimization. Its unstripped
image was 5,152 B; after stripping it was 4,076 B; final loadable image was
3,892 B.

The i386 matrix now contains 25 profiles. The new
`gcc-i386-oz-jump-reply-direct-safe` candidate was also built and passed
the same post-minimization interaction test. It is the matrix winner at
**3,892 B**. The previous 3,904-byte `gcc-i386-oz-jump-tables` remains
recorded as the prior best; the 3,928-byte in-place rollback version and
the 3,912-byte fixed-start shortcut remain measured but rejected.
