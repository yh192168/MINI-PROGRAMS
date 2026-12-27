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


## 2026-12-27 — Cross-architecture executable study (in progress)

The comparison was restarted from the current main-branch terminal implementation rather than reusing measurements from the older 4,592-byte i386 experiment.

Verified reference and architecture measurements:

- Linux x86-64, GCC 15.2.0, freestanding one-PT_LOAD ELF: **4,144 bytes**, SHA-256 da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2. The exact release passes the terminal interaction test.
- Linux i386, GCC 15.2.0, freestanding one-PT_LOAD ELF32: **3,904 bytes**, SHA-256 853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f. The matrix candidate passes the same terminal interaction test. This is 240 bytes smaller than the current x86-64 release (5.79%).
- Linux i386, Clang 21.1.8, best tested candidate: **4,275 bytes**, SHA-256 6a773d9d682d08191833e34a9740431b589e0b65c620d7e365698c9a1d8480aa. It passes the same test but is 371 bytes larger than GCC i386 and 131 bytes larger than the x86-64 release.
- IA-16 GCC 6.3.0 DOS tiny-model COM: **5,012 bytes** generated. This raw COM image was not yet accepted as a verified playable release: the first DOSBox test used shell redirection unsupported by the DOSBox built-in shell, so it produced no captured output. A file-backed test image was added using DOS open/read/create/write services. The test image is not counted as the release size; the normal COM image is separately measured.

Why the i386 profile is smaller: the ELF32 image uses 32-bit code and register/stack conventions, smaller instruction encodings for this workload, and a 32-bit ELF header/program-header layout. The build is freestanding, has no C runtime or dynamic dependencies, removes non-loadable section metadata, and has one load segment. The result is the complete terminal game, not a move-generator fragment.

The move-generation and rule code was inspected for duplicate work. Unused SFEN/USI parsing, move-history, repetition and tournament-adjudication functions are not linked into the terminal image. The remaining candidate list is generated once per search; the same first-legal-action routine is used for mate detection and CPU response. A new experiment tests whether pseudo-legal drop candidates can avoid a second identical drop-pseudo-legality check at application time. Human-entered drops still receive an explicit pseudo-legality check before taking the trusted path. This is pending until the expanded illegal-drop tests and size matrix pass.

A second experiment compares the 11×13 mailbox generator with separate direction arrays and the coordinate-based 9×9 generator. The same current terminal logic and interaction tests are used for each variant.

A UPX self-extractor CI job now measures packed Linux ELF32/ELF64 and DOS COM images. Packed artifacts are accepted only if the packer integrity test passes and the packed executable itself runs through the same interaction/behavior oracle. Compression archive sizes are not used.

Current status (supersedes the earlier baseline bullets in this entry): **3,400-byte GCC i386 ELF** is the smallest verified complete executable; Linux x86-64 is 3,920 bytes. The 4,685-byte DOS COM and 3,642-byte 8086-UPX COM both pass DOSBox output-parity tests. Linux UPX 4.2.4 declines the small ELF files as below its packing threshold. No Guinness record claim is made.


## 2026-12-27 — Cross-architecture, self-extractor and duplicate-work experiments (ongoing)

This work is limited to the complete standard-start terminal Shogi game. The executable byte count, not source length, is the primary metric. Candidates are not accepted until the stripped/final file passes the same interactive tests; partial move generators are excluded from this comparison.

### Last completed size evidence

- Linux x86-64, GCC 15.2, one-PT_LOAD freestanding ELF: **4,144 bytes**, SHA-256 `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`. This is the last verified x86-64 release baseline before the latest startup/banner/buffer/transaction experiments.
- Linux i386, GCC 15.2, one-PT_LOAD ELF32: **3,692 bytes**, SHA-256 `520f586b06ef92c0aa4194dad0411791602e63869722225f20eb72aba1961a60`. The exact build profile uses `-march=i386 -fjump-tables`, the 523-slot capacity proof, trusted generated drops and terminal-input prevalidation. The same terminal interaction test passed. This was 212 bytes smaller than the 3,904-byte i386 profile and 452 bytes smaller than the 4,144-byte x86-64 baseline at that point.
- Clang i386 best measured profile: **4,275 bytes**, passed the same test, and was not selected.
- IA-16 GCC DOS COM: the 5,012-byte first-stage build was not yet verified at the time of this entry. This was superseded by the later 4,685-byte DOS COM build, which passed full DOSBox output parity.

### New code-size hypotheses added for measurement

1. **Remove redundant reply copies.** `position_apply_legal_move()` validates on its own temporary `Position` and commits only on success in the normal non-in-place path. `position_apply_drop_if_king_safe()` similarly creates its own temporary and commits at its end. The old reply loop additionally copied the whole position before each call, then copied it back after success. A compile-time `MINI_SHOGI_DIRECT_REPLY_APPLY` path calls these transactional functions directly and retains their own commit/rollback behavior. The original path remains as a matrix control.
2. **Union the candidate arrays.** `reply()` first enumerates board moves into a `Move[523]`, then enumerates drops into a `Drop[523]`; the arrays are never live at the same time. An optional `MINI_SHOGI_REUSE_MOVE_DROP_BUFFER` union allows them to occupy the same storage. Both union and non-union builds are included in the x86-64 and i386 matrices.
3. **Dry-run mate check.** At the top of the human turn, the program copied the full `game` into `probe` merely so `reply()` could answer whether any legal move exists without changing the real board. `MINI_SHOGI_REPLY_DRY_RUN` adds a non-committing mode: candidate positions remain temporary, and the real position is only assigned on the CPU-response call. This may eliminate the outer position copy. It is a separate matrix candidate.
4. **REP string routines.** `MINI_SHOGI_REP_STRING_ROUTINES` substitutes x86 `rep movsb`/`rep stosb` for the compact runtime `memcpy`/`memset` loops. Because register setup can outweigh the instruction savings, it is measured separately on x86-64 and i386 rather than assumed smaller.
5. **Avoid repeated input scan.** `line()` already returns the input length; `apply_human()` now receives that length rather than scanning the same token again.
6. **Smaller presentation/input state.** The redundant `SHOGI` banner was removed and the input/move arrays were reduced from 8 to 6 bytes. The legal input grammar needs at most five visible bytes plus the terminating NUL. Tests were expanded for out-of-range coordinates, malformed drop tokens and overlong input.
7. **ELF BSS initialization.** The terminal's `static Position game` starts in the ELF BSS and is already zero-filled by the loader. The optional `MINI_SHOGI_STATIC_ZERO_POSITION` terminal-only profile skips the duplicate board/hand clearing in `position_start()`. It is enabled only for Linux ELF builds; normal library/reference builds and DOS COM builds retain the full clearing loops because they do not use the same BSS guarantee.
8. **Entry-point cleanup.** The x86-64 and i386 `_start` routines no longer clear the frame pointer or realign the initial stack. The kernel-provided entry stack is already ABI-aligned; `-fomit-frame-pointer` and the freestanding/no-unwind build do not require the frame-pointer clear. Both entry-point changes are pending the exact terminal execution tests.

### COM and self-extractor status

- The game COM file is produced by IA-16 GCC in the DOS tiny model (raw COM output, under 64 KiB). The current release candidate has not passed DOSBox execution yet.
- A minimal standalone DOS COM smoke test was added to isolate DOSBox/COM startup and DOS file API behavior from the Shogi implementation. The test harness now captures output through DOS file APIs rather than relying on UNIX shell redirection.
- UPX rejected the original one-PT_LOAD minimal ELF because its packer requires at least two program headers. Separate UPX-compatible ELF linker scripts now add a non-executable GNU stack program header while retaining the compact load image. The CI job compares x86-64 normal/trusted profiles and i386 baseline/3,692-byte profiles, then tests each packed executable after decompression.
- DOS COM UPX compression uses the 8086-compatible stub option. It is only a candidate if both packer integrity and DOSBox behavior tests pass and the packed COM is smaller than the raw COM.

### Current verification state

The newest source includes the duplicate-reply-copy, shared-candidate-buffer, dry-run mate check, REP string routine and BSS-zero experiments as opt-in matrix candidates. These have not yet been accepted as smaller. The latest push's GitHub Actions jobs are still queued; therefore no new size is claimed from these pending changes. The known 3,692-byte i386 result remains the last completed architecture-specific measurement, not a claim about the newest source snapshot.

Acceptance remains strict: build the complete game; strip and remove only non-loadable metadata; record architecture, compiler, executable format, exact bytes and SHA-256; run the expanded interaction tests (invalid move, unavailable promotion, invalid/out-of-range drop, overlong token, legal move and CPU reply); and only then update the selected release size.


### Follow-on experiments after the above entry

- Removed the terminal's extra scan of the input string: `line()` returns the count already, and `apply_human()` now receives it directly.
- The terminal test stream now includes out-of-range files/ranks, invalid drop coordinates, and overlong commands. It still requires a legal move and a CPU reply after the rejected inputs.
- The tiny terminal banner was removed and two input arrays reduced to six bytes; this accommodates the longest valid promoted move (five visible characters plus NUL).
- The first-move glyph lookup has an opt-in unchecked table-access variant. It relies on the piece-code invariant (EMPTY=0 and all valid codes 0..14); it remains a matrix candidate until the full test passes.
- Initial setup no longer writes empty squares repeatedly. Normal builds clear the position first; ELF terminal builds may rely on the BSS zero fill. The standard back-rank array is symmetric, so the top and bottom rows now share the same lookup order. The two rook/bishop pairs are placed explicitly rather than reading two mostly-zero hand-rank tables. Reference rule tests must confirm the exact initial position.
- In `position_apply_drop_if_king_safe()`, the trusted-terminal profile can omit a second drop coordinate/kind range test after the terminal parser or generator has already validated the drop. The normal public/reference path retains the full check.
- Startup exit paths use push/pop immediates for Linux exit syscall numbers and omit unreachable `hlt` instructions. Exact ELF execution tests are still required.
- Added workflow-level concurrency cancellation so new commits supersede stale queued Shogi experiments instead of building every intermediate snapshot.
- Further candidates are now in the x86-64, GCC i386, and Clang i386 matrices: union board/drop buffers, direct transactional move application, non-committing mate checks, REP MOVSB/STOSB memory helpers, and unchecked glyph lookup. Their sizes and pass/fail status remain pending.


### Separate board-move and drop capacities

The terminal previously allocated 523 entries for both `Move[]` and `Drop[]` buffers. They have different proven upper bounds:

- **Board pseudo-legal moves: 308.** Count every physical piece in a standard set, including both colors, at the largest movement envelope for its piece class: 18 pawns × 6, 4 lances × 8, 4 knights × 6, 4 silvers × 6, 4 golds × 6, 2 bishops × 20, 2 rooks × 20, and 2 kings × 8. This gives 308. Promoted minors are bounded as gold movers; horses and dragons are bounded by the corresponding slider reach plus their four added one-step moves.
- **Drop candidates: 523.** The previous proven maximum remains 72 pawn + 72 lance + 63 knight + 79 silver + 79 gold + 79 bishop + 79 rook = 523.

Added `SHOGI_MAX_BOARD_MOVES` and `SHOGI_MAX_DROP_MOVES` so each buffer and generator call uses its own bound. Their defaults inherit `SHOGI_MAX_MOVES`, preserving the public/reference build's existing capacity. The compact terminal builds explicitly select 308/523. The 523-capacity rules test for drop generation remains unchanged; terminal interaction and full reference rule tests must pass before the smaller board buffer is considered verified.

The terminal arrays change from 523 to 308 Move entries while Drop arrays remain 523 entries. With packed 2-byte Move values, this reduces the CPU reply candidate Move buffer by 430 bytes and the human-input Move buffer by another 430 bytes at runtime; the executable-file effect is to be measured rather than assumed.


## 2026-12-27 — Verified 3,920-byte x86-64 and 3,440-byte i386 candidates

The latest executable build and matrix were both tested against the expanded terminal interaction suite.

- x86-64 normal release: **3,920 bytes**, SHA-256 `d6b4b9ccbb7a936ecc87ad7dcb46eb82710b761b780b5f867f49ea64d109d130`. Job `161032386172` passed both build and terminal tests.
- i386 release before the glyph-only follow-up: **3,464 bytes**, SHA-256 `c3f5f28330e76fbc3eb3c8b00be383ea16ae5414f267005bd6add07372baf320`. Job `161032384548` passed the complete executable test.
- i386 matrix best: **3,440 bytes**, SHA-256 `c11ee38ed5b3c530904f160e692b416c34444f453d84f5a263d94583876edda5`, profile `gcc-i386-direct-union-fast-glyph`. It combines transactional direct reply application, union reuse for move/drop arrays and the faster glyph conversion; the matrix ran terminal tests on this exact candidate. The release script is now being updated to reproduce this profile exactly.
- x86-64 matrix best in the latest full comparison was **3,936 bytes**, profile `gcc-shared-search-direct-union-fast-glyph`; this is larger than the already-built 3,920-byte release and is not selected. A BSS-resident shared workspace was also larger (3,984 bytes) and is rejected.
- The IA-16 COM smoke test is now passing (the assembly entry and DOS file API work), and the full COM game generates a 4,685-byte raw COM. However, the complete game still aborts in DOSBox with `Illegal GRP4 Call 2` before producing test output. The COM is therefore not a verified playable build. A new C-only COM smoke test is being added to isolate the IA-16 C function-call/data-segment convention from the game logic.
- UPX 4.2.4 rejects the approximately 3.8–4.0 kB minimal ELF images with `CantPackException: file is too small`. This is a measured negative result, not a successful compressed executable. The CI workflow now treats UPX declining to pack a file as a documented result rather than failing the unrelated ELF build tests.

No new Guinness or record claim is made. Candidate sizes are accepted only for complete game files that pass execution tests.

## 2026-12-27 — Exact release profiles confirmed at 3,920 / 3,440 bytes

The follow-up release builds reproduced the tested matrix candidate on both Linux architectures.

- Linux x86-64: **3,920 bytes**, SHA-256 `d6b4b9ccbb7a936ecc87ad7dcb46eb82710b761b780b5f867f49ea64d109d130`. The exact post-strip executable passed the expanded terminal interaction tests in job `161034531712` (run `52080093762`).
- Linux i386: **3,440 bytes**, SHA-256 `c11ee38ed5b3c530904f160e692b416c34444f453d84f5a263d94583876edda5`. The exact build used the `gcc-i386-direct-union-fast-glyph` profile and passed the terminal test in job `161034531459` (run `52080093811`).
- The i386 profile saves 480 bytes (12.24%) relative to the x86-64 file. These are separate architecture/ABI results, not interchangeable build artifacts.
- In the same x86-64 matrix, fast-glyph plus direct-apply/union was 3,936 bytes, so it was rejected in favor of the actual 3,920-byte Makefile release. The static BSS scratch alternative was 3,984 bytes and was also rejected.
- The IA-16 assembly-only COM smoke test and a standalone C-call/data-segment COM smoke test both passed. The full Shogi COM remains unverified: DOSBox reports `Illegal GRP4 Call 2` before the game can create its output transcript. A further engine-only COM smoke test now checks `position_start`, pseudo-legal generation and one legal move application.
- DOSBox 0.74's error text maps to execution of the invalid 8086 `FE /2` group-4 encoding (the emulator only accepts group-4 `/0`, `/1` and its internal `/7` callback). This means the game is reaching an invalid opcode or executing misaligned/corrupted code; the engine-only test and saved COM artifacts are intended to localize where. The build is not labelled playable yet.
- UPX 4.2.4 refused all four small Linux ELF candidates with `CantPackException: file is too small`. This is a negative result; no compressed result is counted.

Release acceptance still requires a complete executable, a reproducible exact file size and hash, and the identical interaction test on its declared target.

## 2026-12-27 — i386 4-byte stack-boundary refinement: 3,436 bytes

The GCC i386 size matrix tested the already-selected direct-reply/shared-buffer/fast-glyph profile with a 4-byte incoming and preferred stack boundary. This exact candidate passed the complete terminal interaction suite.

- i386 Linux ELF: **3,436 bytes**, SHA-256 `35953e569350523fcecde7494c3008b49c9a2512d413060bda990ec092c1fabd`.
- Profile: `-march=i386 -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2`, plus the verified direct-reply/shared-buffer/fast-glyph options.
- `-mregparm=3` alone produced no further change; combined with the 4-byte stack boundary it emitted the same 3,436-byte file.
- Code alignment and GNU ld relax / `-O1` did not reduce the file. Disabling top-level reorder or switch conversion increased size.
- This profile is an internal freestanding executable ABI; all C translation units are built with the same stack-boundary flags, and the assembly entry calls the C entry with a kernel-provided stack that satisfies 4-byte alignment. The exact release executable must pass the full test again before the updated size becomes final.


## 2026-12-27 — Final verified cross-format sizes and DOSBox parity

### Smallest accepted playable artifacts in this engineering study

| Target | Executable | Bytes | SHA-256 | CI evidence |
|---|---|---:|---|---|
| Linux i386 | stripped freestanding ELF | **3,436** | `35953e569350523fcecde7494c3008b49c9a2512d413060bda990ec092c1fabd` | [run 52082279268](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52082279268), exact release build/test passed |
| Linux x86-64 | stripped freestanding ELF | **3,920** | `d6b4b9ccbb7a936ecc87ad7dcb46eb82710b761b780b5f867f49ea64d109d130` | [run 52081971902](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52081971902), terminal and size matrix passed |
| DOS 8086 | raw tiny-model COM | **4,685** | `561a8c18d6a7c1505e0936c751b9b10b4a5b1ee0ca8dcf6c35abaf9bd0daad8e` | [run 52081971937](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52081971937), three DOSBox parity cases passed |
| DOS 8086 | UPX 3.96 self-extracting COM | **3,642** | `7678c9f346803d85535b2441581e3353172652e7c138ec497a44cbc4abe7c6c1` | [run 52081971914](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52081971914), UPX integrity and three DOSBox parity cases passed |

The i386 release uses `-mpreferred-stack-boundary=2 -mincoming-stack-boundary=2` (4-byte stack alignment) in this freestanding internal ABI. The exact i386 release script reproduced the 3,436-byte image, passed `nm -u`, and passed the full terminal test. The i386 size matrix independently selected the same hash. `-mregparm=3` added no further reduction; the stack-boundary change was the four-byte saving.

The DOS test harness compares complete output against the native host executable for malformed and legal input cases, a CPU reply, and immediate quit. The raw and UPX-packed COM variants both produced exact parity. The UPX-packed DOS file is a real runnable self-extracting COM, not an archive size.

UPX 4.2.4 refuses the small Linux ELF images with `CantPackException: file is too small`. The Linux comparison workflow now records that result without failing the raw executable build and test. This does not affect the successful DOS UPX result.

No official Guinness title or measurement rules have been approved. These are reproducible engineering measurements, not a claim that any record has been broken.

## 2026-12-27 — i386 callee-pop ABI refinement: 3,400 bytes

The i386 size matrix found a smaller internal C calling convention. GCC's `-mrtd` makes fixed-argument functions clean their own stack arguments on return. Combined with the 4-byte stack boundary, this removes another 36 bytes from the already verified 3,436-byte image.

- Linux i386 release: **3,400 bytes**, SHA-256 `8fbef0dc52d35605251c6744d9cf4dfdd6b482d049105ac2e1595814db8bab1c`.
- Exact release build in [Actions run 52083097158](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52083097158): ELF32 metadata trimmed 3,584 -> 3,400 bytes; no undefined symbols; full compact terminal tests passed.
- Matrix profile `gcc-i386-direct-union-fast-glyph-rtd-stack4` selected the identical 3,400-byte hash and passed the same test.
- `-mrtd` without the 4-byte stack boundary measured 3,404 bytes. `-mrtd` plus `-mregparm=1` or `2`, or `-maccumulate-outgoing-args`, also measured 3,404 bytes. The combined stack4 + `-mrtd` profile is the smallest.
- Removing jump tables from the 3,404-byte `-mrtd` profile increased it to 3,432 bytes. Disabling switch conversion or changing the remaining GCC pass settings increased size. `-mfastcall` is not recognized by the installed GCC and was excluded.
- All C translation units use the same `-mrtd` and stack-boundary flags. The assembly entry calls the zero-argument C entry point; the resulting self-contained image passed the complete game interaction test.

The current verified size ranking is Linux i386 **3,400 B**, Linux x86-64 **3,920 B**, DOS UPX COM **3,642 B**, and raw DOS COM **4,685 B**. The DOS compressed image remains larger than the i386 ELF.

No official Guinness title or measurement rules have been approved. These are reproducible engineering measurements, not a record claim.
