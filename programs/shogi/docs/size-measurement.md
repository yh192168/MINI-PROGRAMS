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

The size script is `programs/shogi/bench/measure-size.sh`. Set `OUT_DIR` to keep binaries and the report:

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


## DOS 8086 pseudo-legal-generator experiment (Run #188)

The `experiment/dos8086-start-fallthrough` branch measures a 260-byte DOS COM image for standard-position pseudo-legal board-move generation. It uses the same 11x13 mailbox and 69-case Unicorn differential test as the preceding 266-byte candidate, while replacing startup `call`/`ret` overhead with a short jump and fall-through into `generate_moves`.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, pseudo-legal board moves only, DF=0 startup contract | **260** | `c1e76b3af6799f0daaea68da742505da23daed9150c6a3785a74f2129a03cb14` |

GitHub Actions Run #188 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases. This candidate does not implement a complete playable Shogi protocol and must not be compared directly with the C11 USI candidates.


## DOS 8086 scan-counter reduction (Run #191)

The normal DOS COM build now uses the lower byte of the zeroed `CX` register to initialize the 143-cell mailbox scan. The TEST_MODE build retains full `CX` initialization because the harness does not promise register state.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, pseudo-legal board moves only, DF=0 startup contract | **259** | `37b5d19fc2126dc79a3b08471a8742312024e3625adbc5276b96545e706d126e` |

GitHub Actions Run #191 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 observable-state reduction (Run #194)

The pseudo-legal generator reads only the side-to-move byte at `state + 14`; the other 14 state bytes are not part of its input contract. The reduced candidate initializes only that observable byte and updates the independent test accordingly.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, pseudo-legal board moves only, DF=0 startup contract | **255** | `e1e6e2cc4c0b1f3eaa715d80b5f12ce0660dbcbf7dfc20421e5d91491b04a35c` |

GitHub Actions Run #194 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 fixed-Black reduction (Run #199)

The standard-start candidate begins with Black to move. The normal build therefore omits side-state initialization and uses `OR AL,AL` to classify the raw mailbox byte by sign; TEST_MODE retains the generalized side-state path for differential testing.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **249** | `c677df6872a01ecce3ae33397f10fe59164c0115ed97af3130ae49a5c6cbea5f` |

GitHub Actions Run #199 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases. An initial version failed because it removed the sign-flag-producing XOR without replacing it; the corrected version explicitly refreshes SF with `OR AL,AL`.


## DOS 8086 board-pointer reuse (Run #203)

The normal candidate reuses the `SI=board` value left by initialization when entering `generate_moves`; TEST_MODE retains explicit setup for externally supplied boards.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **246** | `045e07b131f8967385bec19d565845bb9b54cadac7ab3f6d6f8faecb9a2ec675` |

GitHub Actions Run #203 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 fixed-Black orientation reduction (Run #206)

The normal standard-start candidate generates only Black moves, so White-facing direction negation is compiled out. TEST_MODE retains the generalized orientation path for both-side differential testing.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **239** | `b29814064cfa1205e60419c1c0b6606dd2106f86fca55fe2eb4a176b4c4a8bae` |

GitHub Actions Run #206 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 sentinel-comparison reduction (Run #209)

The normal fixed-Black path treats the `0x0f` mailbox sentinel as a friendly blocker after XOR with the Black source piece, so its dedicated comparison is unnecessary. TEST_MODE retains the generalized sentinel check.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **235** | `af48b4fcf78b34a3def1b317782019ab6ca8707e31fdabff4e2aa452f61418a5` |

GitHub Actions Run #209 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 piece-offset table-tail reduction (Run #224)

The unreachable trailing zero in `piece_offsets` was removed, with all direction offsets decremented by one to preserve their addresses.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **234** | `7e742ad724d0e4a41c77e12c7c5daf8682305781297eccb994762303ad4f52e6` |

GitHub Actions Run #224 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 CL reload reduction (Run #227)

Five initialization `mov cx,9` instructions were shortened to `mov cl,9` after operations that leave CH=0.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **229** | `d79bf088649a99fb94a4c3050bf150d6bf8815464940aad202d71d3ca6ef340b` |

GitHub Actions Run #227 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 BP outer-cursor reduction (Run #236)

The scan cursor moved from SI to BP, allowing `gen_piece` to drop its SI save/restore pair.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal board moves only, DF=0 startup contract | **228** | `da79ab839fd5527d62990d47737e0e3358f009e9f93d308e19fd917375aafa42` |

GitHub Actions Run #236 passed the start-position check, generated 30 starting moves, and passed 69 independent board cases.


## DOS 8086 standard-start data-pruning candidate (Run #239)

The non-TEST_MODE image omits promoted-piece table entries and Horse/Dragon prefix data. TEST_MODE keeps the generalized 14-piece oracle and all 69 cases.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal moves for the initialized standard position; DF=0 startup contract | **214** | `093a91914c38d0ee52bffebfbd69216e560c1b8ec665284081445aa4184ea9ee` |

GitHub Actions Run #239 generated 30 starting moves and passed all 69 independent TEST_MODE board cases. The generalized TEST_MODE binary is a separate artifact and is not claimed to be 214 bytes.


## DOS 8086 shared pawn-terminator candidate (Run #242)

The standard-only build reuses the pawn direction terminator as the empty-square offset-table entry, using signed offset `-2`; TEST_MODE keeps the generalized table.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal moves for the initialized standard position; DF=0 startup contract | **213** | `5bba61399bb2b3f41ed18b48ff09bb4558f014ffcbc6cb7d9ba18091fab6421c` |

GitHub Actions Run #242 generated 30 starting moves and passed all 69 independent TEST_MODE board cases.


## DOS 8086 standard fall-through reduction (Run #245)

The standard entry label falls through to `init_position`; TEST_MODE keeps its jump to `generate_moves`. NASM's original jump to the immediately following instruction was 2 bytes, not 3.

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Standard start, Black to move, pseudo-legal moves for the initialized standard position; DF=0 startup contract | **211** | `b6c1b7bc7384248d127f72021f339fa99ce848d1f39b040af9372e4d3f955d06` |

GitHub Actions Run #245 generated 30 starting moves and passed all 69 independent TEST_MODE board cases.

## Freestanding Linux x86-64 standard-start profile (current compact playable candidate)

GitHub Actions run #51913014049 completed successfully on 2026-12-26. This profile is built separately from the hosted C-runtime candidates above. It is a static, freestanding Linux x86-64 executable using direct syscalls; it has no dynamic system-library dependencies or undefined external symbols.

| Target | Compiler | Profile | Stripped executable | SHA-256 |
|---|---|---|---:|---|
| Linux x86-64 | GCC 15.2.0 | `-Oz -flto -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -fno-tree-dominator-opts`, mailbox board and shared direction tables, `-Wl,-N` | **5,264 bytes** | `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548` |

The profile uses the standard initial position and the USI-facing legal-move replay workflow. It omits arbitrary SFEN position loading, in-process repetition/perpetual-check history, and move-number tracking. These are explicit input/state-contract reductions; the result must not be described as a full-SFEN, tournament-adjudicating Shogi engine. Its purpose is to provide a compact freestanding executable for standard-start play. The build passed `tests/freestanding_test.sh` both before and after stripping, and `nm -u` found no undefined external symbols. The benchmark tested additional compiler profiles; `-fno-tree-dominator-opts` produced the smallest 5,264-byte candidate.

The 5,264-byte result is 8 bytes below the earlier 5,272-byte freestanding candidate. It is not directly comparable to the 145-byte or 209-byte DOS COM move generators, which are pseudo-legal move-generation components rather than playable engines. It is an engineering measurement, not an official Guinness record.


## DOS 8086 reduced-rule interaction profile v52 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Human-input / computer-reply geometry prototype; 8086; exact compact input/output path; reduced rules | **324** | `8ca9a1553d94ce197750d33c9af972bd711db9bdfa2e28e412dcef60347c331b` |

v52 inlines the short coordinate parser and board-update helper rather than
paying for their call/return sequences. NASM 3.01 default and `-Ox` both
produced 324-byte, byte-identical images. GitHub Actions run
[#52284274643](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52284274643)
passed the dedicated emulator tests for legal pawn moves, computer replies,
illegal pawn movement, quit handling, edge moves, and mailbox bounds.

This is a reduced-rule geometry prototype, not standard Shogi. It does not
implement capture-to-hand, promotion, drops, nifu, dead-rank restrictions,
king safety/check evasion, pawn-drop mate, checkmate adjudication, or
repetition. Its size is not comparable as a full-game implementation to the
4,144-byte Linux human-playable terminal profile.


## DOS 8086 reduced-rule interaction profile v54 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text-only input/output and reduced-rule board-movement prototype; 8086 | **319** | `e96f848373bf7d29ce54ecc33add2919b7cb6d02741f3f59c23f4283424e25c9` |

v54 inlines the one-use move-output routine. This removes a 3-byte near
`CALL` and its 1-byte `RET`, while retaining the shared coordinate formatter.
The previous v53 removed a provably redundant carry-clear instruction after
two branches whose flags already established CF=0. NASM 3.01 default and
`-Ox` both produce byte-identical 319-byte images. GitHub Actions run
[#52285424723](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52285424723)
passed emulator interaction tests on v50, v52, v53, and v54.

This 319-byte DOS COM is a reduced-rule prototype, not standard Shogi. It
does not implement capture-to-hand, promotion, drops, nifu, dead-rank
restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication,
or repetition. It is not functionally equivalent to the 4,144-byte Linux
human-playable terminal profile.


## DOS 8086 reduced-rule interaction profile v60 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, human move input, deterministic CPU reply, reduced-rule pseudo-legal movement | **309** | `40c4ffc2cab278e1989e563416594034f5fbfa3430d8028d50d76f5117b4f1a3` |

v60 stores computer-side piece codes as bitwise complements, uses FFh as
the mailbox sentinel, and sets DH to 00h/FFh for human/computer move
generation. Direction reversal is performed by `XOR AL,DH / SUB AL,DH`:
the zero mask leaves a human direction unchanged, while the FFh mask
computes the two's-complement negation for the computer. This replaces the
six-byte conditional branch plus NEG sequence with four bytes.

The FFh sentinel and complemented piece codes are covered by the emulator
tests. Both default and `-Ox` builds pass ordinary play, invalid move,
quit, edge, king, blocked-rook, and direct-capture cases.

NASM 3.01 default and `-Ox` produce byte-identical 309-byte outputs.
GitHub Actions [run #52308108772](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52308108772)
passed exact-size checks and all general and targeted tests for both builds.

v59 is the preceding 311-byte candidate and v58 is 315 bytes. This remains
a reduced-rule game, not standard Shogi: capture-to-hand, promotion, drops,
nifu, dead-rank restrictions, king safety/check evasion, pawn-drop mate,
checkmate adjudication and repetition are not implemented.


DOS 8086 reduced-rule interaction profile v61 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, human move input capped at four characters, deterministic CPU reply, reduced-rule pseudo-legal movement | **309** | `b0758730d5924ec4323195da96e223027520d08ed52614db9fa2832831833a5e` |

v61 retains v60's 309-byte complemented-side representation and moves the
DOS AH=0Ah input buffer from `back+2` to `back+1`. The reused back-rank
byte contains 5 after board initialization, which limits the input buffer to
four typed characters plus the terminating carriage return. This keeps
overlong input inside the already-consumed back-rank data and away from the
direction table, without adding bytes to the executable.

A regression test submits an eight-character line followed by a valid move;
the first must not corrupt the direction table, and the later valid move
must still execute normally.

NASM 3.01 default and `-Ox` produce byte-identical 309-byte outputs.
GitHub Actions [run #52309684246](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52309684246)
passed exact-size checks, the general interaction suite, and the bounded-input
regression for both builds.

v60 is a preceding 309-byte candidate. v59 is 311 B and v58 is 315 B.
This remains a reduced-rule game, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.


DOS 8086 reduced-rule interaction profile v63 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **305** | `e01520d76972e31ec3ba8955542eded8673f8fd5d990738d86ed34865eaee27a` |

v63 page-aligns the mailbox at `7F00h` and initializes a 256-byte window.
The first 130 bytes are the 10x13 mailbox; the remaining 126 bytes are FFh
padding. Because the mailbox base low byte is zero, existing coordinate and
mailbox offsets remain unchanged.

The outer scan uses `INC BP / JNS .scan` to stop after BP advances from
`7FFFh` to `8000h`, eliminating the 130-step counter and per-piece CX
push/pop. This reduces v61 from 309 B to 305 B.

Runtime precondition: the DOS COM data segment must provide writable offsets
through `7FFFh` (at least 32 KiB from the PSP segment base). The full
`7F00h–7FFFh` window must be available. This is stricter than the earlier
1000h mailbox candidates and must be stated with the result. The emulator
checks that the 126 padding bytes remain FFh after play, input, blocked-rook,
and direct-capture cases.

NASM 3.01 default and `-Ox` produce byte-identical 305-byte outputs.
SHA-256: `e01520d76972e31ec3ba8955542eded8673f8fd5d990738d86ed34865eaee27a`.
GitHub Actions [run #52311985334](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52311985334)
passed exact-size checks, byte comparison, general interaction, long-input,
capture-ray, and padding-integrity tests for both builds.

v62 was rejected: although it assembled to 305 B, placing the mailbox at
`7F7Eh` shifted the low-byte coordinate offsets and caused the interaction
test to fail. v63 page-aligns the mailbox to avoid that mismatch.

This remains a reduced-rule game, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.


DOS 8086 rejected experiment v64 (2026-12-28)

| Target | Scope | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| DOS 8086 COM | Reduced-rule interaction candidate; branchless ray-count experiment | 304 | `25c86eb4224b9fcae2e71f19ad4b1277f17cfaa080aa6bb654d97beac5757f9e` | Rejected: allows an illegal 5i-to-5a king move |

The `MOV CL,1 / ADC CL,8` expression sets CL=9 when CF=0 and CL=10 when
CF=1. CF=0 denotes a one-step direction, which needs CL=1. A fixture with
only a king at 5i proves the error: v63 rejects the attempted move to 5a,
but v64 applies it. [CI run #52314455631](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52314455631)
reproduces the problem in default and `-Ox` binaries. The measured 304 B
file is not a valid result and is excluded from the accepted minimum.



DOS 8086 reduced-rule interaction profile v65 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **303** | `71e6dd7bbb693cd32c23d9ea78dd032224f432d99c91b1086d21ac63b269c756` |

v65 replaces the five-byte startup sequence `MOV BP,board / MOV DI,BP`
with the three-byte `MOV DI,board`. The four special rook/bishop board
placements are moved to after the paired pawn-rank initialization. At that
point DI equals `board+89`, allowing the original offsets 31, 37, 91, and
97 to be addressed with `[DI-58]`, `[DI-52]`, `[DI+2]`, and `[DI+8]`.
The resulting stores remain the same size; the net saving is two bytes.

The test inspects the untouched starting board, including both back ranks,
both pawn rows, and the four special rook/bishop locations. It also verifies
all 126 sentinel-padding bytes and runs the normal interaction, long-input,
blocked-rook, direct-capture, full-width rook, and signed-boundary cases.

NASM 3.01 default and `-Ox` produce byte-identical 303-byte outputs.
SHA-256: `71e6dd7bbb693cd32c23d9ea78dd032224f432d99c91b1086d21ac63b269c756`.
GitHub Actions [run #52315468999](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52315468999)
passed exact-size checks, byte comparison, and the full v65 test set for both
builds.

v65 retains the v63/v64 runtime memory requirement: the DOS COM data segment
must provide writable offsets through `7FFFh` (at least 32 KiB from the PSP
segment base), including the `7F00h–7FFFh` window. It remains a reduced-rule
game, not standard Shogi: capture-to-hand, promotion, drops, nifu, dead-rank
restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication
and repetition are not implemented.



DOS 8086 reduced-rule interaction profile v66 (2026-12-28)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **295** | `d2f974ec9b4884be352f15431a18bca537e9ffd1e3131afd3912b8a4989571f1` |

v66 removes eight data bytes used only by promoted-piece movement vectors.
Promotion is not implemented, and the executable does not create promoted
piece types, so those vector groups are unreachable. Removing the promoted
bishop and rook groups shifts the ordinary bishop/rook movement type indices
from 27/36 to 23/28. The corresponding initial rook/bishop values and their
complements are updated consistently.

The ordinary bishop and rook direction vectors remain unchanged. The v66
test suite checks the starting board, pawn and CPU moves, a bishop step, a
long bishop diagonal capture, bishop blocker behavior, a full-width rook
capture, rook blocker behavior, long-input safety, and all 126 bytes of
sentinel padding.

NASM 3.01 default and `-Ox` produce byte-identical 295-byte outputs.
SHA-256: `d2f974ec9b4884be352f15431a18bca537e9ffd1e3131afd3912b8a4989571f1`.
GitHub Actions [run #52316789968](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52316789968)
passed exact-size checks, byte comparison, and all targeted tests for both
builds.

v66 retains the v63/v65 runtime precondition: the DOS COM data segment must
provide writable offsets through `7FFFh` (at least 32 KiB from the PSP
segment base), including the `7F00h–7FFFh` window. This memory assumption
is part of the size profile.

This remains a reduced-rule game, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.


DOS 8086 reduced-rule interaction profile v68 (2026-12-29)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **293** | `0d747b334a46e0f3fbdcb7ffc32b947062ce7aacd4c856454d0b5625f62ba4bb` |

v68 skips zero-filling the top and bottom back-rank rows because they are
written with the starting pieces immediately afterwards. The zero loop
therefore begins at `board+30` and processes seven rows. Those rows still
cover all initially empty squares, including both pawn ranks and the special
rook/bishop rows.

The top back-rank row remains FFh from the initial fill. During back-rank
initialization, the bottom piece is written normally, while the opposing
piece is generated by `SUB byte [DI-81],AL`; subtracting the piece code from
FFh produces its bitwise complement. This removes the prior two-byte
`NOT AL` instruction without changing the initial board.

The v68 test checks all 81 playable squares, both back ranks, both pawn
ranks, all four rook/bishop squares, every expected-empty square, and the
126-byte sentinel padding. It also covers pawn and CPU moves, bishop steps
and long captures, blocker behavior, rook full-width movement, and bounded
input.

NASM 3.01 default and `-Ox` produce byte-identical 293-byte outputs.
SHA-256: `0d747b334a46e0f3fbdcb7ffc32b947062ce7aacd4c856454d0b5625f62ba4bb`.
GitHub Actions [run #52498618084](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52498618084)
passed exact-size checks, byte comparison, full initial-board validation,
and all movement and interaction regressions for both builds.

v67 assembled to 294 B, but the fixed `FFFFh` target comparison prevents
the CPU from selecting any move. The human move applies, then the computer
reply is missing; this is verified as a rejected experiment in the same CI
run. v66 remains the preceding accepted 295-byte candidate.

v68 retains the 32-KiB DOS segment-memory precondition from v63/v65:
writable offsets through `7FFFh`, including `7F00h–7FFFh`, must be available.
It remains a reduced-rule game, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication, and repetition are not implemented.



DOS 8086 reduced-rule interaction profile v69 (2026-12-29)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **290** | `26c5f3f9b882920c75842e9b2edc4764716e9523af145624c5fc4c60d948612d` |

v69 removes the redundant `MOV DI,board+100` after the zero-fill loop.
That loop starts at `board+30`, writes seven rows of nine zero bytes, and
increments DI once after each row to skip the mailbox border. At exit:

`DI = board+30 + 7 × 10 = board+100`

The back-rank loop uses this already-correct destination. Removing the
three-byte immediate load saves three bytes without changing board contents,
the movement generator, or the DOS segment-memory requirements.

The v69 regression suite checks all 81 starting squares, both back ranks,
both pawn ranks, all rook/bishop squares, all empty squares, all 126 bytes of
sentinel padding, pawn/CPU interaction, bishop and rook movement/captures,
blockers, and overlong-input handling.

NASM 3.01 default and `-Ox` produce byte-identical 290-byte outputs.
SHA-256: `26c5f3f9b882920c75842e9b2edc4764716e9523af145624c5fc4c60d948612d`.
GitHub Actions [run #52499611423](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52499611423)
passed exact-size checks, byte comparison, initial-board validation, and
the full interaction suite for both builds.

v69 retains the v63/v65 32-KiB DOS segment-memory requirement: writable
offsets through `7FFFh`, including `7F00h–7FFFh`, must be available.
This remains a reduced-rule game, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.



DOS 8086 no-gain alternative v70 (2026-12-29)

| Target | Scope | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| DOS 8086 COM | Reduced-rule interaction; INC/DEC square-state tests | 290 | `094efe35763adbc35bd6e8f62eb92c3d377fc241c3f7d18ad0c83a778e27c3a6` | Verified, same size as v69 |

The alternative replaces `CMP AL,0FFh / JE` and `TEST AL,AL / JZ` with
`INC AL / JZ` and `DEC AL / JZ`. It restores each non-sentinel byte before
the existing ownership test. On 8086, byte-register INC/DEC use two-byte
encodings, so this substitution does not reduce size. Default and `-Ox`
are byte-identical at 290 B. GitHub Actions [run #52504074208](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52504074208)
passed empty-square, enemy-capture, own-blocker, sentinel-edge, and full
movement/interaction tests for both builds. v70 is not promoted over v69.


DOS 8086 reduced-rule interaction profile v71 (2026-12-29)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character buffered input, deterministic CPU reply, reduced-rule pseudo-legal movement | **289** | `50f75ca0ef09841de0b90e065078d52aa6dcbeecf2769d66bec7f6ac51e41474` |

v71 removes the one-byte `STC` after an unsuccessful full scan. The last
`INC BP` changes BP from `7FFFh` to `8000h`, setting OF=1. The following
`JNS .scan` and `RET` preserve OF. Successful candidate paths have OF=0:
the human path returns after an equal CMP, and the CPU path returns after
TEST, which clears OF. The caller checks now use `JO` instead of `JC`.

This saves one byte while preserving both retry and CPU-stop behavior.
Tests explicitly exercise a rejected human move followed by a valid move,
and a position where the CPU has no reply.

NASM 3.01 default and `-Ox` produce byte-identical 289-byte outputs.
SHA-256: `50f75ca0ef09841de0b90e065078d52aa6dcbeecf2769d66bec7f6ac51e41474`.
GitHub Actions [run #52505523805](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52505523805)
passed exact-size checks, byte comparison, complete initial-position
verification, and all movement/interaction tests for both builds.

v71 retains the 32-KiB DOS segment-memory precondition: writable offsets
through `7FFFh`, including `7F00h–7FFFh`, must be available. It remains a
reduced-rule movement prototype, not standard Shogi: capture-to-hand,
promotion, drops, nifu, dead-rank restrictions, king safety/check evasion,
pawn-drop mate, checkmate adjudication and repetition are not implemented.



DOS 8086 reduced-rule interaction profile v72 (2026-12-29)

| Target | Scope | File bytes | SHA-256 |
|---|---|---:|---|
| DOS 8086 COM | Text I/O, four-character input, deterministic CPU reply, reduced-rule movement | **287** | `adf667db484fe5a53426e884949d5b4a2788b0e58fc67facba27ce4dfa10c4b1` |

v72 removes `XOR CH,CH` from the move generator. CH is already zero before
each call: initialization ends its CX-based `REP STOSB`/ `LOOP` operations
with CX=0, the parser and board updates do not modify CX, DOS INT 21h
AH=0Ah preserves registers not defined as outputs, and the CPU output loop
consumes CX back to zero. Each movement ray sets CL explicitly before
using `LOOP`. The removed instruction was therefore redundant under the
documented DOS register-preservation ABI.

The test harness snapshots CX before every AH=0Ah call and checks it is
unchanged after the interrupt. It also checks CH=0 at every move-generator
entry. Both normal and optimized builds pass these ABI invariants alongside
the full movement/interaction suite.

NASM 3.01 default and `-Ox` produce byte-identical 287-byte outputs.
SHA-256: `adf667db484fe5a53426e884949d5b4a2788b0e58fc67facba27ce4dfa10c4b1`.
GitHub Actions [run #52506780158](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52506780158)
passed exact-size checks, byte comparison, board initialization, pawn/bishop/
rook movement, capture blockers, input-limit and retry cases, CPU no-move
termination, CX preservation, and CH-zero entry checks for both builds.

DOS preservation reference: Randall Hyde, *The Art of Assembly Language*,
section 13.3.1, “MS-DOS Calling Sequence”:
https://www.plantation-productions.com/Webster/www.artofasm.com/DOS/ch13/CH13-4.html
The same reference's AH=0Ah entry identifies DS:DX as its input and no
register return value; the filled string is in the buffer.

v72 retains the v63/v65/v69 32-KiB DOS segment-memory precondition:
writable offsets through `7FFFh`, including `7F00h–7FFFh`, must be
available. It remains a reduced-rule game, not standard Shogi:
capture-to-hand, promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication and repetition
are not implemented.



DOS 8086 reduced-rule Shogi interaction profile v73/v74 (2026-12-29)

| Version | Target / optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v73 | Rook/Lance suffix sharing; input buffer at image end | 286 | `4673d70d3414172cf83570ba9dc8a75f773e67cc867596ab8739c5fd7d1ea284` | Verified |
| v74 | Additionally share Pawn/Silver suffix | **284** | `5213736809540c5c0129d019eb66077b7daa3b5ee5921b12759bbb35f89b2bf8` | Current smallest verified |

v73 reorders the Rook list to `FFh,81h,8Ah,F6h,00h`, allowing Lance to
point at its `F6h,00h` suffix. Its input-buffer maximum byte is relocated
to the final byte of the COM image; DOS input data follows the image in
memory. The harness checks DX equals the final image byte and max=5.

v74 reorders the Silver list to `75h,77h,09h,0Bh,76h,00h`, allowing Pawn
to point at its `76h,00h` suffix. Together with the retained Lance/Rook
and Gold/King suffix sharing, this removes two more bytes from v73.
The Pawn code becomes `08h`, and its opposing piece becomes `F7h`.

Both versions' default and `-Ox` outputs are byte-identical. GitHub Actions
[run #52515120883](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52515120883)
passed exact-size, binary comparison, complete initial board, movement,
capture, blocker, input-bound, retry, CX-preservation, CH-zero, and relocated
input-buffer checks for both builds.

v74 retains the 32-KiB DOS segment-memory precondition: writable offsets
through `7FFFh`, including `7F00h–7FFFh`, must be available. It is a
reduced-rule Shogi-like movement prototype, not standard Shogi; captures
are discarded, and promotion, drops, nifu, dead-rank restrictions, king
safety/check evasion, pawn-drop mate, checkmate adjudication and repetition
are not implemented.



DOS 8086 reduced-rule Shogi interaction profile v75 (2026-12-29)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v75 | Reuse executed ADD opcode 05h as DOS input max byte | **283** | `5671b0aa6476af97cd8e3a0c16172885682e51555247118ba2262ca5ab0ef5df` | Current smallest verified |
| v74 | Pawn/Silver and Lance/Rook suffix sharing | 284 | `5213736809540c5c0129d019eb66077b7daa3b5ee5921b12759bbb35f89b2bf8` | Verified |

After the back-rank loop, AX=001Bh. Replacing `MOV AX,0F708h` with
`ADD AX,0F6EDh` computes the same F708h value; the instruction opcode
`05h` is also the DOS AH=0Ah maximum-length byte. The standalone trailing
`DB 5` is removed.

With max=5, DOS writes six bytes at DX+1 through DX+6. In v75, these are
the already-executed ADD immediate, MOV DI initialization, and MOV CL
opcode. The regression harness confirms every overwritten byte was
executed before the first input call and that execution never re-enters
the overwritten region. It checks the maximum byte stays 5 across calls
and runs all board/move/input regressions.

NASM 3.01 default and `-Ox` produce byte-identical 283-byte outputs.
SHA-256: `5671b0aa6476af97cd8e3a0c16172885682e51555247118ba2262ca5ab0ef5df`.
GitHub Actions [run #52517227613](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52517227613)
passed exact-size, binary comparison, full movement, blocker/capture,
input-bound/retry, CPU no-move, CX/CH ABI, and consumed-code lifetime tests
for both builds.

v75 keeps the 32-KiB DOS segment-memory precondition and reduced-rule
scope. It is not standard Shogi: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are absent.



DOS 8086 reduced-rule Shogi interaction profile v76 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v76 | Reverse piece-code offsets; reuse final direction terminator for empty squares | **282** | `5db0472ef95ccd87b1b3ac0379f407874dbc5a0ceedf9777e466177a767607c5` | Current smallest verified |
| v75 | Reuse executed ADD opcode 05h as DOS input-buffer maximum | 283 | `5671b0aa6476af97cd8e3a0c16172885682e51555247118ba2262ca5ab0ef5df` | Verified |

v76 removes the leading zero byte before the direction table. The generator
now uses `SI = directions_end-1 - piece_code`. Empty-square code zero
addresses the final Rook-list terminator; all piece IDs are reassigned as
backward distances from this byte. The code sequence uses MOV/CBW/SUB,
which is the same size as MOV/CBW/ADD in v75, so the removed sentinel byte
is a net one-byte reduction.

The v76 regression suite confirms all initial squares and empty cells,
Pawn/Bishop/Rook movement, Lance's long capture and blocker behavior,
input/retry handling, CPU no-move behavior, CX/CH ABI assumptions, and
the v75 input-buffer code-lifetime assertions.

NASM 3.01 default and `-Ox` produce byte-identical 282-byte outputs.
SHA-256: `5db0472ef95ccd87b1b3ac0379f407874dbc5a0ceedf9777e466177a767607c5`.
GitHub Actions [run #52645640111](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52645640111)
passed exact-size, byte comparison, full interaction and movement tests for
both builds.

v76 retains the 32-KiB DOS segment-memory precondition and reduced-rule
scope. It is not standard Shogi: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are not implemented.



DOS 8086 reduced-rule Shogi interaction profile v79/v80 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v79 | Share successful and unsuccessful move-generator RET | **281** | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Current smallest verified |
| v80 | INC-based sentinel/empty classification | 281 | `ab80c197aedf4ca4a2858f41f2a7f915821d6426d6a056879e0d2203b4495c9e` | Verified no-gain alternative |

v79 removes the failed-scan RET and falls through to the existing `.found`
RET. The failed path retains OF=1 after the final INC BP; successful paths
reach the same RET with OF=0. RET preserves flags, so the caller's JO checks
remain correct. This saves one byte compared with v76 (282 B).

v80 replaces `CMP AL,FFh / JE` and `TEST AL,AL / JZ` with
`INC AL / JZ` and `CMP AL,1 / JE`. On 8086 the accumulator-specific
`CMP AL,imm8` encoding is two bytes, so both sequences have the same size.
The suite adds own-piece blocking and FFh-sentinel-edge checks; v80 remains
281 B and is not promoted over v79.

NASM 3.01 default and `-Ox` produce byte-identical outputs for both
versions. GitHub Actions [run #52652261569](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52652261569)
passed full movement, capture/blocker, input, CPU no-move, CX/CH, and
buffer-lifetime tests for both build modes.

v79 retains the 32-KiB DOS segment-memory precondition and reduced-rule
scope. It is not standard Shogi: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are not implemented.



NASM 3.01 optimization-level sweep for the v79 source (2026-12-30)

| Option | File bytes | SHA-256 | Test result |
|---|---:|---|---|
| default | 281 | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Passed |
| `-O0` | 282 | `6ad9b6774a1b57b6ee82d06bb1a58e9a42a50553308401d2febffe076936b2c9` | Passed |
| `-O1` | 324 | `3768e6631bcac187d2e1e3232b9b07b40fd94331722804c1a468978c7ae33f6f` | Passed |
| `-O2` | 281 | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Passed |
| `-Ox` | 281 | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Passed |

[GitHub Actions run 52653921807](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52653921807)
assembled and tested every profile. NASM `-O2` and `-Ox` both emit the
same 281-byte executable as the default configuration. No optimization
level improves the existing v79 minimum.


DOS 8086 reduced-rule Shogi interaction profile v82 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v82 | Share the two coordinate-conversion sequences with a CX=2 loop | **278** | `9de4ee8ddfbe65a6f9ec5c5cc231d34db967bf13c884e6d1f6f71df05d076722` | Current smallest verified |
| v79 | Share generator success/failure RET via OF-preserving fallthrough | 281 | `acd98eda8ddf13092770e0b799c337d2c37e42dd3e6d29a82f1eeda7b33ecd06` | Preceding accepted |

The v82 input parser converts each pair with `LODSW / SUB AX,5F31h / AAD / STOSB`.
The prior binary duplicated that seven-byte sequence twice (14 bytes).
v82 sets CL=2, runs the sequence once, and uses `LOOP` to repeat it
(11 bytes total). It saves 3 bytes. DOS AH=0Ah preserves CX and the parser
starts with CH=0, so the loop ends with CX=0 before the first generator call.
The emulator test harness explicitly verifies this.

NASM 3.01 default and `-Ox` produce byte-identical 278-byte outputs.
SHA-256: `9de4ee8ddfbe65a6f9ec5c5cc231d34db967bf13c884e6d1f6f71df05d076722`.
GitHub Actions [run #52656117259](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52656117259)
passed exact-size checks, binary comparison, all board/movement/input tests,
CX/CH invariants, consumed-code buffer lifetime, and the first-generator
CX-zero check for both builds.

v82 retains the 32-KiB DOS segment-memory precondition and reduced-rule
scope. It is not standard Shogi: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are not implemented.


DOS 8086 reduced-rule Shogi interaction profile v83 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v83 | DI-based board scan, BP-held target pair, shorter [DI] addressing | **276** | `99b007804fe5764ca0eaa250970ed707aa3319cd0d3df71870395306b962d7ad` | Current smallest verified |
| v82 | Shared two-coordinate conversion loop | 278 | `9de4ee8ddfbe65a6f9ec5c5cc231d34db967bf13c884e6d1f6f71df05d076722` | Preceding accepted |

v83 moves the target coordinate pair into BP, freeing DI for the board scan.
The scan uses MOV AL,[DI]; source-square ownership checks and swaps also
use [DI]. These encodings are shorter than the prior BP-based memory
operands because BP requires an explicit displacement byte on 8086.
The candidate pair is compared register-to-register with BP.

NASM 3.01 default and -Ox produce byte-identical 276-byte outputs.
SHA-256: `99b007804fe5764ca0eaa250970ed707aa3319cd0d3df71870395306b962d7ad`.
GitHub Actions [run #52657882980](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52657882980)
passed exact-size checks, binary comparison, full initial-board and
interaction tests, long Lance tests, input retry, CPU no-move, CX/CH,
and overwritten-code lifetime checks for both builds.

v83 retains the 32-KiB DOS segment-memory precondition and reduced-rule
scope. It is not standard Shogi: capture-to-hand, promotion, drops, nifu,
dead-rank restrictions, king safety/check evasion, pawn-drop mate, checkmate
adjudication, and repetition are not implemented.


DOS 8086 no-gain alternative v84 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v84 | Alternate AL/DL/DH coordinate-output register handoff | 276 | `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255` | Tested, same size as v83 |

v84 removes the repeated MOV AL,DL from the output loop by exchanging the
source coordinate into AL before the loop and using XCHG AL,DH after each
printed pair. Byte-register XCHG is two bytes on 8086, so this substitution
does not shorten the executable. The default and -Ox binaries are
byte-identical at 276 B and pass the full test suite.

[GitHub Actions run #52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406)
passed the v84 board, movement, capture/blocker, input, CPU response, and
output tests for both builds. v83 remains the smallest verified candidate.


DOS 8086 no-gain alternative v84 (2026-12-30)

| Version | Optimization | File bytes | SHA-256 | Status |
|---|---|---:|---|---|
| v84 | Alternate AL/DL/DH coordinate-output register handoff | 276 | `474084af760da6833c67dfe0067d3d5cfcd5dce4ef9bfff5b2226d271e68c255` | Tested, same size as v83 |

v84 exchanges AL with DL before the output loop, removes MOV AL,DL from
the loop, and uses XCHG AL,DH after each printed character pair. The output
order remains the same. This is not a size improvement: byte-register XCHG
uses two bytes on 8086, exactly like the removed MOV. The default and -Ox
outputs are byte-identical at 276 B and pass the full regression suite.
[CI run #52659131406](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52659131406)
passed both builds. v83 remains the smallest verified candidate.
