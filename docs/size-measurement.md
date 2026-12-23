# Executable size measurement

## Purpose

The goal is to minimize the final executable without changing the standard-Shogi behavior being tested. Correctness and the supported rule scope take priority over byte reduction. The primary measurement is the exact length of the executable file on its target platform; Linux ELF and macOS Mach-O results are reported separately.

This is an engineering benchmark, not a Guinness World Records measurement or approved record attempt.

## Reproduce the measurement

From the repository root:

```sh
make test
make size
```

The size script is `bench/measure-size.sh`. Set `OUT_DIR` to keep binaries and the report:

```sh
OUT_DIR=/tmp/mini-shogi-size make size
```

The script reports:
- OS and CPU architecture;
- compiler name and version;
- each tested optimization profile;
- unstripped and stripped executable byte counts;
- executable format and SHA-256;
- dynamic system-library dependencies;
- the smallest tested stripped candidate.

Each candidate is built from the same five C source files with `-std=c11 -DNDEBUG -DMINI_SHOGI_TINY`. The `MINI_SHOGI_TINY` define removes only the terminal diagnostics `board`, `result`, and `declare`; the USI-facing engine path and game-rule code remain. Compiler profiles are tested with the release protocol smoke test before their sizes are reported.

Linux uses ELF section garbage collection (`-Wl,--gc-sections`) and `strip --strip-all`. macOS uses the Mach-O dead-strip linker option (`-Wl,-dead_strip`) and `strip -S -x`. Compiler optimization levels differ by toolchain: GNU builds test `-Os`; Clang builds test both `-Os` and `-Oz`, with LTO variants where supported. The report lists dependencies separately; their bytes are not added to the executable file length.

GitHub Actions runs the full test suite before the size measurement on both `ubuntu-latest` and `macos-latest`, then uploads the report and candidate binaries as workflow artifacts.

## First measured baseline

GitHub Actions run #176 completed successfully on 2026-12-23. The full test suite, history tests, rule tests, USI protocol tests, size-profile smoke tests, and Linux sanitizer job passed.

| Target | Compiler | Smallest tested profile | Stripped executable |
|---|---|---|---:|
| Linux x86-64 | GCC 15.2.0 | `-Os` + function/data sections + linker GC | 22,648 bytes |
| macOS arm64 | Apple Clang 21.0.0 | `-Oz -flto` + function/data sections + dead strip | 34,408 bytes |

Other tested sizes in that run:

| Target | Profile | Unstripped | Stripped |
|---|---|---:|---:|
| Linux x86-64 | `-O2` | 30,520 | 26,752 |
| Linux x86-64 | `-Os` | 26,368 | 22,648 |
| Linux x86-64 | `-Os -flto` | 25,872 | 22,648 |
| macOS arm64 | `-O2` | 36,096 | 35,640 |
| macOS arm64 | `-Os` | 36,128 | 35,368 |
| macOS arm64 | `-Oz` | 36,800 | 35,384 |
| macOS arm64 | `-Oz -flto` | 35,952 | 34,408 |

These are separate OS/compiler/ABI results and must not be treated as directly comparable cross-platform measurements. They are also not a universal minimum: they describe only the tested compilers, options, source revision, and runner environments. New profiles are being evaluated; later reports supersede this baseline.

## Follow-up measurement with additional compiler profiles

GitHub Actions run #177 completed successfully on 2026-12-23. The benchmark script also recorded executable format, SHA-256, and dynamic dependencies, and tested additional hidden-visibility/constant-merging profiles.

| Target | Compiler | Smallest tested profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64, Ubuntu 26.04.1 LTS | GCC 15.2.0 | `-Os -flto` + function/data sections + hidden visibility + constant merging + `--build-id=none` | 22,568 bytes | `2efa77d55230bbf705fb720cd0e333635f424a87f37b18940dc5391b38d21ed3` |
| macOS arm64 | Apple Clang 21.0.0 | `-Os` + function/data sections + `-fno-ident` + hidden visibility + constant merging + dead strip | 34,384 bytes | `8f7f2646cc92e823615d228994a4bdf55a373c289a59a8c889d5da79b58fb641` |

The additional macOS profile reduced the earlier macOS result by 24 bytes (34,408 to 34,384). A later Linux profile disabled the ELF Build ID and combined LTO with the existing section-garbage-collection settings, reducing the stripped binary by a further 80 bytes, from 22,648 to 22,568. The first-run tables above are retained as historical results, while this latest table is the current full-SFEN-scope baseline.

The candidates are dynamically linked to the platform's standard runtime: Linux reports `libc.so.6`; macOS reports `/usr/lib/libSystem.B.dylib`. The byte counts do not include those OS-provided libraries. This dependency must remain explicit in any eventual record submission and measurement definition.

## Standard-start-only experiment (reduced input scope)

GitHub Actions run #210 completed successfully on 2026-12-23. In addition to the full-SFEN-scope candidate, the CI built and tested an experimental profile with `MINI_SHOGI_STARTPOS_ONLY`. This removes arbitrary SFEN loading from the executable but retains standard initial-position setup, USI move-list replay, legal move generation, and legal move output. It is therefore a candidate for a program whose game always begins from the standard initial position, not a fully general USI position loader.

| Target | Compiler | Profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64 | GCC 15.2.0 | `StartposOnly-Os` + section GC + hidden visibility + constant merging + ELF Build ID disabled | 18,472 bytes | `0fe1d89966ef9fbefdf6a5ea003c1ca1ee209e92ae74751696363285b6111675` |
| macOS arm64 | Apple Clang 21.0.0 | `StartposOnly-Oz` + section GC + hidden visibility + constant merging + Mach-O dead strip | 34,224 bytes | `c5a1b7f07d66ab7fd25657da385aa8f6af043e91bdd0a5a157cc231b418a459f` |

The reduced-scope profile was tested both before and after stripping. Its test transcript starts from the normal Shogi setup, replays legal moves, requests legal replies, and verifies the USI response format. Run #210 also passed the full reference-engine tests on macOS and Ubuntu and the Linux ASan/UBSan job.

The 18,472-byte Linux candidate is 4,096 bytes smaller than the 22,568-byte full-SFEN-scope candidate. On macOS, removing SFEN loading saves 160 bytes (34,384 to 34,224). These are separate ABI and compiler measurements; the Linux and macOS values are not directly comparable. The reduced-scope executable must always be described with the limitation that arbitrary SFEN input is unsupported.

## Current measurements and packed-Move verification (run #250)

GitHub Actions run #230 completed successfully on 2026-12-23 with seven passing jobs: macOS and Ubuntu build/tests, macOS and Ubuntu size reports, macOS and Ubuntu compact-buffer tests, and Linux AddressSanitizer/UndefinedBehaviorSanitizer.

### Full-SFEN reference build

| Target | Compiler | Smallest tested profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64, Ubuntu 26.04.1 LTS | GCC 15.2.0 | `-Os -flto`, no stack protector, no PLT, section GC, hidden symbols, merged constants, ELF Build ID disabled, GNU hash, non-PIE | 18,192 bytes | `5402be40c73fd29174ef52ac2b51edcc93fafa4783c42cf8bfacbca97dc16239` |
| macOS arm64 | Apple Clang 21.0.0 | `-Oz -flto`, no stack protector, section GC, hidden symbols, merged constants, Mach-O dead strip | 34,272 bytes | `4ab3a2c1879ab2fe5a84a606eb1fb7ccc9c41bae84bb4313b987d11df8eb122d` |

The full-SFEN build retains SFEN loading, move-number state, history replay, fourfold-repetition/perpetual-check classification, and the complete currently implemented legal-move checks. It is still a first-legal-action baseline rather than a search engine, and it is not a complete tournament arbiter.

### Reduced-feature standard-start player

This profile is explicitly separate from the full-SFEN build. It:
- starts only from the standard initial position;
- replays USI move lists to reconstruct the current board;
- keeps the legal movement, promotion, capture, drop, self-check, nifu, dead-rank, and uchifuzume checks;
- omits arbitrary SFEN input, stored repetition history, and the SFEN move counter;
- expects the GUI to manage repetition and game-end adjudication.

| Target | Compiler | Profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64 | GCC 15.2.0 | `StartposPlayNoCount-ELF-Min` with two-byte `Move` | 18,192 bytes | `3d14e8d30337274c8ce2923cc0797ae1cd4fefd7a96035c0b03bb9670dd6f042` |
| macOS arm64 | Apple Clang 21.0.0 | `StartposPlayNoCount-Oz-LTO` with two-byte `Move` | 34,000 bytes | `e01c4862f8f8138a274513628e38b78394ec60593e96f37d7ab47f6dbbcbe9ee` |

The Linux reduced-feature build has the same measured file length as the full-SFEN build. The macOS reduced-feature build is 272 bytes smaller than the full-SFEN build. These values are platform-specific and are not directly comparable across Linux and macOS.

### Compact move/drop buffers

The standard-start reduced-feature build sets `SHOGI_MAX_MOVES=523` instead of the default 2,048. The conservative board-move upper bound for a side that has captured and can drop all non-king pieces is 292: 30 minor pieces (18 pawns, 4 lances, 4 knights, 4 silvers) × at most 6 gold-like moves each, 4 golds × 6, two bishop/horse pieces × 20, two rook/dragon pieces × 20, and one king × 8. This bound deliberately assumes one side can own all 38 non-king pieces and ignores blockers.

The exact pseudo-legal drop-candidate upper bound is 523. Place both kings on Black's dead-rank row: there are 72 legal pawn-drop squares, 72 lance-drop squares, 63 knight-drop squares, and 79 each for silver, gold, bishop, and rook, totaling 72 + 72 + 63 + 4 × 79 = 523. The test fixture constructs this arrangement and verifies exactly 523 generated candidates. Both bounds fit the 523-entry arrays.

The full unit, history, rule, and USI protocol suites are tested with `SHOGI_MAX_MOVES=523` on Ubuntu and macOS. At 523 entries, the candidate arrays in `first_legal_action` require 2,615 bytes with the default 3-byte `Move` plus 2-byte `Drop` layout, instead of 10,240 bytes at the general default of 2,048 entries, a 7,625-byte reduction. This is a stack-memory optimization; it did **not** reduce the measured executable file length in Run #230.

A separate `MINI_SHOGI_PACKED_MOVE` representation stores `Move` in exactly 2 bytes (7-bit source, 7-bit destination, 2-bit promotion flag), verified by a compile-time size assertion on both CI platforms. With packed moves, the two arrays use 2,092 bytes at 523 entries, saving 8,148 bytes compared with the general 2,048-entry, 3-byte `Move` layout. The default general build retains its original 3-byte `Move` and 2,048-entry capacity.

### Packed Move representation

The compile-time option `MINI_SHOGI_PACKED_MOVE` replaces the default three-byte `Move` structure with a two-byte C bit-field structure: 7 bits for `from`, 7 bits for `to`, and 2 bits for `promote`. `_Static_assert(sizeof(Move) == 2)` prevents the profile from silently building with a larger representation. The fields are internal data, not a serialized file format; the build verifies the target compiler's layout.

GitHub Actions Run #250 tested the packed representation on macOS and Ubuntu with the full unit, history, rule, and USI protocol suites, plus the 523-entry compact-buffer suite and Linux ASan/UBSan. All nine jobs passed. The packed executable hashes from that run are included below.

| Scope | Target | Default Move layout | Packed Move layout | Packed SHA-256 | Result |
|---|---|---:|---:|---|---|
| Full SFEN | Linux x86-64 | 18,192 bytes | 18,192 bytes | `4c8ecf9d6c742dc4c3124a441c97092994399c9362b620bb2c5890fe12434bbd` | no executable-size change |
| Full SFEN | macOS arm64 | 34,272 bytes | 34,280 bytes | `56f2c1868493eedecb7299b79bea9fcd338995998fd95782a35300a990233771` | packed build is 8 bytes larger |
| Startpos / no history / no move counter | Linux x86-64 | 18,192 bytes | 18,192 bytes | `3d14e8d30337274c8ce2923cc0797ae1cd4fefd7a96035c0b03bb9670dd6f042` | no executable-size change |
| Startpos / no history / no move counter | macOS arm64 | 34,000 bytes | 34,000 bytes | `e01c4862f8f8138a274513628e38b78394ec60593e96f37d7ab47f6dbbcbe9ee` | no executable-size change |

The packed representation is retained as a memory-layout experiment, not adopted as the smaller executable profile. It reduces the move/drop candidate arrays by 523 bytes in the 523-entry player profile (and by 2,048 bytes at the general 2,048-entry capacity), but it did not improve stripped executable length in this run.

### Additional compiler experiments

Run #225 tested `-fno-jump-tables` and `-fomit-frame-pointer`. Neither changed the full-build stripped size on the tested runners. A reduced-feature macOS LTO profile measured 34,000 bytes, 16 bytes smaller than the earlier non-LTO no-stack-protector profile at 34,016 bytes. Linux remained at 18,192 bytes across those flag variations.

All executable sizes are file lengths after the platform-specific strip operation. Dynamic runtime libraries are not included: Linux candidates depend on `libc.so.6` and the ELF interpreter; macOS candidates depend on `/usr/lib/libSystem.B.dylib`.

## Freestanding Linux standard-start candidate (Run #262)

A separate Linux x86-64 candidate was built without the C standard library or a dynamic loader. It uses a small `_start` entry point and direct Linux `read`/`write` syscalls for the USI text protocol. The move legality and board implementation are reused from the existing C engine.

| Target | Compiler | Scope/profile | Unstripped executable | Stripped executable | SHA-256 |
|---|---|---|---:|---:|---|
| Linux x86-64, Ubuntu 26.04.1 LTS | GCC 15.2.0 | `-Os -flto -ffreestanding -nostdlib -static`, standard-start only, no SFEN/history/move counter, packed Move, 523-entry buffers | 15,128 bytes | **13,416 bytes** | `68ed9c7f89b3cbd17c8b8558b80455b8445ed8fa01875aafc37d76c862bbb923` |

The artifact is a statically linked ELF executable with no dynamic dependencies. The CI check `nm -u` reports no undefined symbols. The stripped and unstripped binaries both passed `tests/freestanding_test.sh`, which checks:
- USI identification and readiness responses;
- replay of a standard-start move list;
- two legal `bestmove` responses, including after `usinewgame`;
- rejection of arbitrary SFEN input;
- `bestmove resign` after an invalid position.

Run #262 passed all nine GitHub Actions jobs: Ubuntu and macOS full build/test, Ubuntu and macOS compact-buffer test, Ubuntu and macOS packed-Move test, Ubuntu and macOS size-report, and Linux ASan/UBSan. The freestanding build is an extra profile inside the Ubuntu size-report job.

The 13,416-byte result is 4,776 bytes (about 26.3%) smaller than the 18,192-byte dynamically linked full-SFEN Linux executable measured by this repository. This is a reduced-scope executable, not a like-for-like replacement: it is Linux x86-64-specific, starts only from the standard initial position, does not load arbitrary SFEN, stores no repetition history, and has no SFEN move counter or entering-king/impasse logic. It relies on its GUI to manage repetition and game-end adjudication. It uses Linux kernel syscalls directly and is not portable to macOS without a separate system-call implementation.

This is currently the smallest verified executable in the repository. It is still a first-legal-action player, not a search engine, and its USI implementation is limited. Its byte count is an engineering measurement and has not been approved by Guinness World Records.

## Relative direction-table optimization (Run #282)

Run #282 passed all nine jobs on 2026-12-23. The Linux freestanding build also tested an optional `MINI_SHOGI_RELATIVE_DIRECTIONS` move-generation path inspired by the compact direction-table approach used in small assembly chess programs.

The experiment stores one Gold direction table and one Silver direction table, then mirrors the row component using the moving side's forward direction instead of storing separate Black and White tables.

| Target | Profile | Unstripped | Stripped | SHA-256 |
|---|---|---:|---:|---|
| Linux x86-64 | `Freestanding-Linux-Oz-Min` baseline | 14,896 bytes | 13,056 bytes | `085a9977c577b027acffa8e07d496fccc46a39a96433c69b88e73b3100897b55` |
| Linux x86-64 | `Freestanding-Linux-Oz-Min-RelativeDirs` | 14,776 bytes | **13,024 bytes** | `e85814be7dd65af4bf6775f38847453ec1c6c4f93fbc2a5e87395710bf361534` |

The direction-table version is 32 bytes smaller than the previous freestanding baseline. The unstripped executable is 120 bytes smaller. Both variants are built from the same source files and compile-time scope; both unstripped and stripped outputs are checked by `tests/freestanding_test.sh`. Run #282 also passed the full macOS/Ubuntu test suites, compact-buffer tests, packed-Move tests, and Linux ASan/UBSan job.

This is a small but genuine reduction with no declared rule-scope loss. The optimization is retained in the measured freestanding profile. The benchmark now reports the smallest freestanding profile separately from the smallest dynamically linked profile so the two categories cannot be confused.

## Shogi mailbox/sentinel board experiment (Run #294)

Run #294 completed successfully on 2026-12-23 with all 13 GitHub Actions jobs passing. This included the normal Ubuntu/macOS test suites, the dedicated mailbox-board test suite on both platforms, relative-direction tests, compact-buffer tests, packed-Move tests, both size-report jobs, and Linux ASan/UBSan.

The experimental `MINI_SHOGI_MAILBOX` path adapts the sentinel-board technique used by compact chess programs to a 9×9 Shogi board. It creates an 11-column mailbox with two guard rows above and below the nine playable rows (143 cells total). Playable squares are copied into the padded board; all other cells contain an off-board sentinel. Step moves and sliding moves stop or reject when they reach the sentinel. The interface still emits the original 0–80 Shogi square indices, so the rest of the legality engine does not need a different position format.

| Target | Profile | Unstripped | Stripped | SHA-256 |
|---|---|---:|---:|---|
| Linux x86-64, GCC 15.2.0 | `Freestanding-Linux-Oz-Min` baseline | 14,896 bytes | 13,056 bytes | `085a9977c577b027acffa8e07d496fccc46a39a96433c69b88e73b3100897b55` |
| Linux x86-64, GCC 15.2.0 | `Freestanding-Linux-Oz-Min-RelativeDirs` | 14,776 bytes | 13,024 bytes | `140ccfdc06b5ae0b181e8e8bf30cece454e9516e0c89fec052b09d81a7932efc` |
| Linux x86-64, GCC 15.2.0 | `Freestanding-Linux-Oz-Min-Mailbox` | 14,816 bytes | **13,000 bytes** | `3cc88db9df5e40d0770e60b6fcc74183bffb26a492fb3a49bab5e952669b224c` |

The mailbox candidate is 24 bytes smaller than the relative-direction candidate and 56 bytes smaller than the original 13,056-byte freestanding baseline. It preserves the same declared freestanding feature scope: standard-start move replay, legal board moves, promotion, captures, drops, self-check filtering, nifu, dead-rank restrictions, and uchifuzume. It still omits arbitrary SFEN input, in-process repetition history, move-number tracking, and entering-king/impasse adjudication.

Both the unstripped and stripped mailbox candidates passed `tests/freestanding_test.sh`. In addition, the general C test suite was compiled with `MINI_SHOGI_MAILBOX` on both Ubuntu and macOS. The CI logs report:
- seeded playout: 227 plies, 24 captures, 4 promotions, 19 drops;
- `All tests passed.`;
- `History tests passed.`;
- `Rule tests passed.`;
- `USI protocol tests passed.`.

The mailbox approach is retained as the current smallest Linux freestanding profile. The reference 81-square generator remains available as the default and as the comparison baseline. The redundant `MAILBOX + RELATIVE_DIRECTIONS` benchmark invocation was removed after it was confirmed to produce the same binary hash and size as the mailbox profile alone; the two compile-time branches are independent.

## Guinness measurement compatibility

The public Guinness World Records page for **Smallest chess computer program** displays 354 bytes (achieved 23 September 2022), but the public page does not define whether that number counts source text, assembled machine code, a complete executable image, or code plus data. The page warns that records can change and may not be published immediately.

This repository reports the stripped executable file length for named compiler, linker, operating-system, and architecture combinations. That is a reproducible engineering metric, but it has not been shown to match the Guinness measurement used for the chess title. Do not compare the MINI-SHOGI byte counts in this file directly with the displayed 354-byte result.

GWR's public measurement guidance states that an accepted proposal receives its own guidelines covering the measurement method and evidence. The record-definition proposal must therefore remain provisional until GWR confirms whether a Shogi-specific title is distinct enough from the chess-program title and defines exactly what must be counted.

## Important limitations

- The smallest candidate is still a legal-move baseline, not a strong Shogi engine.
- The USI command set is intentionally limited.
- The full tournament adjudication scope is not complete.
- Dynamic runtime libraries are dependencies and are listed by the report; the executable byte count alone does not describe the complete installed footprint.
- A Guinness title must be accepted and its evidence/measurement guidelines issued before a result can be represented as an official record attempt. The proposed Shogi title remains unapproved.

## i386 freestanding players and minimal ELF experiments (2026-12-23)

The following are additional Linux x86-64-hosted CI measurements using GCC 15.2.0. The i386 programs are actual ELF32/i386 executables that run on the x86-64 Ubuntu CI host's i386 compatibility mode. They are statically linked, have no dynamic dependencies, and report no undefined symbols.

### Like-for-like two-byte player protocol comparison

The binary-protocol player starts from the standard Shogi position, generates and applies legal moves, accepts the opponent's two-byte move/drop encoding, and returns a legal reply. One process represents one game. The GUI/referee manages clocks, repetition, resignation/agreement and tournament adjudication; this is not a full tournament arbiter. The program currently starts as Black. It retains standard move generation and legality checks, including promotions, drops, king safety, nifu, dead-rank drops, and uchifuzume.

| Target | Executable format | Profile | Unstripped | Stripped | Final no-section-header image | SHA-256 of final image |
|---|---|---|---:|---:|---:|---|
| Linux x86-64 | ELF64 | BinaryProtocol-x86_64-MinELF-Oz | 5,360 | 4,016 | 3,665 bytes | 00c3703445f9bad7ae092c077178098dd4a198d9315486239dd3a9b9395bb681 |
| Linux i386 | ELF32 | BinaryProtocol-i386-MinELF-Oz | 4,760 | 3,692 | 3,461 bytes | 0803983b5697305bef1871539a68bd5ab4d0f6689b0d3c3689dc6181443236f5 |
| Linux i386 | ELF32 | BinaryProtocol-i386-MinELF-RegABI | 4,756 | 3,688 | **3,457 bytes** | aa4e92ffb546fbdfe23076e246c4236e35137e7d26a6997c82ab120ec253fd83 |

The RegABI profile adds -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 and one-byte function/jump/label/loop alignment. Its 3,457-byte output is four bytes smaller than the first i386 minimal ELF profile. The internal C calling convention is changed consistently for the whole program; no external C runtime is linked. The custom i386 linker script creates one PT_LOAD segment. objcopy --strip-section-headers removes the section-header table after stripping, and the resulting file is executed by tests/binary_protocol_test.py.

The same protocol/profile family therefore measures 208 bytes (about 5.7%) smaller on i386 than the x86-64 build after both use one-segment linker layouts and no section-header table. This is a compiler/ABI-specific comparison, not a universal property of 32-bit code.

### Separate USI and snapshot profiles

| Target | Scope | Stripped bytes | SHA-256 |
|---|---|---:|---|
| Linux x86-64 | Freestanding USI player, standard start only, no SFEN/history/move counter | 5,272 | Existing x86-64 benchmark baseline |
| Linux i386 | Freestanding USI player, standard start only, no SFEN/history/move counter | **4,856** | f0c4fcc7dbcc031935c2e021a1ea6cd7a9c43e55b5c6f0f41c2794621a5971a9 |
| Linux x86-64 | Stateless service receiving 96-byte valid Position snapshots; trusted input; caller owns game history | 3,280 | Existing x86-64 snapshot baseline |
| Linux i386 | Same stateless 96-byte trusted-snapshot service | **3,048** | 9cfbb608677cc7bc2fb5541943c83091c5db52064d7f70dfd886652cf4d22a04 |

Do not compare the 3,048-byte snapshot service with either standalone player. It receives the complete position from its caller for each request, trusts the supplied snapshot and generated-move contract, and returns one action. It is a useful lower-bound/architecture experiment, not the proposed standalone Shogi player.

The 4,856-byte i386 USI player is a more conventional text-protocol candidate than the custom two-byte 3,457-byte player, but its feature scope remains reduced: no arbitrary SFEN input, no in-process repetition history, and no move-counter tracking. The GUI/referee must manage those omitted responsibilities.

### Build and verification details

- i386 system calls use Linux int $0x80; x86-64 uses syscall.
- The 96-byte snapshot-copy routine selects rep movsl for i386 and rep movsq for x86-64.
- src/freestanding/i386-minimal.ld and src/freestanding/x86_64-minimal.ld define one-load-segment ELF layouts for the player comparison.
- The i386 no-section-header image is accepted and executed by the Linux kernel; the protocol test runs against the ordinary stripped binary and again against the no-section-header image.
- The i386 USI, binary-player, and snapshot-player profiles are built with -ffreestanding -nostdlib -static, have no dynamic dependencies, and are checked with nm -u.
- GitHub Actions run #388 (51294957308) completed successfully and verified the i386 no-section-header profile at 3,461 bytes.
- Run #390 (51295331020) completed successfully and verified the x86-64 one-segment/no-section-header counterpart at 3,665 bytes.
- Run #391 (51295562138) completed successfully with all 19 jobs passing, including Ubuntu/macOS build and test, mailbox, compact-buffer, packed-move, relative-direction, in-place move, direct-attack, snapshot and binary-protocol tests, both size reports, and Linux ASan/UBSan. It verified the 3,457-byte i386 RegABI image.

These are reproducible CI engineering measurements, not Guinness-approved measurements. The final 3,457-byte image is a custom ELF32 executable with no section-header table; GWR must explicitly decide whether this is an eligible artifact and what its measurement rules require.

## Referee-assisted profiles and additional format/compiler comparisons (2026-12-23)

### Standalone two-byte protocol player: input-validation contracts

All three ELF32 candidates below are statically linked Linux i386 executables, have one `PT_LOAD` segment, omit the ELF section-header table, have no dynamic dependencies/undefined symbols, and are executed by the binary-protocol test after the section-header table is removed.

| Profile | Size | SHA-256 | Incoming opponent move contract |
|---|---:|---|---|
| `BinaryProtocol-i386-MinELF-RegABI` | **3,457 bytes** | `aa4e92ffb546fbdfe23076e246c4236e35137e7d26a6997c82ab120ec253fd83` | Engine independently validates incoming board moves and drops. |
| `BinaryProtocol-i386-MinELF-RegABI-TrustedOpponent` | **3,145 bytes** | `77c15afa3fa23ffc66ad26ef9244b77c5209919d826cc570d961b7723f46a03e` | External referee guarantees incoming board moves are legal; drop input is still validated by the engine. |
| `BinaryProtocol-i386-MinELF-RegABI-TrustedOpponentAndDrop` | **3,105 bytes** | `c8aa3b574a1f0227603447eccf3d23f738b6dc1da8ea9eedf9d61ea985d5e4f3` | External referee guarantees all incoming board moves and drops are legal; engine retains range checks, generates its own replies and checks its own king safety. |

The 3,105-byte build uses `MINI_SHOGI_TRUST_GENERATED_MOVES` and `MINI_SHOGI_TRUST_GENERATED_DROPS`. The referee contract must cover board ownership, piece movement geometry, path obstruction, promotion validity, hand-piece availability, empty drop squares, nifu, dead-rank restrictions, and all other incoming-move legality. The engine still generates its own legal candidate moves, applies self-check filtering, and enforces uchifuzume for its own pawn drops. It is **not** equivalent to the 3,457-byte self-validating input profile.

The dedicated trusted-referee protocol test is deliberately supplied only referee-approved board moves. It verifies the two-byte request/reply exchange and runs against the original, stripped and no-section-header binaries. It does not independently prove the referee's legality checker; that must be supplied and tested by the enclosing referee. The generic engine unit/rule suites remain separately tested.

### Architecture and code-generation controls

| Experiment | Final file size | Result |
|---|---:|---|
| i386 RegABI baseline | 3,457 bytes | Best self-validating incoming-input ELF profile. |
| i386 without shared direction tables | 3,497 bytes | 40 bytes larger. |
| i386 without mailbox board | 3,489 bytes | 32 bytes larger. |
| i386 without in-place move/drop update | 3,545 bytes | 88 bytes larger. |
| i386 no-inline-functions profile | 3,621 bytes | 164 bytes larger. |
| i386 short-enum / constant-merge profile | 3,457 bytes | No change. |
| Clang 21.1.8 i386 `-Oz` | 4,288 bytes | Larger than GCC. |
| Clang 21.1.8 i386 `-Oz -flto` | 3,696 bytes | Still 239 bytes larger than GCC RegABI. |
| GCC i386 RegABI `-O1` | 5,157 bytes | Larger. |
| GCC i386 RegABI `-O2` | 4,269 bytes | Larger. |
| GCC i386 RegABI `-Os` | 3,577 bytes | 120 bytes larger. |
| GCC i386 RegABI with switch conversion disabled | 3,565 bytes | 108 bytes larger. |
| GCC i386 RegABI with IPA constant propagation/SRA/partial inlining disabled | 3,601 bytes | 144 bytes larger. |

The no-mailbox/no-shared/no-in-place profiles were rerun after fixing the benchmark's command-line macro override ordering. The override options now occur after the default feature defines, so those comparison rows represent the intended configurations. The results support retaining the mailbox, shared direction tables, and in-place legal-move/drop paths in the GCC RegABI baseline.

### 16-bit DOS COM control

The IA-16 GCC 6.3.0 DOS COM profile at `-O1` measures **6,498 bytes**, SHA-256 `84e3ada51d700ea5eba43c9e090b8164f10f12106c1457241f3bb066a48650d1`. The exact COM file was launched under DOSBox and passed the protocol smoke tests, including two legal opponent moves and rejection of an illegal pawn drop. This is a useful proof that the 16-bit COM backend runs, but it is larger than the 3,105/3,145/3,457-byte ELF variants and is not the current minimum.

The `-O0` debug COM build also ran under DOSBox at 9,672 bytes. The experimental `-Os` COM mailbox build measured 5,188 bytes but failed the protocol test (it emitted only two zero bytes instead of the expected three replies); it is therefore excluded from the valid-size table. The `-O1` standard-board COM build is retained as the CI-tested DOS target. These measurements are format-specific and must not be compared as though COM and ELF had identical loading/runtime conditions.

### Verification chronology

- Run #394 verified the no-inline (3,621-byte) and enum/constant-merge (3,457-byte) GCC comparisons.
- Run #404/407 verified Clang i386 `-Oz` and LTO builds, with the later rerun at 4,288 and 3,696 bytes respectively.
- Run #406 verified the 9,672-byte DOS COM debug profile under DOSBox.
- Run #417 verified the 3,105-byte trusted-board-and-drop ELF profile, including the no-section-header executable test; its DOS COM `-O1` and `-Os` mailbox experiments were also measured, with only the `-O1` COM test passing.
- These are reproducible CI byte counts under the declared build scripts, not Guinness-approved measurements.


## 2026-12-23 — Compact i386 binary-protocol experiments

The newest current reference on the main optimization line is the 3,469-byte strict-input i386 minimal-ELF profile from CI run #435. The previously published 3,457-byte figure belongs to an earlier measurement and is not the current baseline.

| Profile | Transport | File size | Notes |
|---|---|---:|---|
| Strict i386 minimal ELF, stripped of section headers | Two-byte binary protocol | 3,469 bytes | PR #2 current reference |
| Strict input fast-path candidate | Two-byte binary protocol | 3,293 bytes | External board moves still explicitly validated |
| Compact start tables + zero-BSS + startup optimizations | Two-byte binary protocol | 3,229 bytes | Standard ELF, one PT_LOAD |
| Flat rank checks + fast mailbox index | Atomic two-byte framing | 3,133 bytes | Standard ELF, section headers removed |
| Overlapped ELF32 | Fragmentable two-byte stream | 3,167 bytes | Linux/i386-specific non-canonical ELF |
| Overlapped ELF32 | Single atomic two-byte read and write | **3,113 bytes** | Smallest measured strict-input candidate; transport restriction applies |

The 3,113-byte candidate uses a single PT_LOAD header at file offset 32, overlapping ELF section-table metadata. It runs on the tested Linux x86-64 host with i386 compatibility enabled, but it is not a portable or generally well-formed ELF file. Its SHA-256 is `4d2f0a9351668357c74c3e489ae46422ec31f906f03393a6f3e113304437678c`. The stream-capable 3,167-byte version has SHA-256 `26619585dc8f140572839b0b33d9d5497a733ca6f6e76389507182026854711b`.

The full-stream version is separately tested with a frame split across two writes. The atomic version assumes each two-byte frame is available in a single read and uses one write for each two-byte reply. These are distinct input/output contracts and must be reported separately. The 3,113-byte version is 356 bytes (about 10.3%) smaller than the 3,469-byte reference.

The program accepts only standard-start games through a custom two-byte binary protocol. It validates opponent board moves, generates legal replies, but does not implement arbitrary SFEN, USI, repetition/history adjudication, or strategic search. This is a constrained engineering candidate, not yet an approved Guinness record attempt. It must not be compared as though it were a full USI tournament engine.


## 2026-12-23 — Fixed drop-buffer bound and current smallest candidate

The fixed-drop-capacity candidate uses a 523-entry buffer and removes the per-candidate capacity comparison only in the tiny standard-start profile. A dedicated worst-case test creates two kings on the side-to-move's dead-rank row, enables all seven hand-piece types, verifies exactly 523 generated drops, and checks the following canary element for overwrite. The size-report job compiles and runs this test for both fixed-capacity variants.

| Strict-input profile | File size | SHA-256 |
|---|---:|---|
| Linux-specific overlapped ELF32; atomic two-byte frames; shared lance sliding; checked drop capacity | 3,075 | `48d3e2b4831338e4854a4329b682baa8ea02092333e6e08341ebc855faa9f34d` |
| Linux-specific overlapped ELF32; atomic frames; shared lance sliding; fixed 523-entry drop capacity | **3,067** | `574f3c308b539537c7dc089005494b84fb9bf109e781d60c3d30af0bb4595ab2` |
| Same plus trusted generated drops with explicit input prevalidation | 3,085 | `674347fabb69c7393dd71b03e09c95352ba79685f80e24ec25d45512fada0551` |

The explicit drop prevalidation/trusted-generated-drop change is larger and is not used in the best build. The best 3,067-byte candidate is 402 bytes (11.59%) smaller than the 3,469-byte strict-input i386 minimal-ELF reference from run #435. CI run #493 passed all 20 jobs. This remains a Linux-specific non-canonical ELF32 experiment with a single atomic two-byte read/write frame contract, not a generic stream-compatible or portable ELF executable.


## 2026-12-23 — Piece-code comparison and lookup-table measurements

The fixed-drop-capacity best was 3,067 bytes. A further lookup-table experiment produced a 3,011-byte candidate:

| Optimization | Bytes |
|---|---:|
| Fixed drop capacity + generic lance | 3,067 |
| Exact complete-piece comparisons | 3,043 |
| Capture-to-hand lookup table | 3,043 |
| Promotion-kind lookup table | 3,059 |
| Both lookup tables | 3,035 |
| Exact comparisons + both lookup tables | **3,011** |

Candidate SHA-256: `57fa2d298f829ca6714b5dc3637eca794eaf7a9e05f6f1e1ab7edc3be62642b5`. The candidate is 458 bytes (13.2%) below the current 3,469-byte PR #2 reference. Initial binary protocol tests and the full run #500 workflow (20/20 jobs) passed. A profile-specific full rules test using the lookup-table macros is being added to explicitly cover promotion, capture demotion, drops, and uchifuzume.

The 3,011-byte executable is still a constrained research artifact: Linux/i386-only non-canonical ELF32 with overlapping program-header fields, atomic two-byte frame I/O, fixed orthodox starting position, private protocol, and no repetition/history adjudication or strategic search. The 3,067-byte prior profile remains the fallback if the added rules test identifies any table mapping issue.
