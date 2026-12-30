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


## 2026-12-30 — Compact Linux process entry reduces terminal game to 4,128 bytes

### Change

Added `terminal/start_compact.S` and switched the Makefile release target from `terminal/start.S` to this startup sequence.

The new entry point relies on the System V AMD64 ABI's guarantee that the initial process RSP is 16-byte aligned. It therefore removes the previous `andq $-16,%rsp` realignment. It also omits RBP clearing because the release build omits frame pointers and unwind tables. Finally, the exit syscall number is written to AL after `tiny_terminal_main` returns zero in EAX.

### Measured result

- GCC: 15.2.0; Ubuntu 26.04; Linux x86-64.
- One-load ELF, stripped and with non-loadable section metadata removed: **4,128 bytes**.
- Previous verified release: 4,144 bytes.
- Net file reduction: **16 bytes (0.386%)**.
- SHA-256: `94c71f4a35d0d1df163a903270ed4168276c8479dc170fc57df53f19f3459577`.
- Matrix candidate `gcc-compact-start`: [CI run 52690824272](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52690824272), job and artifact upload successful.
- Normal Makefile release: [CI run 52690980719](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52690980719), terminal build, interaction test, and size report successful.

The final stripped/trimmed file passed `terminal/test.py`, including legal move handling, rejection of invalid inputs, board/hands display, CPU reply and clean quit. The old `terminal/start.S` remains in the repository as a conservative startup reference.


## 2026-12-30 — ELF32/i386 becomes the smallest verified playable profile: 3,948 bytes

### Implementation

Added a second Linux syscall backend in `terminal/tiny_terminal.c`:

- x86-64 continues using the `syscall` instruction and the x86-64 syscall register ABI.
- i386 uses `int $0x80` with EAX/EBX/ECX/EDX for the syscall number and arguments.

Added:
- `terminal/start_i386.S`: i386 process entry and exit.
- `terminal/elf-i386.ld`: one-`PT_LOAD` ELF32 layout.
- `terminal/minimize_elf32.py`: removes non-loadable ELF32 section metadata while retaining the single load segment.
- `terminal-build-i386`, `terminal-test-i386`, `terminal-size-i386` Makefile targets.
- i386 compiler probes in `terminal/size-matrix.sh`; CI installs `gcc-multilib`.

### Why ELF32 was worth testing

ELF32 has a 52-byte ELF header and one 32-byte program header: **84 bytes** total. The current ELF64 format uses a 64-byte ELF header and one 56-byte program header: **120 bytes** total. This saves 36 fixed container bytes before considering instruction encoding. The 32-bit compiler also uses 32-bit pointers and direct `int 0x80` system calls, so the final result depends on the complete generated image rather than header arithmetic alone.

### Verified result

- Candidate: `gcc-i386-oz-lto`.
- Compiler: GCC 15.2.0 with `-m32 -Oz -flto`.
- Format: ELF32 ET_EXEC, EM_386, one PT_LOAD, no section-header table.
- Final file size: **3,948 bytes**.
- SHA-256: `c9d656d15ce64f2e48476107084df4622e9e1eb220d647db2f77c4a353818ff8`.
- Matrix CI: [run 52691978632](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52691978632), successful; its size-matrix job built, trimmed and ran the candidate's terminal interaction tests.
- Compared with the 4,128-byte x86-64 profile, this is **180 bytes smaller (4.36%)**.
- A plain GCC i386 `-Oz` build without LTO measured 4,365 bytes, so LTO is material to the result.

The x86-64 4,128-byte build remains available. The 3,948-byte i386 ELF requires an x86 Linux kernel with IA32 compatibility support when run under x86-64. It is not a macOS or ARM executable. The repository's default `terminal-build` remains x86-64 for systems without the multilib toolchain; use `make terminal-size-i386` for the smallest reproducible Linux/x86 profile.


## 2026-12-30 — Further i386 reduction to 3,944 bytes

The initial ELF32 profile was 3,948 B. A second i386 size-matrix iteration tested:

- `-mregparm=3`: no change.
- `-mpreferred-stack-boundary=2 -mincoming-stack-boundary=2`: reduced the image to 3,944 B.
- Omitting `HLT` after Linux `SYS_exit`: by itself also produced 3,944 B.
- Combining the 4-byte internal stack boundary with the non-returning exit stub did not reduce beyond 3,944 B; the combined binary was 3,944 B.
- `-fshort-enums` and `-funsigned-char` changed some code bytes but did not reduce the total file length.

The selected 3,944-byte candidate is `gcc-i386-stack4-nohlt-lto`:

- GCC 15.2.0, `-m32 -Oz -flto`.
- `-mpreferred-stack-boundary=2 -mincoming-stack-boundary=2` for the fully internal C ABI.
- `terminal/start_i386_noreturn.S`; Linux `SYS_exit` does not return, so the trailing `HLT` is unnecessary.
- ELF32 single `PT_LOAD`, stripped and trimmed.
- SHA-256: `d46fdb0f03af8c7ab707ca5231155d7198374ec3576efb666e5b51930306e654`.
- 3,944 bytes; **4 bytes below** the previous 3,948-byte profile and **184 bytes below** the 4,128-byte x86-64 profile.
- CI: [run 52693118537](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52693118537), size-matrix job successful; candidate passed the same terminal interaction test.

The Makefile's `terminal-build-i386` and `terminal-size-i386` targets now use this candidate's startup source and stack-boundary flags. The subsequent terminal CI run is required to certify that the exact Makefile path reproduces the matrix artifact.

## 2026-12-30 — Move bitfield ordering reduces the playable i386 ELF to 3,932 bytes

### Experiment

The \`Move\` value uses two bytes: seven bits for \`from\`, seven for \`to\`, and two for \`promote\`. The default compact order was \`from:7, to:7, promote:2\`. Two alternative field orders were compiled with the same i386 flags and the exact same terminal interaction test:

1. \`from:7, promote:2, to:7\` — \`MINI_SHOGI_MOVE_PROMOTE_MID\`.
2. \`to:7, from:7, promote:2\` — \`MINI_SHOGI_MOVE_TO_FIRST\`.

Both assembled to 3,932 bytes. The first was selected because it preserves \`from\` in the least-significant seven bits, as in the prior layout, while moving the promotion field before the destination field.

### Verified measurement

- Candidate: \`gcc-i386-stack4-nohlt-promote-mid-lto\`.
- ABI/toolchain: GCC 15.2.0, Linux i386, \`-m32 -Oz -flto\`, 4-byte internal stack boundary, nonreturning i386 startup.
- \`Move\` representation: \`from:7\`, \`promote:2\`, \`to:7\`, still exactly two bytes.
- Final stripped/trimmed ELF32 size: **3,932 bytes**.
- SHA-256: \`51e4f7e14ce94f06e9925213481036ed6d4f2f177e3e9c043c01bad667549bd8\`.
- The alternate \`to:7, from:7, promote:2\` order also measured 3,932 B; SHA-256: \`98d61d7da11d5d87f7020b4089b5e5ac14ea658b0a013fe6f21e552efd3710a2\`.
- Matrix CI: [run 52694181283](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52694181283). Both alternative field orders passed the terminal interaction tests; the matrix selected the \`promote-mid\` layout.
- Makefile release CI: [run 52695134819](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52695134819). The exact \`terminal-size-i386\` path rebuilt the 3,932-byte ELF, passed the post-trim interaction tests, and reproduced the SHA-256 above.

### Size effect

Compared with the previous 3,944-byte profile, the two-byte structure layout change saves **12 bytes** in the final executable. The structure remains two bytes and keeps a two-bit promotion field; values greater than one remain representable and can still be rejected by existing validation logic. No Shogi rule or user-visible command was removed.

The default x86-64 build remains the 4,128-byte fallback. The i386 Makefile release now enables \`MINI_SHOGI_MOVE_PROMOTE_MID\` in \`TERMINAL_I386_FLAGS\`.

## 2026-12-30 — Integrated minimum reaches 3,916 bytes; Makefile recipe fixed

### What changed

The 3,924-byte overlapped-header candidate and the 3,932-byte conventional ELF32 Move-reordered candidate were not yet a combined build. The size-matrix overlap builder was then updated to include MINI_SHOGI_MOVE_PROMOTE_MID as well. This integrated profile measured **3,916 bytes**, rather than the earlier arithmetic prediction of 3,912 bytes.

The selected Move remains two bytes with fields from:7, promote:2, to:7. The ELF container remains the Linux/i386-specific overlapped-header layout: the only PT_LOAD program header starts at file offset 32, overlaps unused section-header metadata, and maps the load segment starting at file offset 52.

### Makefile failure and correction

The first Makefile reproduction failed before packing the executable. GNU Make expanded single-dollar shell variables such as $stage, $raw, $entry, and $3 before Bash received the recipe. The packer consequently received malformed values (ntry rather than a hexadecimal entry address).

The recipe was fixed by escaping shell variable and command substitutions as $$stage, $$(...), and $$3. No changes to the ELF packer or linker layout were needed for this Makefile failure.

### Final measurement

- Exact file size: **3,916 bytes**.
- SHA-256: 90e045047e010c7f8f200597c4cc9bf861b715e4f99bdf448ad7ffb8f09e0e09.
- Candidate: gcc-i386-overlap-stack4-nohlt-lto.
- Compiler: GCC 15.2.0, -m32 -Oz -flto, 4-byte internal stack-boundary profile, nonreturning i386 exit stub, MINI_SHOGI_MOVE_PROMOTE_MID.
- Build method A: make terminal-size-i386-overlap; packer output, 3,916-byte file, and terminal interaction test all succeeded.
- Build method B: independent terminal/size-matrix.sh overlap candidate also measured 3,916 bytes and the same SHA-256.
- CI: [run 52726496884](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52726496884), both terminal and size-matrix jobs successful.
- The C11 cross-platform test workflow associated with the same source revision completed its functional jobs successfully; packed-move tests passed on Ubuntu and macOS, along with the sanitizer, mailbox, move-direction, and protocol jobs.

### Corrected size comparison

| Artifact | Bytes | SHA-256 prefix | Notes |
|---|---:|---|---|
| Linux/i386 overlapped-header + reordered Move | **3,916** | 90e045047e01 | Smallest tested; Linux loader-specific |
| Conventional Linux/i386 ELF32 + reordered Move | 3,932 | 51e4f7e14ce9 | Easier to inspect with standard ELF tools |
| Linux/x86-64 ELF64 compact startup | 4,128 | 94c71f4a35d0 | Compatibility profile |

The 3,916-byte file saves **16 bytes** versus conventional ELF32 and **212 bytes (5.14%)** versus the 4,128-byte ELF64 profile. The 3,912-byte estimate was not achieved; all project records now use the measured 3,916-byte result.

### Compatibility warning

This minimum-size file is a deliberately non-canonical ELF32 image. The ELF section-table metadata is overlaid by the program header. It was verified by actual execution on Linux/i386-compatible CI runners, not by portability across all ELF loaders or inspection utilities. Keep the 3,932-byte conventional ELF32 target as the interoperable alternative.

## 2026-12-30 — Integrated minimum reduced again to 3,900 bytes

### Two further code-level optimizations

Starting from the verified 3,916-byte Linux/i386 overlapped-header executable, two independent transformations were measured:

1. **Mailbox-to-board square index.** The mailbox target has the form target = row*11 + file + 1, with two guard rows. The board square is row*9 + file, hence:
   square = target - 2*(target/11) - 19.
   The terminal generator now has a compile-time-selected path using this algebraic identity instead of computing both row and file separately. C11 mailbox-board tests on Ubuntu and macOS passed, and the resulting overlapped terminal candidate measured 3,908 B.
2. **Piece glyph case conversion.** For valid terminal piece codes, p is 0 for empty, 1..14 for Black pieces, and 17..30 for White pieces. Uppercase ASCII piece letters become lowercase by setting bit 5. The optimized glyph expression is c | ((p & WHITE_BIT) << 1), removing a conditional path and arithmetic add. This path is enabled only in the i386 terminal size profile.

The separate fixed-length literal-output experiment was rejected: it measured 3,924 B, larger than the 3,908 B linear-index profile.

### Current integrated result

- Size: **3,900 bytes**.
- SHA-256: 5bc95955cffd3141f2faa814adc011e00213c33d70d91b1bf9e12fcdc2584e2e.
- Target: gcc-i386-overlap-stack4-nohlt-lto.
- Compiler: GCC 15.2.0, -m32 -Oz -flto, 4-byte internal stack boundary, nonreturning i386 exit, MINI_SHOGI_MOVE_PROMOTE_MID, MINI_SHOGI_MAILBOX_LINEAR_INDEX, and MINI_SHOGI_GLYPH_FAST.
- The normal Makefile target make terminal-size-i386-overlap rebuilt, packed, and executed the exact 3,900-byte file.
- The independent size matrix selected the same 3,900-byte candidate with the same SHA-256.
- CI: [run 52728201704](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52728201704), terminal and matrix jobs succeeded.
- The associated C11 workflow [run 52728201754](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52728201754) passed all jobs, including the mailbox-board tests on Ubuntu and macOS, packed-Move tests, sanitizers, protocol tests, and both-platform build/test jobs.

### Size comparison

| Artifact | Bytes | SHA-256 prefix | Scope |
|---|---:|---|---|
| Linux/i386 overlapped-header + linear mailbox index + glyph bit operation | **3,900** | 5bc95955cffd | Smallest tested; Linux-loader-specific |
| Conventional Linux/i386 ELF32 + reordered Move | 3,932 | 51e4f7e14ce9 | Cleaner ELF interoperability |
| Linux/x86-64 ELF64 compact startup | 4,128 | 94c71f4a35d0 | Compatibility profile |

The current 3,900-byte image is 32 B smaller than conventional ELF32 and 228 B (5.52%) smaller than the x86-64 alternative. Its ELF section-table fields are overlaid by the program header; treat it as a deliberately non-canonical Linux/i386 executable, not a portable ELF image.

## 2026-12-30 — Bounded hand-count formatting reduces the integrated ELF32 to 3,872 bytes

### Proof and test

The text-only terminal profile starts from the standard Shogi initial position and accepts only legal moves and drops. Shogi piece inventory is conserved: there are at most 18 pawns total and at most 4 of each of lances, knights, silvers, and golds, and 2 of each of bishops and rooks. Captures transfer a piece to the capturer's hand in its unpromoted form; drops move the same piece back onto the board. Thus a reachable hand count for any piece kind is always in the range 0..18.

Added:
- \`terminal/hand_bound_test.c\`, a small harness that calls the exact terminal hand formatter for counts 0 through 18.
- \`terminal/hand_bound_test.py\`, which compares the complete expected output byte-for-byte.
- Makefile target \`make terminal-hand-bound-test\`.
- A CI step that runs this test before accepting the minimum-size profile.

The test printed \`B:-\` for zero and \`B: P1\` through \`B: P18\` for all nonzero counts. CI reported \`Hand formatter counts 0..18 passed.\` The macro \`MINI_SHOGI_HAND_COUNTS_LT20\` is restricted to the standard-start terminal build. Do not use it in a generic engine that can load arbitrary or externally supplied positions.

### Code-size change

The previous formatter used division and remainder by 10 to emit a decimal count. The bounded path uses a fixed tens digit:
- If count >= 10, append \`'1'\` and subtract 10.
- Append the remaining single digit.

This removes generic decimal division/remainder code from the terminal formatter. The bounded path is now part of \`TERMINAL_I386_FLAGS\` and the i386 matrix baseline.

### Verified build

- Artifact: **3,872-byte** Linux/i386 overlapped-header ELF32.
- SHA-256: \`c925241707794dcb965454a24fbdcd70c887ca0b9b6e1ad35fce9dc45660c681\`.
- Conventional sectionless ELF32 fallback: **3,888 bytes**, SHA-256 \`4d0be0afe76949b8ed028180431a0209ba7bd18341dc1f26114978400a2f203e\`.
- Linux x86-64 fallback: 4,128 bytes, SHA-256 \`94c71f4a35d0d1df163a903270ed4168276c8479dc170fc57df53f19f3459577\`.
- Makefile path rebuilt, packed, and executed the 3,872-byte file; the 0..18 hand-count test also passed in [CI run 52729740411](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52729740411).
- The independent size matrix selected the same 3,872-byte candidate and the same SHA-256 in that run.
- C11 rule and platform workflow [run 52729740435](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52729740435) passed all 20 jobs, including Ubuntu/macOS mailbox-board, packed-Move, compact-buffer, direct-attack, relative-direction, protocol, sanitizer, and build/test jobs.

The integrated image is 16 bytes smaller than the conventional 3,888-byte ELF32 and 256 bytes (6.20%) smaller than the 4,128-byte x86-64 profile. It retains the Linux-specific overlapped-header format; use the conventional ELF32 or x86-64 alternative where loader compatibility is more important than the last bytes.

## 2026-12-30 — Hand output buffer trimmed to 32 bytes without changing ELF length

The hand formatter's standard-start bound also proves its output buffer can be reduced. A line contains:
- 2-byte side prefix (\`B:\` or \`W:\`);
- at most seven hand entries, each using at most four bytes (space, piece letter, two decimal digits);
- 1 newline.

The maximum line length is therefore 2 + 7*4 + 1 = **31 bytes**. The formatter uses a length-counted write and does not append a NUL byte, so a 32-byte local array is sufficient.

Under \`MINI_SHOGI_HAND_COUNTS_LT20\`, the local array changed from 48 to 32 bytes. The hand-bound harness still passed every value 0..18. This reduced the function's stack allocation by 16 bytes, but the final executable remained **3,872 bytes**; this is a stack-usage improvement, not another file-size reduction.

The updated 3,872-byte overlapped ELF32 now has SHA-256:
\`c925241707794dcb965454a24fbdcd70c887ca0b9b6e1ad35fce9dc45660c681\`.
The conventional 3,888-byte ELF32 has SHA-256:
\`4d0be0afe76949b8ed028180431a0209ba7bd18341dc1f26114978400a2f203e\`.

Both Makefile terminal and size-matrix jobs passed in [CI run 52730869304](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52730869304); the dedicated hand-count formatter test passed in the terminal job. The C11 Ubuntu/macOS and sanitizer workflow [run 52730869313](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52730869313) also passed all jobs.

## 2026-12-30 — USI input and reply buffers reduced from 8 to 6 bytes

The terminal input parser stores one line and adds a NUL terminator. The longest valid USI move is five characters (four square coordinates plus an optional promotion marker); a drop is four characters and quit is one. Therefore an input buffer of six bytes is sufficient. The reply formatter also emits at most five characters plus NUL, so its output buffer can likewise be six bytes.

Changed:
- \`char input[8], move[8]\` to \`char input[6], move[6]\`.
- Extended \`terminal/test.py\` with 6-, 7-, and 8-character malformed lines before the existing invalid-move and legal-move cases.
- Tightened the interaction test to require at least six rejection markers, covering all three overlong inputs plus the existing illegal move, invalid promotion and unavailable drop.

The parser consumes the remainder of an overlong line before returning an error; shortening the destination buffer therefore does not leave trailing characters to be misinterpreted as a second command.

### Verification

- The terminal Makefile build, standard interaction test, 0..18 hand-count formatter test, and size matrix all passed in [CI run 52731731428](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52731731428).
- The Ubuntu/macOS C11 rules and platform workflow [run 52731731353](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52731731353) passed all 20 jobs.
- Overlapped-header ELF32 remains **3,872 bytes**; SHA-256: \`c925241707794dcb965454a24fbdcd70c887ca0b9b6e1ad35fce9dc45660c681\`.
- Conventional sectionless ELF32 remains **3,888 bytes**; SHA-256: \`4d0be0afe76949b8ed028180431a0209ba7bd18341dc1f26114978400a2f203e\`.

This buffer reduction did not shorten the executable file; it preserves the 3,872-byte size while bounding the terminal's local input/output buffers exactly to the valid USI protocol lengths.


## 2026-12-30 — \`-march=i386\` reduces the tested minimum to 3,860 bytes

### Finding

The existing 3,872-byte overlapped ELF32 candidate was rebuilt with GCC's explicit \`-march=i386\` target. This changes instruction selection and register allocation while retaining the same C code, linker script, overlapped ELF packer, hand-count bound, algebraic mailbox index, bitwise glyph conversion, two-byte Move layout, and six-byte USI buffers.

The result is **3,860 bytes**, a further 12-byte reduction.

### Verified binaries

- Linux/i386 overlapped-header ELF32: **3,860 B**.
- SHA-256: \`a9b4c4f21ddb4c4cca6dd66cba6ab14cd85ad0ffb2c8fcc36460278c37d27ce6\`.
- Conventional sectionless ELF32: **3,880 B**.
- Conventional ELF32 SHA-256: \`7d094c8835e15dd8c3c7e86f3b159839496bc13f707f91b763a5056d2f9c11e9\`.
- Linux x86-64 alternative: **4,128 B**, SHA-256 \`0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2\`.

The Makefile's i386 flags now include \`-march=i386\`, and the independent size-matrix i386 base uses the same setting. The normal terminal job built the x86-64 alternative, conventional ELF32, and overlapped ELF32; the overlapped candidate passed the same terminal interaction test. The size-matrix independently selected the 3,860-byte overlapped image with the same digest. Both terminal and matrix jobs passed in [CI run 52733299895](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52733299895). The cross-platform C11 workflow passed all 20 Ubuntu/macOS jobs in [run 52733299945](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52733299945).

### GCC option experiments

All candidates were linked, packed as the same Linux/i386 ELF, and required to pass the terminal interaction test before their sizes were counted.

| Option change | Final bytes | Conclusion |
|---|---:|---|
| \`-march=i386\` | **3,860** | Adopted; 12 B smaller |
| \`-Os\` instead of \`-Oz\` | 3,984 | Reject |
| \`-flto-partition=one\` | 3,860 | Same image as current profile |
| \`-fno-tree-dominator-opts\` | 3,880 | Reject |
| \`-fno-ipa-cp\` | 3,956 | Reject |
| \`-fno-inline-small-functions\` | 3,860 | Same length; different digest |
| \`-fpack-struct=1\` | 3,932 | Reject |
| Function/jump/loop/label alignment set to 1 | 3,860 | Same image as current profile |
| 99-byte batched board output | 3,888 | Reject; the row-at-a-time output is smaller |

The selected profile targets the original i386 instruction set. That is the intended minimum ISA for this executable; it does not use newer SIMD or later x86 extensions. On modern x86-64 Linux, execution still requires IA32 compatibility support.

### Active build commands

- Minimum-size Linux/i386 ELF: \`make terminal-size-i386-overlap\`.
- Conventional ELF32 compatibility format: \`make terminal-size-i386\`.
- Normal x86-64 fallback: \`make terminal-size\`.

Keep these three artifact categories separate in size comparisons: the overlapped ELF is Linux-loader-specific, the conventional ELF32 has standard ELF header metadata, and the x86-64 fallback targets a different ABI.

## 2026-12-30 — i386 tuning audit confirms -march=i386 as the smallest target

A follow-up matrix varied the tuning CPU while holding the minimum ISA fixed at -march=i386. Every candidate used the same one-PT_LOAD overlapped ELF packer and terminal interaction test.

| Variant | Final bytes | Outcome |
|---|---:|---|
| -mtune=i386 | 3,860 | Same hash as current baseline |
| -mtune=i486 | 3,860 | Same size, different hash |
| -mtune=pentium | 3,888 | Larger |
| -mtune=i686 | 3,912 | Larger |
| -mno-align-stringops | 3,860 | Same hash as current baseline |

No tuning CPU reduced the executable below 3,860 bytes. -mtune=i386 and -mno-align-stringops reproduce the current baseline byte-for-byte, while -mtune=i486 generates a different file of the same length. Keep the simpler -march=i386 profile without an additional -mtune override.

The same run rechecked other GCC variants: -Os measured 3,984 B, -fno-tree-dominator-opts 3,868 B, -fno-ipa-cp 3,960 B, -fpack-struct=1 3,920 B, and the batched-board-output candidate 3,876 B. -flto-partition=one, -fno-inline-small-functions, and alignment-to-one candidates all remained at 3,860 B; none reduced it further.

- Terminal Makefile and size matrix jobs both passed in [run 52734290570](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52734290570).
- The C11 cross-platform workflow passed all 20 Ubuntu/macOS jobs in [run 52734290597](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52734290597).
- Current minimum remains 3,860 B, SHA-256 a9b4c4f21ddb4c4cca6dd66cba6ab14cd85ad0ffb2c8fcc36460278c37d27ce6.


## 2026-12-30 — Packed-structure target reduces the tested minimum to 3,840 bytes

The existing 3,844-byte overlapped ELF32 profile was rebuilt with GCC's -fpack-struct option while retaining -march=i386, -Oz, LTO, the compact process-entry stub, the 2-byte Move layout, bounded hand counts, algebraic mailbox indexing, bitwise glyph conversion, and the six-byte USI buffers.

The flag changes structure alignment. The terminal is a freestanding, self-contained executable, so this is acceptable as long as every translation unit in the link uses the same flag. It must not be mixed with separately compiled objects that expect the default C structure ABI.

### Verified artifacts

- Linux/i386 overlapped-header ELF32: **3,840 bytes**.
- SHA-256: 7991e97888ce7e2c8f5305bcba4dabf0ceec138cba6f756fe5bcc3da6a86aa3d.
- Conventional sectionless ELF32: **3,860 bytes**.
- Conventional ELF32 SHA-256: 9081d971fa5c2f3d390a47bf46a1eff47fbe2ef0f9f852debdc2397e156a4760.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.

The normal Makefile job rebuilt and tested the x86-64, conventional i386, and overlapped i386 profiles. The overlapped image passed the terminal interaction suite; the hand-count formatter test again passed counts 0..18. The independent size matrix selected the same 3,840-byte candidate and matching SHA-256. Both terminal and matrix jobs passed in [CI run 52765274202](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52765274202). All 20 jobs of the Ubuntu/macOS C11 workflow passed in [run 52765274197](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52765274197).

### Rejected layout experiment

A terminal-only one-bit promotion field (from:7, promote:1, to:7) still occupied two bytes, but generated a **3,872-byte** image under the tested configuration, compared with 3,844 bytes for the two-bit baseline. It was not adopted. The selected Move layout retains the two-bit promotion field, allowing the existing code to represent and reject out-of-range promotion values in builds that use the normal layout.

### Current size comparison

| Artifact | Bytes | SHA-256 prefix | Notes |
|---|---:|---|---|
| Linux/i386 overlapped-header ELF32 + -fpack-struct | **3,840** | 7991e97888ce | Current smallest tested; Linux-specific |
| Conventional Linux/i386 ELF32 + -fpack-struct | 3,860 | 9081d971fa5c | Standard ELF metadata |
| Linux/x86-64 ELF64 | 4,128 | 0cdf177014c6 | Compatibility fallback |

The minimum-size image is 20 bytes below conventional ELF32 and 288 bytes (6.98%) below the x86-64 profile. Keep the conventional and x86-64 forms for environments where the non-canonical overlapped ELF container is unsuitable.


## 2026-12-30 — Passing the parsed input length reduces the terminal ELF to 3,824 bytes

### Change

The terminal line reader already returns the number of input characters. Before this change, apply_human ignored that result and scanned the NUL-terminated string a second time to determine whether the action was a four-character drop, four-character move, or five-character promoted move.

The terminal-only compile option MINI_SHOGI_PASS_INPUT_LENGTH changes apply_human to accept the length returned by line(). The main loop passes that existing value directly. This removes the redundant scan without changing the parser's accepted syntax, the six-byte input buffer, or error handling. Overlong inputs are still rejected by line() before the parser is called.

### Measured alternatives

| Variant | Bytes | Result |
|---|---:|---|
| Existing packed-structure baseline | 3,840 | Previous minimum |
| Fixed-length CPU reply output only | 3,852 | Reject; longer |
| Passed input length only | **3,824** | Adopted; 16 B smaller |
| Both optimizations together | 3,836 | Reject; 12 B larger than input-length only |

The fixed-length reply experiment used the fact that normal moves and drops occupy four characters, while promoted moves occupy five. It replaced the generic puts1 length scan with a test of move[4]. Under this compiler profile, the conditional and call changes outweighed the eliminated scan. Combining it with the input-length handoff also remained larger.

### Verified artifacts

- Linux/i386 overlapped-header ELF32: **3,824 bytes**.
- SHA-256: cf7d66c2b5e0455ef80ad397c33cc1c1cfaa4b41bde879092af8deb9f1a7db43.
- Conventional sectionless ELF32: **3,840 bytes**, SHA-256 795d68f23b33c1743b35eef173c496f85d63c4c72c3ada65a27f30d6a7175f63.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.

The Makefile rebuilt the standard ELF32 and overlapped ELF32, passed both interaction tests, and reproduced the exact 3,824-byte size and hash. The 0..18 hand-count test also passed. The independent size matrix selected the same 3,824-byte candidate in [CI run 52767498127](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52767498127). The C11 workflow passed all 20 Ubuntu/macOS jobs in [run 52767498072](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52767498072).

The 3,824-byte file is 16 bytes smaller than conventional ELF32 and 304 bytes (7.36%) smaller than the x86-64 alternative. It remains a Linux/i386-specific non-canonical ELF image because the program header overlaps section-table metadata.


## 2026-12-30 — Unsigned square-range check rejected

An alternate square parser converted file/rank characters to unsigned zero-based offsets and checked each offset against 8 before computing the square index. This was intended to replace the signed lower/upper character comparisons with compact range checks.

The candidate was compiled only behind MINI_SHOGI_SQUARE_UNSIGNED_RANGE, leaving the selected Makefile profile unchanged. The same terminal interaction and hand-bound tests passed, but the size matrix measured **3,836 bytes**, 12 bytes larger than the 3,824-byte passed-input-length baseline. It was rejected.

- Baseline: 3,824 B, SHA-256 cf7d66c2b5e0455ef80ad397c33cc1c1cfaa4b41bde879092af8deb9f1a7db43.
- Unsigned range candidate: 3,836 B, SHA-256 2f92bbbe8f6135070408ea8bacb12864682347b8ad0cd37af46ec0c01759dee0.
- Terminal and size-matrix jobs passed in [CI run 52768550977](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52768550977).
- The C11 Ubuntu/macOS workflow passed all 20 jobs in [run 52768550978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52768550978).

The signed character checks therefore remain in the selected implementation. The compile-time alternative is retained as a measured experiment, not enabled by the Makefile.


## 2026-12-30 — Shorter line-buffer bound brings the ELF to 3,820 bytes

### Change

The line reader previously checked whether a new byte would fit using `n + 1 < cap`. The selected path now uses the equivalent expression `n < cap - 1`:

- If the next byte fits before the reserved NUL terminator, store it and increment n.
- Otherwise set the existing overlong-line flag and continue reading until newline, then reject the entire line.

This preserves the previous behavior for normal input, carriage returns, empty lines, overlong lines, and EOF handling. No buffer size or accepted input length changed.

### Candidate comparison

| Candidate | Size | SHA-256 | Result |
|---|---:|---|---|
| Previous passed-input-length profile | 3,824 B | cf7d66c2b5e0 | Prior minimum |
| Dynamic bound `n < cap - 1` | **3,820 B** | f04db561583c | Adopted |
| Terminal-specific `n < 5` | **3,820 B** | f04db561583c | Same exact image; not selected |
| Unsigned square-range validation | 3,836 B | 2f92bbbe8f61 | Rejected; 12 B larger |

The dynamic-capacity expression is preferred over the hard-coded five-byte limit because it states the actual invariant in terms of the caller-supplied buffer capacity. Both alternatives produced the exact same bytes and hash under this terminal profile.

### Verified artifacts

- Linux/i386 overlapped-header ELF32: **3,820 bytes**.
- SHA-256: f04db561583ccac74f88ec6d074ac6a19c189f28e1f141d13d14cd49099bbb4b.
- Conventional sectionless ELF32: **3,836 bytes**, SHA-256 10fbf17db12de24718914e250188576467d36a7f9f4ede4f9ce2a4200773ffa4.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.

The Makefile rebuilt and executed the overlapped ELF, passed the terminal interaction tests, and passed the hand-count 0..18 test. The independent size matrix selected the same 3,820-byte file with the same SHA-256. Both jobs passed in [CI run 52770139208](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52770139208). All 20 Ubuntu/macOS C11 jobs passed in [run 52770139115](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52770139115).

The new minimum is 16 bytes below the conventional ELF32 image and 308 bytes (7.46%) below the x86-64 profile. The overlapped-header format remains Linux/i386-specific; the 3,836-byte conventional ELF32 is retained as the cleaner ELF-inspection alternative.


## 2026-12-30 — Shared glyph/drop names reduce the terminal to 3,796 bytes

### Change

The terminal already had a table used to render board pieces:

- index 0: `.` for empty;
- indexes 1..14: uppercase piece letters.

Drop parsing separately embedded a second seven-character string, `PLNSGBR`. The terminal-only option `MINI_SHOGI_REUSE_GLYPH_NAMES` now uses `names[k + 1]` for the drop parser, removing the duplicate literal data. The existing hand-kind ordering maps PAWN..ROOK to indexes 1..7, so the lookup order is identical.

The glyph routine also uses direct `names[k]` lookup under `MINI_SHOGI_VALID_GLYPH_CODES`. This avoids a fallback range check for piece kinds that cannot occur in the standard-start terminal game. The dedicated `terminal-glyph-test` calls the actual function for EMPTY, every Black piece kind, and every White piece kind. It confirms that the direct table lookup and bitwise lowercase conversion produce the expected ASCII characters.

The dedicated `terminal-drop-parser-test` constructs a legal position for each hand piece, parses and applies all seven valid tokens (P/L/N/S/G/B/R), and checks the resulting board piece, consumed hand count, and side-to-move. It also rejects an unknown piece letter and an invalid coordinate. The test is run by the terminal CI workflow.

### Verified result

- Linux/i386 overlapped-header ELF32: **3,796 bytes**.
- SHA-256: ca940c1ff7094ef3904557812360dec64f9151b1fd80cddd66af9ca5318c0f25.
- Conventional ELF32: **3,812 bytes**, SHA-256 ae425c73bc5a8d1a1bd9369fae5b8c75200f97dfa856d9a6e82f843a0331c482.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.
- Makefile built and executed the exact 3,796-byte image; the independent size matrix selected the same byte count and SHA-256 in [CI run 52772995108](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52772995108).
- The terminal job passed the normal interaction tests, hand-count range 0..18, all reachable glyph codes, and all seven legal drop parser tests.
- All 20 Ubuntu/macOS C11 jobs passed in [run 52772995169](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52772995169).

Sharing the name table saves **8 bytes** versus the 3,804-byte direct-glyph-only executable. The 3,796-byte image is 16 bytes smaller than conventional ELF32 and 332 bytes (8.04%) smaller than the x86-64 fallback.

The valid-piece-code shortcut is specific to the standard-start terminal binary. A generic engine that imports arbitrary or unvalidated positions must retain the invalid-kind fallback and should not enable this compile-time assumption.


## 2026-12-30 — Reusing the generated human Move reduces the terminal to 3,792 bytes

### Change

The human input path already generates the current side's pseudo-legal Move array to verify that the parsed source/destination pair is a possible board move. The previous code then assembled a second Move structure from the parsed squares and promotion suffix, and passed that copy to the legal-move function.

The terminal-specific option `MINI_SHOGI_USE_GENERATED_MOVE_INPUT` now reuses the matching candidate:

1. Parse the source and destination coordinates as before.
2. Generate the pseudo-legal Move candidates as before.
3. Find the candidate whose `from` and `to` fields match the input.
4. Set only that candidate's `promote` field from the optional '+' suffix.
5. Pass the generated candidate directly to `position_apply_legal_move()`.

This keeps the same matching requirement and shared legal-move validation path. The candidate came from `generate_pseudo_legal()`, so its board indices and initial non-promoted field are already initialized. Promotion-zone checks, mandatory promotion, king-safety checks, and rejection of unavailable promotion are still performed by the existing apply function. The general reference engine does not enable this terminal-only macro.

### Verified result

- Linux/i386 overlapped-header ELF32: **3,792 bytes**.
- SHA-256: d6f83a48609653961d73bbc24893118b7bfbcf5ba7729ec2c48e166acc3c40a7.
- Conventional sectionless ELF32: **3,808 bytes**, SHA-256 1255cba5236acb16ebd135bbf9e867ab40a0c79656c044764032460f632d9930.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.

The Makefile rebuilt the overlapped image, passed the complete terminal interaction tests, and reproduced the exact 3,792-byte result and hash. The 0..18 hand-count test, all-reachable-glyph test, and all-seven-legal-drop parser test also passed. The independent size matrix selected the same 3,792-byte candidate in [CI run 52775094420](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52775094420). All 20 Ubuntu/macOS C11 jobs passed in [run 52775094383](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52775094383).

The selected candidate is 4 bytes smaller than the previous 3,796-byte build, 16 bytes smaller than conventional ELF32, and 336 bytes (8.14%) smaller than the x86-64 alternative. The overlapped ELF container remains Linux/i386-specific and non-canonical.


## 2026-12-30 — Generated-Move reuse brings the terminal to 3,788 bytes

### Human input parser optimization

The human parser already generates a pseudo-legal Move array and checks whether the user's parsed from/to pair matches one of those candidates. The earlier implementation then reconstructed a separate Move structure from the parsed input and passed the new object to the legal-move function.

The terminal-specific `MINI_SHOGI_USE_GENERATED_MOVE_INPUT` path now reuses the matching generated candidate. It sets only the candidate's promotion bit based on whether the input ends with '+', then passes that candidate directly to `position_apply_legal_move()`. The source/destination match, promotion validation, mandatory-promotion checks, king safety, and all other legal-move validation remain in the shared apply path.

The general C11 reference implementation does not enable this terminal-only macro.

### Drop parser comparison

A separate experiment changed drop-piece lookup from the seven-entry name-table search to a switch over P/L/N/S/G/B/R. This switch version measured **3,828 bytes**, compared with **3,788 bytes** for the shared glyph-name-table lookup, so the switch was rejected. The dedicated test compiled the switch variant and successfully parsed/applied all seven legal drop-piece types, while rejecting an unknown letter and invalid coordinate.

### Verified artifacts

- Linux/i386 overlapped-header ELF32: **3,788 bytes**.
- SHA-256: 2911daa8b466477719835337b7ab7be467b25858949dc5bedc56e57cf3c3dec5.
- Conventional sectionless ELF32: **3,808 bytes**, SHA-256 2c3af731d14abd0f07d722f65b51767f4c20a48ff0b4261b9e054c521bb4715b.
- Linux x86-64 ELF64: **4,128 bytes**, SHA-256 0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2.

The Makefile rebuilt and executed the 3,788-byte overlapped image and passed all terminal-specific tests: interaction, 0..18 hand-count formatting, every reachable glyph code, and all seven drop parser tokens. The independent size matrix selected the same candidate and hash in [CI run 52776100585](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100585). All 20 Ubuntu/macOS C11 jobs passed in [run 52776100452](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100452).

The generated-Move reuse saves **4 bytes** relative to the previous 3,792-byte build. The new 3,788-byte minimum is 20 bytes smaller than conventional ELF32 and 340 bytes (8.24%) smaller than the x86-64 alternative.
