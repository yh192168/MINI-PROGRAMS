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


## 2026-12-27 — Guarded trusted-move experiment

The terminal build now tests the private `MINI_SHOGI_TRUST_GENERATED_MOVES`
core profile. This profile removes the core's repeated pseudo-legal move-list
validation when applying a board move. Because terminal input is untrusted,
the human-input boundary first parses both squares and then checks that the
(from, to) pair occurs in the current side's generated pseudo-legal list.
Promotion choice, mandatory-promotion rules, captured-king rejection, and
self-check validation remain in the legal-move application path. Drops still
use the dedicated hand, nifu, dead-rank, king-safety, and pawn-drop-mate checks.

The interaction test additionally rejects an opponent-side move and a
same-square move. The size matrix compares the guarded profile with direct
attack detection and in-place rollback variants. No smaller size is claimed
until the final stripped executable has passed the same tests in CI.


## 2026-12-27 — Guarded trusted-move size result

GitHub Actions run [52047429711](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047429711)
completed both the terminal and size-matrix jobs successfully for the guarded
trusted-move experiment.

The normal Makefile terminal target produced:
- Platform: Ubuntu 26.04 x86-64;
- Compiler: GCC 15.2.0;
- Build: freestanding one-load ELF, `-Oz -flto -fno-tree-dominator-opts
  -fno-tree-tail-merge`, `MINI_SHOGI_TRUST_GENERATED_MOVES`;
- Unstripped file: 6,464 bytes;
- Stripped file before ELF metadata trimming: 4,904 bytes;
- Final stripped one-load ELF: **4,624 bytes**;
- SHA-256: `d4041d30a08caacce39191a25948c4f46cb677c5ed3dd081bae5ffc5663fba43`.

The exact final executable passed the terminal interaction tests. The same
tests passed both before and after ordinary symbol stripping. Regression
cases rejected illegal geometry (`7g7e`), an opponent-side source
(`7a7b`), and a same-square move (`7g7g`), while a legal `7g7f` still
received a computer reply. No undefined external symbols remained.

The size matrix independently produced a 4,624-byte trusted candidate
(`gcc-one-load-trusted`, SHA-256
`ff2fa517678571926529b98fffc47a9eeb133cb7e843c07f9ec254c4f7b1e686`).
It also showed that the tested direct-attack variant was larger (5,248 B)
and the in-place trusted variant was larger (4,688 B), so neither is selected.

Compared with the previously published 4,816-byte terminal baseline, the
new 4,624-byte build saves 192 bytes (3.99%). This result is an experiment
on the `shogi-trusted-move-optimization` branch; it is not yet merged into
`main`, and the latest post-sync CI runs are still pending.


## 2026-12-27 — Shared first-legal-action experiment (pending CI)

The terminal reply path and `position_has_legal_move` previously duplicated
the same search pattern: generate board candidates, test both promotion
choices with full king-safety validation, then generate and test drops. The
compact build now routes both through `position_first_legal_action`.

The helper stores board moves and drops in one union-backed candidate buffer.
It applies the selected legal action to the supplied position and optionally
returns its move/drop record. The terminal reply path now formats that returned
record instead of maintaining a second candidate-search loop. The
`position_has_legal_move` wrapper calls the same helper on a private position
copy so its query remains non-mutating.

The feature is isolated behind `MINI_SHOGI_FIRST_LEGAL_ACTION` and enabled
only in the freestanding compact build. The ordinary reference build retains
its previous implementation. This is a code-sharing experiment only; no size
reduction or correctness claim is accepted until terminal interaction tests
and the reference-rule CI complete for this revision.


## 2026-12-27 — Terminal I/O footprint reduction (pending CI)

The ASCII board renderer now emits nine piece glyphs per row instead of a
glyph plus padding space for every square. Rank labels and the file heading
remain, so the board is still coordinate-readable. The hand-display scratch
buffer was reduced from 48 to 32 bytes; seven piece types and their counts fit
within this bound. The input buffer was reduced from eight bytes to six
(USI board moves need at most five characters plus NUL), and the output move
buffer was reduced from eight bytes to six (the longest promotion notation is
five characters plus NUL).

The human parser now receives the already-known line length from the input
routine instead of rescanning the NUL-terminated string. This keeps long-line
rejection in the input routine while removing redundant length work.

A new CI job, `shared-first-legal-action-test`, runs the complete reference
test suite with `MINI_SHOGI_FIRST_LEGAL_ACTION`, mailbox move generation,
shared direction tables, packed moves, and the 523-move buffer enabled
together. It deliberately does not enable the trusted-input macro because the
reference tests exercise rejection of arbitrary caller-supplied moves. The
terminal interaction workflow separately tests the trusted-input boundary.
No new byte count is accepted until CI completes for the latest branch head.


The terminal banner and prompts were also shortened: the banner is now
`SHOGI (B:you W:CPU)`, the human prompt is `> `, computer moves use
`CPU:`, and terminal outcomes use `Mate.` / `Win.`. The README retains
the full input notation. The interaction test was updated to check the
shortened visible markers.


The shared first-legal-action helper was tightened further: it now applies
candidate moves and drops directly to its position argument. Both application
functions are transactional (they commit only after legality checks, or roll
back on rejection in the in-place profile), so failed candidates leave the
position unchanged. This removes one full `Position` copy per candidate;
the non-mutating `position_has_legal_move` wrapper still makes exactly one
private copy before calling the helper. This remains a pending size/test
experiment until CI completes.


The output routine now issues one Linux `write` syscall for each short
display chunk instead of looping to retry partial writes. Every normal output
chunk is bounded by the 32-byte hand buffer or the 11-byte board row, and
literal status messages are shorter than that. This is an explicit compact
terminal-I/O trade-off: interrupted or partial writes are not retried. The
terminal tests use both pipes and the ordinary text interface; the build is
not accepted until those tests pass on the exact stripped executable.


## 2026-12-27 — Shared syscall and parser edge-case experiment

Added an optional `MINI_SHOGI_SHARED_SYSCALL` implementation that sends
read and write through one non-inlined Linux syscall routine. The x86-64
read/write syscall number is also the corresponding file descriptor (0/1);
the i386 backend maps those descriptors to syscall numbers 3/4. This makes
the shared-call variant a fair measured alternative to the two separately
inlined syscall paths. It is added to the ELF64 size matrix, not selected by
default unless the final tested file is smaller.

The compact board heading now uses the unspaced file labels `987654321`,
matching the nine contiguous piece glyphs. The command parser now treats
only the exact one-character command `q` as quit; inputs such as `qbad`
are rejected as malformed moves rather than silently terminating the game.
The interaction test covers this edge case.


## 2026-12-27 — Direct-length string output and compact hand notation

Literal terminal messages now use compile-time string lengths rather than
runtime NUL scans. Computer move formatting returns its explicit output length
(4 for a normal move/drop, 5 for a promoted move), so the move text is written
without appending or scanning a NUL terminator. The hand display drops
inter-item spaces while retaining side, piece letters, counts and the empty
hand marker. This keeps all game information while reducing fixed output
bytes and the formatter's runtime code.

The quit command now matches only the exact single-character `q`. The
optional shared-syscall version remains a size-matrix candidate, not the
default production path.


## 2026-12-27 — Ten-column sentinel mailbox experiment (pending differential tests)

The move generator now has an optional `MINI_SHOGI_MAILBOX10` representation.
It places the nine playable files at columns 0–8 and uses column 9 as a
single sentinel shared by the right edge of one rank and the left edge of the
next. Two guard rows at the top and bottom still contain the maximum two-rank
knight jump. The mailbox shrinks from 11×13 (143 bytes initialized) to
10×13 (130 bytes initialized).

The ten-column index mapping is:
- source mailbox index: `from + from / 9 + 20`;
- destination square: `target - target / 10 - 18`;
- forward displacement: 10;
- diagonal, rook, bishop, king, and knight direction tables are adjusted to
  this width.

A size-matrix candidate and a two-platform reference-rule test job were added.
The 11-column representation remains the default until the 10-column variant
passes full differential/rule tests and produces a smaller final executable.


The 10-column mailbox candidate is compiled with the same
`MINI_SHOGI_FIRST_LEGAL_ACTION` compact-build configuration as the other ELF
size candidates. The size-matrix compilation helpers carry this feature
define once, so terminal replies and the game-over availability check use
the same shared legality path for every candidate.


The differential runner is now exposed as `make mailbox10-differential-test`.
It separately compiles the portable coordinate/rank generator and the
10-column mailbox generator with renamed public symbols, then compares sorted
board-move sets. Drop generation is shared in `position.c`; the random legal-game
walker still exercises drops through the reference drop generator and the
full rule engine. The CI test covers every piece kind on every square
for both sides, the maximal 523-drop case, and 20,000 deterministic random
boards. It does not depend on the terminal executable or on the trusted-move
compile profile.


The differential harness now also compiles the reference `position.c` against
the coordinate/rank generator and plays 16 deterministic legal games for up
to 180 plies each. At every reached position it compares the complete board-move sets from the
reference and candidate mailbox generators, then selects a random legal move
or drop using the reference rules implementation. This
covers real captures, promotion availability, check evasion, hand changes
and drop legality in reachable game states, in addition to arbitrary
deterministic boards and all piece/source-square combinations.


The maximum-drop differential case now places both kings on the moving side's
dead rank for both Black and White and asserts the reference generator emits
exactly 523 drop candidates. The size matrix also measures the ten-column
mailbox with in-place legal-move rollback and with function/jump/loop alignment
disabled, keeping both as separately tested variants rather than changing
the default without evidence.


The 10-column sentinel map now places nine playable files in columns 1–9
and uses column 0 as the single sentinel shared by adjacent row boundaries.
The top guard row supplies index 0 for the top-left knight probe, and one
extra trailing guard byte protects the symmetric bottom-right probe. The
complete compact allocation is 131 bytes (13×10 plus one trailing guard),
versus 143 bytes for the 11×13 reference mailbox.


An optional `MINI_SHOGI_MAILBOX_BULK_INIT` implementation uses explicit
compiler memory builtins: `__builtin_memset` sets the offboard sentinels and
nine fixed-length `__builtin_memcpy` calls copy the board ranks. The standard
initialization loops remain the default. The mailbox10 differential runner
now compiles the bulk-init variant, so it compares the bulk memory setup
against the independent coordinate/rank oracle over its full suite. The ELF
size matrix measures bulk initialization on both 11-column and 10-column
layouts separately.


The write-all output routine is now restored as the default so the normal
terminal game handles interrupted and partial writes correctly. The earlier
single-syscall version is retained behind `MINI_SHOGI_SINGLE_WRITE` and added
as a separate size-matrix candidate. It is only an optional size experiment;
the robust implementation remains the default unless the record contract
explicitly prioritizes the smaller output path and the partial-write behavior
is accepted.


A second direction-mirroring strategy was explored, but a later review found
that negating an entire signed mailbox delta is incorrect: it reverses both
rank and file, while White's movement is the vertical mirror only. The
experimental whole-delta-negation mode was removed and replaced with the
original correct row-only mirror (adjust the delta by two mailbox widths for
non-horizontal directions).


A fully table-driven move-generation variant is now available behind
`MINI_SHOGI_MAILBOX_TABLE`. Piece kinds map to byte offsets in one compact
direction table; each encoded byte stores a signed seven-bit mailbox delta,
with the high bit indicating a sliding ray. Pawn, lance and knight retain
their small specialized paths, while Silver, Gold, Bishop, Rook, King, Horse,
Dragon and promoted minors share a single direction-walk loop. The table mode
is being tested with the 10-column mailbox and bulk initialization against
the independent coordinate/rank oracle. It is
also added to the full C rule-test matrix on Ubuntu and macOS. The original
switch-based generator remains the default until the table version passes
and produces a smaller measured executable.


The table-driven generator now has a second, more aggressive encoding:
`MINI_SHOGI_MAILBOX_TABLE_ALL`. The direction byte's bit 7 marks a sliding
ray; bit 6 selects a dynamic forward-relative vector. That lets pawn, lance,
and knight directions share the same per-piece descriptor table and the same
walk loop as Silver, Gold, Bishop, Rook, King, Horse, Dragon and promoted
minors. The compact descriptors use a signed six-bit mailbox delta for fixed
directions, plus three dynamic codes for forward, forward-left knight, and
forward-right knight.

The independent mailbox differential runner now compiles and tests three
implementations against the same reference: the switch-based generator, the
first table-driven version, and the all-piece table-driven version. Full C
rule-test CI also builds the all-piece table implementation on both Ubuntu
and macOS. Separate one-load ELF size-matrix entries compare the all-piece
table on 11-column and 10-column mailboxes, including bulk initialization. No variant replaces the default until both the oracle
and full rule suite pass and its stripped executable is smaller.


The mailbox differential runner has been generalized to compare three
independent builds against the coordinate/rank reference: switch-based,
partially table-driven, and all-piece table-driven. Each build uses the same
10-column mailbox and bulk initialization. The
reference rule engine still selects moves for the random legal-game sequence,
so each implementation is compared on identical reachable positions.


The mailbox move emitter now performs the offboard-sentinel test, friendly-piece
block test, and move-record write in one function. The previous implementation
read the same destination cell in `mailbox_add_for_side`, called
`mailbox_add`, and read it a second time before writing. The merged helper
preserves the same return convention and capacity behavior while removing
the second function and redundant load.


The table-all regression matrix now checks both mailbox widths in the full
C rule suite. The differential oracle runs the switch-based, partially
table-driven, and all-piece table-driven generators against the independent
coordinate/rank implementation. Duplicate ELF matrix entries for the
all-piece table were removed so each configuration is built and measured once.


Added a third table encoding, `MINI_SHOGI_MAILBOX_TABLE_SIGNED`. Unlike the
all-piece dynamic-relative table, every descriptor is a precomputed signed
7-bit mailbox displacement; the top bit marks a sliding ray. Width-10 and
width-11 tables contain the exact movement deltas for both sides via the
horizontal-symmetry mirror operation. Pawn, lance, and knight now use the
same descriptor interpreter as every other piece, with no dynamic-forward
decode switch. The differential oracle and full rule suite compare both
mailbox widths, and the size matrix measures the signed table separately from
the dynamic table and the original switch generator.


The table-signed profile now excludes the switch-only local direction arrays
and helper functions at preprocessing time. This avoids unused static data
and keeps the three alternative generator bodies mutually exclusive:
switch-based, partially table-driven, and fully table-driven (dynamic-relative
or fixed signed-delta encoding).


## 2026-12-27 — Corrected side mirroring

A review of the optional whole-delta negation experiment found a correctness
error: changing Black to White reverses the rank component of a move vector,
but does **not** reverse its file component. Negating an entire diagonal
delta swaps left and right and is therefore invalid for asymmetric step
sets such as Gold and Silver. The differential test was designed to catch
this class of discrepancy. The invalid `MINI_SHOGI_MAILBOX_NEGATE_DIRS`
variant has been removed from all builds. All table and switch generators
now use the correct row-only mirror: add or subtract two mailbox widths for
non-horizontal directions, while leaving horizontal `-1/+1` unchanged.


## 2026-12-27 — Correct signed-table White knight mirroring and differential harness

The fixed signed-delta table stores knight moves as two-rank displacements.
Mirroring those for White requires adding four mailbox widths, not two; the
ordinary one-rank diagonals still require only two widths. The signed-table
path now distinguishes those cases. The 10-column and 11-column full rule
test jobs exercise both sides.

The differential harness's drop generator is defined in `position.c`, not
`movegen.c`. It now compares the common reference drop routine on both result
buffers while keeping the independent differential comparison focused on
the distinct board-move generators. This removes the invalid linker alias
that previously expected a nonexistent drop-generator symbol from
`movegen.c`.

The repository-wide `programs build` aggregate also referenced a stale
`othello-play-build` prerequisite that has no rule or phony declaration.
The existing `othello-build` target already builds the reference Othello
frontend, so the dangling prerequisite has been removed to make the aggregate
build target runnable again.


## 2026-12-27 — i386 executable size matrix and wider mailbox differential coverage

A 32-bit Linux ELF matrix now tests the same complete terminal game with the
i386 syscall/entry path. It compares the trusted reference mailbox, compact
10-column mailbox, signed and dynamic table generators, bulk initialization,
and single-write I/O. Every candidate is stripped, passed through the ELF32
metadata trimmer, and executed by the same interactive test before its byte
count and SHA-256 are recorded. CI uploads every candidate and a copy of the
smallest tested one.

The move-generator differential oracle now tests both 10×13 and 11×13 mailbox
layouts for all four implementations: switch-based, compact table, dynamic
all-piece table, and signed fixed-delta table. Each test uses the same 20,000
deterministic random boards and 16 reachable legal games, ensuring the compact
mailbox width does not hide a move-edge error.


## 2026-12-27 — Reuse piece-name table at terminal boundaries

The terminal's board renderer now indexes the fixed piece-name table directly.
Its board is only ever initialized internally and changed through validated
legal moves/drops, so invalid piece-kind glyph handling was redundant. Drop
input decoding also reuses the existing piece-name table instead of carrying
a second seven-character piece string. The hand display passes its bounded
length using the exact `unsigned` type expected by the output routine.


The x86-64 matrix also measures signed-table generation with bulk mailbox
initialization on the 11-column layout. The i386 matrix now probes the same
signed table with bulk initialization, GCC's three-register argument calling
convention, and a 4-byte stack alignment profile. These are separate candidates;
each must pass the full interactive test on the exact stripped ELF before its
size is considered.


## 2026-12-27 — In-place legal-drop rollback experiment (pending CI)

An optional `MINI_SHOGI_INPLACE_LEGAL_DROP` path applies a candidate drop
directly to the supplied position, checks the moving side's king safety and
the pawn-drop-mate rule, then rolls back exactly the changed state on any
rejection: the hand count, destination square, side-to-move and (when present)
move number. A valid drop is committed in place. The default transactional
copy path remains unchanged.

The full reference test suite already checks rollback after an illegal drop,
a drop that leaves the king in check, and an uchifuzume pawn-drop mate; it also
checks successful hand consumption, check evasion by drop, and legal checking
pawn drops. A dedicated Ubuntu/macOS CI job runs the entire suite with this
in-place profile. The ELF size matrix separately measures drop-only in-place,
move-and-drop in-place, and the signed-table/compact-mailbox combination.
No candidate is selected without the same post-strip terminal interaction test.


## 2026-12-27 — Zero-filled BSS start-position initialization

The compact terminal game stores its sole Position as a static object,
which Linux initializes to all-zero BSS before _start. The one-shot terminal
program calls position_start(&game) exactly once and never resets that
object. An optional MINI_SHOGI_ZERO_INIT_POSITION profile therefore omits
the redundant loops that clear all 81 board cells and 14 hand counters;
the board setup then writes only the initial non-empty squares. The normal
library/reference implementation keeps its full clearing behavior. This
profile is enabled only for freestanding terminal builds and is measured as
part of both x86-64 and i386 executable matrices.


The DOSMC target now obtains `size_t` and fixed-width integer types from
its own `dosmc.h` compatibility header. The shared engine's redundant
`stddef.h` includes are suppressed only for `MINI_SHOGI_DOSMC`, preventing
duplicate typedefs in the 16-bit compiler while leaving native builds
unchanged.


## 2026-12-27 — DOSMC C99 dialect flag correction

The first DOSMC build prepared OpenWatcom and its minimal library successfully,
but the C compilation failed because the WCC driver does not accept the
OWCC-style `-zastd=c99` spelling. OpenWatcom WCC uses `-za99` for its
partial C99 mode. The DOS COM build script now passes that WCC-specific
switch so the shared engine's C99 block-scope declarations are parsed. No
binary was produced by the failed run, so no DOS COM size is recorded yet.
