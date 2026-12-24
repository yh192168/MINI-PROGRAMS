#!/bin/sh
set -eu

CC=${CC:-cc}
OS=$(uname -s)
ARCH=$(uname -m)
CC_VERSION=$("$CC" --version 2>/dev/null | sed -n '1p' || true)
LD_GC_FLAG=-Wl,--gc-sections
LD_META_FLAG=-Wl,--build-id=none
if [ "$OS" = Darwin ]; then
    LD_GC_FLAG=-Wl,-dead_strip
    LD_META_FLAG=
fi

if [ -n "${OUT_DIR:-}" ]; then
    mkdir -p "$OUT_DIR"
    CLEAN_OUT=0
else
    OUT_DIR=$(mktemp -d "${TMPDIR:-/tmp}/mini-shogi-size.XXXXXX")
    CLEAN_OUT=1
fi
REPORT="$OUT_DIR/size-report.txt"
: > "$REPORT"
FREESTANDING_SMALLEST=0
FREESTANDING_SMALLEST_PROFILE=
FREESTANDING_SMALLEST_FILE=
BINARY_PROTOCOL_SMALLEST=0
BINARY_PROTOCOL_SMALLEST_PROFILE=
BINARY_PROTOCOL_SMALLEST_FILE=
SNAPSHOT_PROTOCOL_SMALLEST=0
SNAPSHOT_PROTOCOL_SMALLEST_PROFILE=
SNAPSHOT_PROTOCOL_SMALLEST_FILE=

say()
{
    printf '%s\n' "$*" | tee -a "$REPORT"
}

bytes()
{
    wc -c < "$1" | tr -d '[:space:]'
}

say "MINI-SHOGI executable size report"
say "OS: $OS"
say "Architecture: $ARCH"
say "Compiler: $CC"
say "Compiler version: $CC_VERSION"
say "Platform: $(if [ "$OS" = Darwin ]; then sw_vers -productVersion 2>/dev/null || printf 'unknown'; else sed -n 's/^PRETTY_NAME=//p' /etc/os-release 2>/dev/null | tr -d '\\"' || printf 'unknown'; fi)"
say "Source profile: standard rules engine; debug-only board/result/declaration commands disabled"
say "Common flags: -std=c11 -DNDEBUG -DMINI_SHOGI_TINY"
say "Metric: executable file length in bytes (unstripped and stripped)"
say "Dependency report: dynamic system libraries are listed per candidate; their bytes are not added to executable size."
say ""

SOURCES="src/main.c src/position.c src/movegen.c src/notation.c src/history.c"
SMALLEST=0
SMALLEST_PROFILE=
SMALLEST_FILE=

build_startpos_play_profile()
{
    profile=$1
    shift
    binary="$OUT_DIR/mini-shogi-$profile"
    build_log="$OUT_DIR/$profile.build.log"
    play_sources="src/main.c src/position.c src/movegen.c src/notation.c"

    if ! "$CC" -Isrc -std=c11 -DNDEBUG -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_PACKED_MOVE -DSHOGI_MAX_MOVES=523 \
        "$@" $play_sources -o "$binary" >"$build_log" 2>&1; then
        say "STARTPOS_PLAY_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! sh tests/release_test.sh "$binary" >"$OUT_DIR/$profile.release-test.log" 2>&1; then
        say "STARTPOS_PLAY_RELEASE_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.release-test.log" | tee -a "$REPORT"
        return 1
    fi
    if ! sh tests/startpos_only_test.sh "$binary" >"$OUT_DIR/$profile.startpos-test.log" 2>&1; then
        say "STARTPOS_PLAY_REPLAY_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.startpos-test.log" | tee -a "$REPORT"
        return 1
    fi

    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    cp "$binary" "$stripped"
    if [ "$OS" = Darwin ]; then
        strip -S -x "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    else
        strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    fi
    if ! sh tests/release_test.sh "$stripped" >"$OUT_DIR/$profile-stripped.release-test.log" 2>&1; then
        say "STARTPOS_PLAY_STRIPPED_RELEASE_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.release-test.log" | tee -a "$REPORT"
        return 1
    fi
    if ! sh tests/startpos_only_test.sh "$stripped" >"$OUT_DIR/$profile-stripped.startpos-test.log" 2>&1; then
        say "STARTPOS_PLAY_STRIPPED_REPLAY_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.startpos-test.log" | tee -a "$REPORT"
        return 1
    fi

    say "REDUCED_FEATURE_PROFILE: $profile"
    say "  scope: standard start position + legal move replay; no in-process repetition history; GUI adjudicates game end"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    if command -v sha256sum >/dev/null 2>&1; then
        say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    elif command -v shasum >/dev/null 2>&1; then
        say "  sha256: $(shasum -a 256 "$stripped" | awk '{print $1}')"
    fi
    say ""
}

build_freestanding_linux_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 "$@" -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        src/tiny_linux.c src/tiny_linux_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "FREESTANDING_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! sh tests/freestanding_test.sh "$binary" >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "FREESTANDING_PROFILE_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    if command -v nm >/dev/null 2>&1; then
        undefined=$(nm -u "$binary" 2>/dev/null || true)
        if [ -n "$undefined" ]; then
            say "FREESTANDING_UNDEFINED_SYMBOLS: $profile"
            printf '%s\n' "$undefined" | tee -a "$REPORT"
            return 1
        fi
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! sh tests/freestanding_test.sh "$stripped" >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "FREESTANDING_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "FREESTANDING_PROFILE: $profile"
    say "  scope: Linux x86-64 syscalls; standard-start only; no libc; no SFEN, history, or move counter"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none (statically linked, -nostdlib)"
    if command -v sha256sum >/dev/null 2>&1; then
        say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    fi
    say "  undefined_symbols: none"

    candidate_bytes=$(bytes "$stripped")
    if [ "$FREESTANDING_SMALLEST" -eq 0 ] ||
       [ "$candidate_bytes" -lt "$FREESTANDING_SMALLEST" ]; then
        FREESTANDING_SMALLEST=$candidate_bytes
        FREESTANDING_SMALLEST_PROFILE=$profile
        FREESTANDING_SMALLEST_FILE=$stripped
    fi

    say "  section_breakdown:"
    size -A "$stripped" 2>&1 | tee -a "$REPORT"
    say "  elf_program_headers:"
    readelf -lW "$binary" 2>&1 | tee -a "$REPORT"
    say "  largest_symbols:"
    nm -S --size-sort --radix=d "$binary" 2>/dev/null | tail -n 25 | tee -a "$REPORT"
    say ""
}

build_freestanding_binary_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    test_script=tests/snapshot_protocol_test.py
    test_mode=strict
    if [ "${1:-}" = "--trusted-input-test" ]; then
        test_script=tests/snapshot_trusted_input_test.py
        test_mode=trusted
        shift
    elif [ "${1:-}" = "--packed-strict-test" ]; then
        test_script=tests/snapshot_packed_protocol_test.py
        test_mode=strict
        shift
    elif [ "${1:-}" = "--packed-trusted-test" ]; then
        test_script=tests/snapshot_packed_protocol_test.py
        test_mode=trusted
        shift
    fi
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 "$@" -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        src/tiny_binary.c src/tiny_binary_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "BINARY_PROTOCOL_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 tests/binary_protocol_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "BINARY_PROTOCOL_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    if command -v nm >/dev/null 2>&1; then
        undefined=$(nm -u "$binary" 2>/dev/null || true)
        if [ -n "$undefined" ]; then
            say "BINARY_PROTOCOL_UNDEFINED_SYMBOLS: $profile"
            printf '%s\n' "$undefined" | tee -a "$REPORT"
            return 1
        fi
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/binary_protocol_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "BINARY_PROTOCOL_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    candidate_bytes=$(bytes "$stripped")
    say "BINARY_PROTOCOL_PROFILE: $profile"
    say "  scope: Linux x86-64, freestanding, 2-byte binary move protocol, standard start, no history or move counter"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $candidate_bytes"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say "  program_headers:"
    readelf -lW "$binary" | tee -a "$REPORT"
    say ""

    if [ "$BINARY_PROTOCOL_SMALLEST" -eq 0 ] ||
       [ "$candidate_bytes" -lt "$BINARY_PROTOCOL_SMALLEST" ]; then
        BINARY_PROTOCOL_SMALLEST=$candidate_bytes
        BINARY_PROTOCOL_SMALLEST_PROFILE=$profile
        BINARY_PROTOCOL_SMALLEST_FILE=$stripped
    fi
}

build_freestanding_sfx_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    packer=bench/pack_lzss.py
    sfx_flags=
    algorithm=LZSS
    if [ "${1:-}" = "--lz4" ]; then
        packer=bench/pack_lz4.py
        sfx_flags=-DMINI_SHOGI_LZ4
        algorithm=LZ4
        shift
    fi
    payload="$OUT_DIR/mini-shogi-SnapshotProtocol-TrustedInput-RepMovs-Linux-Oz-OMagic-stripped"
    compressed="$OUT_DIR/$profile.$(printf '%s' "$algorithm" | tr '[:upper:]' '[:lower:]')"
    payload_asm="$OUT_DIR/$profile-payload.S"
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if [ ! -f "$payload" ]; then
        say "SFX_PAYLOAD_MISSING: $payload"
        return 1
    fi

    if ! python3 "$packer" "$payload" "$compressed" "$payload_asm" \
        >"$OUT_DIR/$profile.pack.log" 2>&1; then
        say "SFX_PACK_FAILED: $profile"
        cat "$OUT_DIR/$profile.pack.log" | tee -a "$REPORT"
        return 1
    fi

    if ! "$CC" -Isrc -std=c11 -Oz -flto -fno-jump-tables \
        -fomit-frame-pointer -fno-ident -fvisibility=hidden \
        -Wall -Wextra -Wpedantic -ffreestanding -fno-builtin $sfx_flags \
        -fno-pie -fno-stack-protector -fno-unwind-tables \
        -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections \
        -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections \
        -Wl,--build-id=none -Wl,-N \
        src/tiny_sfx.c src/tiny_sfx_start.S "$payload_asm" \
        -o "$binary" >"$build_log" 2>&1; then
        say "SFX_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if command -v nm >/dev/null 2>&1; then
        undefined=$(nm -u "$binary" 2>/dev/null || true)
        if [ -n "$undefined" ]; then
            say "SFX_UNDEFINED_SYMBOLS: $profile"
            printf '%s\n' "$undefined" | tee -a "$REPORT"
            return 1
        fi
    fi

    if ! python3 tests/snapshot_trusted_input_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "SFX_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/snapshot_trusted_input_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "SFX_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "SELF_EXTRACTING_PROFILE: $profile"
    say "  scope: Linux x86-64; freestanding $algorithm decompressor; embedded stripped snapshot ELF; memfd_create + execveat"
    cat "$OUT_DIR/$profile.pack.log" | tee -a "$REPORT"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  compressed_payload_bytes: $(bytes "$compressed")"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say ""
}

build_freestanding_snapshot_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    move_flags=-DMINI_SHOGI_PACKED_MOVE
    snapshot_bytes=96
    case "$profile" in
        SnapshotPacked-*) snapshot_bytes=60 ;;
    esac
    input_contract="validated snapshot; standard material is checked"
    test_script=tests/snapshot_protocol_test.py
    test_mode=strict
    while [ "$#" -gt 0 ]; do
        case "$1" in
            --plain-move)
                move_flags=
                shift
                ;;
            --trusted-input-test)
                test_script=tests/snapshot_trusted_input_test.py
                test_mode=trusted
                input_contract="caller guarantees a valid snapshot; input validation is omitted"
                shift
                ;;
            --packed-strict-test)
                test_script=tests/snapshot_packed_protocol_test.py
                test_mode=strict
                shift
                ;;
            --packed-trusted-test)
                test_script=tests/snapshot_packed_protocol_test.py
                test_mode=trusted
                input_contract="caller guarantees a valid packed snapshot; input validation is omitted"
                shift
                ;;
            *)
                break
                ;;
        esac
    done
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 "$@" -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER $move_flags \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        src/tiny_snapshot.c src/tiny_snapshot_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "SNAPSHOT_PROTOCOL_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 "$test_script" "$binary" "$test_mode" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "SNAPSHOT_PROTOCOL_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    if command -v nm >/dev/null 2>&1; then
        undefined=$(nm -u "$binary" 2>/dev/null || true)
        if [ -n "$undefined" ]; then
            say "SNAPSHOT_PROTOCOL_UNDEFINED_SYMBOLS: $profile"
            printf '%s\n' "$undefined" | tee -a "$REPORT"
            return 1
        fi
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 "$test_script" "$stripped" "$test_mode" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "SNAPSHOT_PROTOCOL_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    candidate_bytes=$(bytes "$stripped")
    say "SNAPSHOT_PROTOCOL_PROFILE: $profile"
    say "  scope: Linux x86-64, freestanding, $snapshot_bytes-byte position snapshots; $input_contract"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $candidate_bytes"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say "  program_headers:"
    readelf -lW "$binary" | tee -a "$REPORT"
    say ""

    if [ "$SNAPSHOT_PROTOCOL_SMALLEST" -eq 0 ] ||
       [ "$candidate_bytes" -lt "$SNAPSHOT_PROTOCOL_SMALLEST" ]; then
        SNAPSHOT_PROTOCOL_SMALLEST=$candidate_bytes
        SNAPSHOT_PROTOCOL_SMALLEST_PROFILE=$profile
        SNAPSHOT_PROTOCOL_SMALLEST_FILE=$stripped
    fi
}

build_freestanding_i386_snapshot_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=SnapshotProtocol-i386-Oz-OMagic
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TRUST_GENERATED_MOVES \
        -DMINI_SHOGI_TRUST_VALID_SNAPSHOT -DMINI_SHOGI_TRUSTED_COPY_REP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-N \
        src/tiny_snapshot.c src/tiny_snapshot_i386_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "I386_SNAPSHOT_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 tests/snapshot_trusted_input_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "I386_SNAPSHOT_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_SNAPSHOT_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/snapshot_trusted_input_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "I386_SNAPSHOT_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "I386_SNAPSHOT_PROFILE: $profile"
    say "  scope: Linux i386 ABI on x86-64; freestanding; 96-byte trusted snapshots; no input validation, history, or move counter"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say "  section_breakdown:"
    size -A "$stripped" 2>&1 | tee -a "$REPORT"
    say "  program_headers:"
    readelf -lW "$binary" 2>&1 | tee -a "$REPORT"
    say ""
}

build_freestanding_i386_usi_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=Freestanding-USI-i386-Oz
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 "$@" \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-N \
        src/tiny_linux.c src/tiny_linux_i386_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "I386_USI_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! sh tests/freestanding_test.sh "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "I386_USI_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_USI_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! sh tests/freestanding_test.sh "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "I386_USI_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "I386_USI_PROFILE: $profile"
    say "  scope: standalone Linux i386 USI player; standard-start only; no libc, SFEN, history, or move counter"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say "  section_breakdown:"
    size -A "$stripped" 2>&1 | tee -a "$REPORT"
    say "  program_headers:"
    readelf -lW "$binary" 2>&1 | tee -a "$REPORT"
    say ""
}

build_freestanding_i386_binary_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=BinaryProtocol-i386-Oz-OMagic
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
        -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-N \
        src/tiny_binary.c src/tiny_binary_i386_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "I386_BINARY_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 tests/binary_protocol_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "I386_BINARY_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_BINARY_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/binary_protocol_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "I386_BINARY_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "I386_BINARY_PROFILE: $profile"
    say "  scope: Linux i386 ABI; freestanding; 2-byte binary move protocol; standard start; no history or move counter"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    say "  section_breakdown:"
    size -A "$stripped" 2>&1 | tee -a "$REPORT"
    say "  program_headers:"
    readelf -lW "$binary" 2>&1 | tee -a "$REPORT"
    say ""
}

build_freestanding_i386_binary_minelf_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    linker_script=src/freestanding/i386-minimal.ld
    case "$profile" in
        *TightSections*) linker_script=src/freestanding/i386-minimal-tight.ld ;;
    esac
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    no_sections="$OUT_DIR/mini-shogi-$profile-no-sections"
    build_log="$OUT_DIR/$profile.build.log"
    test_script=tests/binary_protocol_test.py
    case "$profile" in
        *TrustedOpponentAndDrop*) test_script=tests/binary_protocol_trusted_referee_test.py ;;
        *TrustedOpponent*) test_script=tests/binary_protocol_trusted_board_test.py ;;
        *FullStream*) test_script=tests/binary_protocol_fragmented_test.py ;;
    esac

    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden "$@" \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
        -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 "$@" \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,"$linker_script" \
        src/tiny_binary.c src/tiny_binary_i386_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "I386_MINELF_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi


    if ! python3 "$test_script" "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "I386_MINELF_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_MINELF_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 "$test_script" "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "I386_MINELF_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    cp "$stripped" "$no_sections"
    if ! objcopy --strip-section-headers "$no_sections" \
        >"$OUT_DIR/$profile-objcopy.log" 2>&1; then
        say "I386_MINELF_SECTION_STRIP_FAILED: $profile"
        cat "$OUT_DIR/$profile-objcopy.log" | tee -a "$REPORT"
        return 1
    fi
    if ! python3 "$test_script" "$no_sections" \
        >"$OUT_DIR/$profile-no-sections.test.log" 2>&1; then
        say "I386_MINELF_SECTION_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-no-sections.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "I386_MINELF_PROFILE: $profile"
    say "  scope: Linux i386 ABI; one PT_LOAD segment; no section-header table; standalone two-byte Shogi protocol"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  no_section_headers_bytes: $(bytes "$no_sections")"
    say "  format: $(file -b "$no_sections" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  no_section_headers_sha256: $(sha256sum "$no_sections" | awk '{print $1}')"
    say "  largest_symbols_before_strip:"
    nm -S --size-sort "$binary" 2>/dev/null | tail -n 25 | tee -a "$REPORT" || true
    say "  program_headers:"
    readelf -lW "$no_sections" 2>&1 | tee -a "$REPORT"
    say ""
}

build_freestanding_i386_overlapped_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    stage="$OUT_DIR/mini-shogi-$profile-stage"
    raw="$OUT_DIR/mini-shogi-$profile.raw"
    binary="$OUT_DIR/mini-shogi-$profile"
    build_log="$OUT_DIR/$profile.build.log"
    test_log="$OUT_DIR/$profile.test.log"
    test_script=tests/binary_protocol_test.py
    case "$profile" in
        *FullStream*) test_script=tests/binary_protocol_fragmented_test.py ;;
    esac

    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
        -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES \
        -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
        -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
        -DMINI_SHOGI_STARTPOS_COMPACT_TABLES \
        -DMINI_SHOGI_FLAT_RANK_TESTS -DMINI_SHOGI_MAILBOX_FAST_INDEX \
        "$@" \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,src/freestanding/i386-overlapped-stage.ld \
        src/tiny_binary.c src/tiny_binary_i386_start.S \
        src/position.c src/movegen.c \
        -o "$stage" >"$build_log" 2>&1; then
        say "I386_OVERLAPPED_STAGE_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$stage" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_OVERLAPPED_UNDEFINED_SYMBOLS: $profile"
        printf '%s\\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    if ! objcopy -O binary --gap-fill=0 "$stage" "$raw" \
        >"$OUT_DIR/$profile-objcopy.log" 2>&1; then
        say "I386_OVERLAPPED_RAW_IMAGE_FAILED: $profile"
        cat "$OUT_DIR/$profile-objcopy.log" | tee -a "$REPORT"
        return 1
    fi

    entry=$(nm -n "$stage" | awk '$3 == "_start" { print "0x" $1; exit }')
    bss_end=$(nm -n "$stage" | awk '$3 == "__bss_end" { print "0x" $1; exit }')
    if [ -z "$entry" ] || [ -z "$bss_end" ]; then
        say "I386_OVERLAPPED_SYMBOL_MISSING: $profile"
        nm -n "$stage" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 bench/pack_overlapped_elf32.py "$raw" "$entry" \
        "$bss_end" "$binary" >"$OUT_DIR/$profile.pack.log" 2>&1; then
        say "I386_OVERLAPPED_PACK_FAILED: $profile"
        cat "$OUT_DIR/$profile.pack.log" | tee -a "$REPORT"
        return 1
    fi

    case "$profile" in
        *InitializedStart*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_NO_MOVE_NUMBER \
                -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS \
                $piece_flags \
                tests/initialized_start_position_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c -o "$OUT_DIR/$profile-initialized-test" \
                >"$OUT_DIR/$profile-initialized-build.log" 2>&1; then
                say "INITIALIZED_START_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-initialized-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-initialized-test" \
                >"$OUT_DIR/$profile-initialized-test.log" 2>&1; then
                say "INITIALIZED_START_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-initialized-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-initialized-test.log" | tee -a "$REPORT"
            ;;
    esac

    case "$profile" in
        *StaticStartBoard*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_STATIC_TABLE $piece_flags \
                tests/static_start_board_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c -o "$OUT_DIR/$profile-start-test" \
                >"$OUT_DIR/$profile-start-build.log" 2>&1; then
                say "I386_STATIC_START_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-start-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-start-test" \
                >"$OUT_DIR/$profile-start-test.log" 2>&1; then
                say "I386_STATIC_START_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-start-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-start-test.log" | tee -a "$REPORT"
            ;;
    esac

    if ! python3 "$test_script" "$binary" \
        >"$test_log" 2>&1; then
        say "I386_OVERLAPPED_EXECUTION_TEST_FAILED: $profile"
        cat "$test_log" | tee -a "$REPORT"
        file "$binary" 2>&1 | tee -a "$REPORT"
        readelf -lW "$binary" 2>&1 | tee -a "$REPORT" || true
        return 1
    fi

    case "$profile" in
        *CachedKings)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_CACHED_KINGS \
                -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
                -DMINI_SHOGI_INPLACE_LEGAL_DROP -DMINI_SHOGI_MAILBOX \
                -DMINI_SHOGI_MAILBOX_SHARED_DIRS -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_FLAT_RANK_TESTS \
                -DMINI_SHOGI_MAILBOX_FAST_INDEX -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
                tests/cached_king_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c \
                -o "$OUT_DIR/$profile-king-test" \
                >"$OUT_DIR/$profile-king-build.log" 2>&1; then
                say "I386_CACHED_KING_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-king-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-king-test" \
                >"$OUT_DIR/$profile-king-test.log" 2>&1; then
                say "I386_CACHED_KING_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-king-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-king-test.log" | tee -a "$REPORT"
            ;;
    esac


    case "$profile" in
        *EqualAndTables)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_EQUAL_PIECE_TESTS \
                -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
                tests/rules_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c \
                -o "$OUT_DIR/$profile-rules-test" \
                >"$OUT_DIR/$profile-rules-build.log" 2>&1; then
                say "I386_TABLE_MAP_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-rules-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-rules-test" \
                >"$OUT_DIR/$profile-rules-test.log" 2>&1; then
                say "I386_TABLE_MAP_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-rules-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-rules-test.log" | tee -a "$REPORT"
            ;;
    esac

    case "$profile" in
        *PackedBoard5*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DMINI_SHOGI_PACKED_BOARD tests/packed_board_test.c \
                -o "$OUT_DIR/$profile-packed-test" \
                >"$OUT_DIR/$profile-packed-build.log" 2>&1; then
                say "I386_PACKED_BOARD_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-packed-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-packed-test" \
                >"$OUT_DIR/$profile-packed-test.log" 2>&1; then
                say "I386_PACKED_BOARD_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-packed-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-packed-test.log" | tee -a "$REPORT"
            ;;
    esac

    case "$profile" in
        *FixedDropCapacity*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_FIXED_DROP_CAPACITY \
                tests/fixed_drop_capacity_test.c \
                src/position.c src/movegen.c src/notation.c src/history.c \
                -o "$OUT_DIR/$profile-capacity-test" \
                >"$OUT_DIR/$profile-capacity-build.log" 2>&1; then
                say "I386_FIXED_DROP_CAPACITY_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-capacity-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-capacity-test" \
                >"$OUT_DIR/$profile-capacity-test.log" 2>&1; then
                say "I386_FIXED_DROP_CAPACITY_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-capacity-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-capacity-test.log" | tee -a "$REPORT"
            ;;
    esac

    say "I386_OVERLAPPED_PROFILE: $profile"
    say "  scope: Linux-specific ELF32/i386; e_phoff=32; PT_LOAD header overlaps section-table fields; no usable section-header table"
    say "  bytes: $(bytes "$binary")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    cat "$OUT_DIR/$profile.pack.log" | tee -a "$REPORT"
    say "  test: $(cat "$test_log")"
    say "  program_headers:"
    readelf -lW "$binary" 2>&1 | tee -a "$REPORT" || true
    say ""
}

build_freestanding_i386_lzss_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=$1
    shift
    body_stage="$OUT_DIR/mini-shogi-$profile-body-stage"
    body_raw="$OUT_DIR/mini-shogi-$profile-body.raw"
    body_linker_script=src/freestanding/i386-unpacked-body.ld
    case "$profile" in
        *RawBody*) body_linker_script=src/freestanding/i386-unpacked-raw-body.ld ;;
    esac
    compressed="$OUT_DIR/mini-shogi-$profile.lzss"
    stub_obj="$OUT_DIR/mini-shogi-$profile-stub.o"
    stub_stage="$OUT_DIR/mini-shogi-$profile-stub-stage"
    stub_raw="$OUT_DIR/mini-shogi-$profile-stub.raw"
    binary="$OUT_DIR/mini-shogi-$profile"
    build_log="$OUT_DIR/$profile.build.log"
    test_log="$OUT_DIR/$profile.test.log"
    stub_source=src/freestanding/i386_lzss_start.S
    compressor=bench/compress_lzss11.py
    preprocessor=
    compression_input="$body_raw"
    generated_flags=
    cached_flags=
    regabi_flags=
    mailbox_flags=
    piece_flags=
    nested_flags=
    repmov_copy_flags=
    case "$profile" in
        *LZSS16*) stub_source=src/freestanding/i386_lzss16_start.S
                  compressor=bench/compress_lzss16_optimal.py ;;
    esac
    case "$profile" in
        *LZSS10*) stub_source=src/freestanding/i386_lzss10_start.S
                  compressor=bench/compress_lzss10_optimal.py ;;
    esac
    case "$profile" in
        *LZSS12*) stub_source=src/freestanding/i386_lzss12_start.S
                  compressor=bench/compress_lzss12.py ;;
    esac
    case "$profile" in
        *Optimal*) compressor=bench/compress_lzss11_optimal.py ;;
    esac
    case "$profile" in
        *BCJ*) stub_source=src/freestanding/i386_lzss_bcj_start.S
               preprocessor=bench/x86_bcj32.py ;;
    esac
    case "$profile" in
        *RepMovsb*) stub_source=src/freestanding/i386_lzss_bcj_repmovsb_start.S ;;
    esac
    case "$profile" in
        *Rel16*) stub_source=src/freestanding/i386_lzss_rel16_start.S
                 preprocessor=bench/x86_rel16_filter.py ;;
    esac
    case "$profile" in
        *LZSS10*) stub_source=src/freestanding/i386_lzss10_start.S
                  compressor=bench/compress_lzss10_optimal.py ;;
    esac
    case "$profile" in
        *FastGenerated*)
            generated_flags="-DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE"
            ;;
    esac
    case "$profile" in
        *CachedKings*)
            cached_flags="-DMINI_SHOGI_CACHED_KINGS"
            ;;
    esac
    case "$profile" in
        *RegABI*)
            regabi_flags="-mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1"
            ;;
    esac
    case "$profile" in
        *RepStos*)
            mailbox_flags="-DMINI_SHOGI_MAILBOX_REP_STOS"
            ;;
    esac
    case "$profile" in
        *PieceSideLSB*)
            piece_flags="-DMINI_SHOGI_PIECE_SIDE_LSB"
            ;;
    esac
    case "$profile" in
        *NestedIndex*)
            nested_flags="-DMINI_SHOGI_MAILBOX_NESTED_INDEX"
            ;;
    esac
    case "$profile" in
        *RepMovsbCopy*)
            repmov_copy_flags="-DMINI_SHOGI_MAILBOX_REP_MOVSB_COPY"
            ;;
    esac
    # Specialized decoder/compressor selections must come last; generic
    # BCJ/RepMovsb cases above otherwise overwrite the intended experiment.
    case "$profile" in
        *Sentinel*)
            stub_source=src/freestanding/i386_lzss_bcj_repmovsb_sentinel_start.S
            compressor=bench/compress_lzss11_sentinel.py
            ;;
    esac
    case "$profile" in
        *DirectDist*)
            stub_source=src/freestanding/i386_lzss_bcj_repmovsb_directdist_start.S
            compressor=bench/compress_lzss11_directdist.py
            ;;
    esac
    case "$profile" in
        *BCJBranch*)
            stub_source=src/freestanding/i386_lzss_bcj_branch_repmovsb_sentinel_start.S
            preprocessor=bench/x86_bcj32_branch.py
            ;;
    esac
    case "$profile" in
        *BCJBranchDirectDist*)
            stub_source=src/freestanding/i386_lzss_bcj_branch_repmovsb_directdist_start.S
            compressor=bench/compress_lzss11_directdist.py
            preprocessor=bench/x86_bcj32_branch.py
            ;;
    esac
    case "$profile" in
        *RLE*)
            stub_source=src/freestanding/i386_lzss_bcj_repmovsb_rle_start.S
            compressor=bench/compress_lzss11_rle.py
            ;;
    esac

    common_flags="
        -m32 -march=i386 -Isrc/freestanding/include -Isrc
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector
        -fno-unwind-tables -fno-asynchronous-unwind-tables
        -fno-jump-tables -fomit-frame-pointer
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE
        -DMINI_SHOGI_INPLACE_LEGAL_DROP
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
        -DSHOGI_MAX_MOVES=523
        -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START
        -DMINI_SHOGI_STARTPOS_COMPACT_TABLES
        -DMINI_SHOGI_FLAT_RANK_TESTS -DMINI_SHOGI_MAILBOX_FAST_INDEX
        -DMINI_SHOGI_LANCE_GENERIC_SLIDE
        -DMINI_SHOGI_FIXED_DROP_CAPACITY
        -DMINI_SHOGI_EQUAL_PIECE_TESTS
        -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP
        -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO
    "

    # Build the complete game body at the address where the unpacker writes it.
    if ! "$CC" -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
        -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 \
        $generated_flags $cached_flags $regabi_flags $mailbox_flags $piece_flags $nested_flags $repmov_copy_flags \
        -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
        -DMINI_SHOGI_STARTPOS_COMPACT_TABLES \
        -DMINI_SHOGI_FLAT_RANK_TESTS -DMINI_SHOGI_MAILBOX_FAST_INDEX \
        -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
        -DMINI_SHOGI_FIXED_DROP_CAPACITY \
        -DMINI_SHOGI_EQUAL_PIECE_TESTS \
        -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
        -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO \
        "$@" \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,"$body_linker_script" \
        src/tiny_binary.c src/tiny_binary_i386_start.S \
        src/position.c src/movegen.c \
        -o "$body_stage" >"$build_log" 2>&1; then
        say "I386_LZSS_BODY_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$body_stage" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_LZSS_BODY_UNDEFINED_SYMBOLS: $profile"
        printf '%s\\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    body_start=$(nm -n "$body_stage" | awk '$3 == "__image_start" { print "0x" $1; exit }')
    body_bss_start=$(nm -n "$body_stage" | awk '$3 == "__bss_start" { print "0x" $1; exit }')
    body_bss_end=$(nm -n "$body_stage" | awk '$3 == "__bss_end" { print "0x" $1; exit }')
    expected_body_start=0x00204000
    case "$profile" in
        *RawBody*) expected_body_start=0x00200040 ;;
    esac
    if [ "$body_start" != "$expected_body_start" ] || [ -z "$body_bss_start" ] || [ -z "$body_bss_end" ]; then
        say "I386_LZSS_BODY_LAYOUT_INVALID: $profile"
        nm -n "$body_stage" | tee -a "$REPORT"
        return 1
    fi

    if ! objcopy -O binary --gap-fill=0 "$body_stage" "$body_raw" \
        >"$OUT_DIR/$profile-body-objcopy.log" 2>&1; then
        say "I386_LZSS_BODY_RAW_FAILED: $profile"
        cat "$OUT_DIR/$profile-body-objcopy.log" | tee -a "$REPORT"
        return 1
    fi

    body_expected=$((body_bss_start - body_start))
    body_actual=$(bytes "$body_raw")
    if [ "$body_actual" -ne "$body_expected" ]; then
        say "I386_LZSS_BODY_RAW_SIZE_MISMATCH: $profile expected=$body_expected actual=$body_actual"
        return 1
    fi

    raw_body=0
    case "$profile" in
        *RawBody*) raw_body=1 ;;
    esac

    if [ "$raw_body" -eq 1 ]; then
        body_entry=$(nm -n "$body_stage" | awk '$3 == "_start" { print "0x" $1; exit }')
        if [ "$body_entry" != "$body_start" ]; then
            say "I386_RAW_BODY_ENTRY_MISMATCH: $profile entry=$body_entry base=$body_start"
            return 1
        fi
        if ! python3 bench/pack_raw_body_elf32.py "$body_raw" "$body_entry" \
            "$body_bss_end" "$binary" >"$OUT_DIR/$profile-pack.log" 2>&1; then
            say "I386_RAW_BODY_PACK_FAILED: $profile"
            cat "$OUT_DIR/$profile-pack.log" | tee -a "$REPORT"
            return 1
        fi
    else
        # Assemble and link the independent unpacker stub.
        if ! "$CC" -m32 -march=i386 -c "$stub_source" \
            -o "$stub_obj" >"$OUT_DIR/$profile-stub-asm.log" 2>&1; then
            say "I386_LZSS_STUB_ASSEMBLY_FAILED: $profile"
            cat "$OUT_DIR/$profile-stub-asm.log" | tee -a "$REPORT"
            return 1
        fi
        if ! "$CC" -m32 -nostdlib -static -no-pie -Wl,-m,elf_i386 \
            -Wl,-e,_start -Wl,--build-id=none \
            -Wl,-T,src/freestanding/i386-lzss-outer.ld \
            "$stub_obj" -o "$stub_stage" >"$OUT_DIR/$profile-stub-link.log" 2>&1; then
            say "I386_LZSS_STUB_LINK_FAILED: $profile"
            cat "$OUT_DIR/$profile-stub-link.log" | tee -a "$REPORT"
            return 1
        fi
        if ! objcopy -O binary --gap-fill=0 "$stub_stage" "$stub_raw" \
            >"$OUT_DIR/$profile-stub-objcopy.log" 2>&1; then
            say "I386_LZSS_STUB_RAW_FAILED: $profile"
            cat "$OUT_DIR/$profile-stub-objcopy.log" | tee -a "$REPORT"
            return 1
        fi
    
        payload_return=$(nm -n "$stub_stage" | awk '$3 == "__payload_return" { print "0x" $1; exit }')
        delta_patch=$(nm -n "$stub_stage" | awk '$3 == "__payload_delta_patch" { print "0x" $1; exit }')
        output_end_patch=$(nm -n "$stub_stage" | awk '$3 == "__output_end_patch" { print "0x" $1; exit }')
        if [ -z "$payload_return" ] || [ -z "$delta_patch" ] || [ -z "$output_end_patch" ]; then
            say "I386_LZSS_STUB_SYMBOL_MISSING: $profile"
            nm -n "$stub_stage" | tee -a "$REPORT"
            return 1
        fi
    
        case "$profile" in
            *RLE*)
                if ! python3 tests/compress_lzss11_rle_test.py \
                    >"$OUT_DIR/$profile-rle-test.log" 2>&1; then
                    say "I386_LZSS_RLE_TEST_FAILED: $profile"
                    cat "$OUT_DIR/$profile-rle-test.log" | tee -a "$REPORT"
                    return 1
                fi
                cat "$OUT_DIR/$profile-rle-test.log" | tee -a "$REPORT"
                ;;
        esac

        case "$profile" in
            *BCJBranch*)
                if ! python3 tests/x86_bcj32_branch_test.py \
                    >"$OUT_DIR/$profile-bcj-scan-test.log" 2>&1; then
                    say "I386_LZSS_BCJ_SCAN_TEST_FAILED: $profile"
                    cat "$OUT_DIR/$profile-bcj-scan-test.log" | tee -a "$REPORT"
                    return 1
                fi
                cat "$OUT_DIR/$profile-bcj-scan-test.log" | tee -a "$REPORT"
                ;;
        esac
    
        if [ -n "$preprocessor" ]; then
            compression_input="$OUT_DIR/$profile-bcj.raw"
            if ! python3 "$preprocessor" "$body_raw" "$compression_input" \
                >"$OUT_DIR/$profile-bcj.log" 2>&1; then
                say "I386_LZSS_PREPROCESS_FAILED: $profile"
                cat "$OUT_DIR/$profile-bcj.log" | tee -a "$REPORT"
                return 1
            fi
        fi
    
        if ! python3 "$compressor" "$compression_input" "$compressed" \
            >"$OUT_DIR/$profile-compress.log" 2>&1; then
            say "I386_LZSS_COMPRESS_FAILED: $profile"
            cat "$OUT_DIR/$profile-compress.log" | tee -a "$REPORT"
            return 1
        fi
    
        if ! python3 bench/pack_lzss_elf32.py "$stub_raw" "$compressed" "$body_raw" \
            "$body_bss_end" "$payload_return" "$delta_patch" "$output_end_patch" \
            "$binary" >"$OUT_DIR/$profile-pack.log" 2>&1; then
            say "I386_LZSS_PACK_FAILED: $profile"
            cat "$OUT_DIR/$profile-pack.log" | tee -a "$REPORT"
            return 1
        fi
    
    fi

    if ! python3 tests/binary_protocol_test.py "$binary" \
        >"$test_log" 2>&1; then
        say "I386_LZSS_EXECUTION_TEST_FAILED: $profile"
        cat "$test_log" | tee -a "$REPORT"
        file "$binary" 2>&1 | tee -a "$REPORT"
        readelf -lW "$binary" 2>&1 | tee -a "$REPORT" || true
        return 1
    fi

    if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
        -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_EQUAL_PIECE_TESTS \
        -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
        $piece_flags \
        tests/rules_test.c src/position.c src/movegen.c \
        src/notation.c src/history.c \
        -o "$OUT_DIR/$profile-rules-test" \
        >"$OUT_DIR/$profile-rules-build.log" 2>&1; then
        say "I386_LZSS_RULES_TEST_BUILD_FAILED: $profile"
        cat "$OUT_DIR/$profile-rules-build.log" | tee -a "$REPORT"
        return 1
    fi
    if ! "$OUT_DIR/$profile-rules-test" \
        >"$OUT_DIR/$profile-rules-test.log" 2>&1; then
        say "I386_LZSS_RULES_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-rules-test.log" | tee -a "$REPORT"
        return 1
    fi

    case "$profile" in
        *InitializedStart*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_NO_MOVE_NUMBER \
                -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS \
                $piece_flags \
                tests/initialized_start_position_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c -o "$OUT_DIR/$profile-initialized-test" \
                >"$OUT_DIR/$profile-initialized-build.log" 2>&1; then
                say "INITIALIZED_START_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-initialized-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-initialized-test" \
                >"$OUT_DIR/$profile-initialized-test.log" 2>&1; then
                say "INITIALIZED_START_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-initialized-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-initialized-test.log" | tee -a "$REPORT"
            ;;
    esac


    case "$profile" in
        *PieceSideLSB*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DMINI_SHOGI_PIECE_SIDE_LSB tests/piece_encoding_test.c \
                -o "$OUT_DIR/$profile-piece-test" \
                >"$OUT_DIR/$profile-piece-build.log" 2>&1; then
                say "PIECE_ENCODING_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-piece-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-piece-test" \
                >"$OUT_DIR/$profile-piece-test.log" 2>&1; then
                say "PIECE_ENCODING_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-piece-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-piece-test.log" | tee -a "$REPORT"
            ;;
    esac

    case "$profile" in
        *StaticStartBoard*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_STATIC_TABLE $piece_flags \
                tests/static_start_board_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c -o "$OUT_DIR/$profile-start-test" \
                >"$OUT_DIR/$profile-start-build.log" 2>&1; then
                say "I386_LZSS_STATIC_START_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-start-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-start-test" \
                >"$OUT_DIR/$profile-start-test.log" 2>&1; then
                say "I386_LZSS_STATIC_START_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-start-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-start-test.log" | tee -a "$REPORT"
            ;;
    esac

    case "$profile" in
        *CachedKings*)
            if ! "$CC" -Isrc -std=c11 -Wall -Wextra -Wpedantic \
                -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_CACHED_KINGS \
                -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
                -DMINI_SHOGI_INPLACE_LEGAL_DROP -DMINI_SHOGI_MAILBOX \
                -DMINI_SHOGI_MAILBOX_SHARED_DIRS -DMINI_SHOGI_STARTPOS_ZERO_BSS \
                -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_FLAT_RANK_TESTS \
                -DMINI_SHOGI_MAILBOX_FAST_INDEX -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
                tests/cached_king_test.c src/position.c src/movegen.c \
                src/notation.c src/history.c -o "$OUT_DIR/$profile-king-test" \
                >"$OUT_DIR/$profile-king-build.log" 2>&1; then
                say "I386_LZSS_CACHED_KING_TEST_BUILD_FAILED: $profile"
                cat "$OUT_DIR/$profile-king-build.log" | tee -a "$REPORT"
                return 1
            fi
            if ! "$OUT_DIR/$profile-king-test" \
                >"$OUT_DIR/$profile-king-test.log" 2>&1; then
                say "I386_LZSS_CACHED_KING_TEST_FAILED: $profile"
                cat "$OUT_DIR/$profile-king-test.log" | tee -a "$REPORT"
                return 1
            fi
            cat "$OUT_DIR/$profile-king-test.log" | tee -a "$REPORT"
            ;;
    esac

    if [ "$raw_body" -eq 1 ]; then
        say "I386_RAW_BODY_PROFILE: $profile"
        say "  scope: uncompressed body linked at the exact decompression target address"
        say "  bytes: $(bytes "$binary")"
        say "  body_file_bytes: $(bytes "$body_raw")"
        say "  dynamic_dependencies: none"
        say "  undefined_symbols: none"
        cat "$OUT_DIR/$profile-pack.log" | tee -a "$REPORT"
        say "  test: $(cat "$test_log")"
        say "  sha256: $(sha256sum "$binary" | awk '{print $1}')"
        say "  program_headers:"
        readelf -lW "$binary" 2>&1 | tee -a "$REPORT" || true
        say ""
        return 0
    fi

    say "I386_LZSS_PROFILE: $profile"
    say "  bytes: $(bytes "$binary")"
    say "  compressed_payload_bytes: $(bytes "$compressed")"
    say "  stub_bytes: $(bytes "$stub_raw")"
    say "  uncompressed_game_body_bytes: $(bytes "$body_raw")"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    cat "$OUT_DIR/$profile-pack.log" | tee -a "$REPORT"
    say "  test: $(cat "$test_log")"
    cat "$OUT_DIR/$profile-rules-test.log" | tee -a "$REPORT"
    say ""
}

build_freestanding_x86_64_binary_minelf_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ]; then
        return 0
    fi

    profile=BinaryProtocol-x86_64-MinELF-Oz
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    no_sections="$OUT_DIR/mini-shogi-$profile-no-sections"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 -Oz -flto -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -DMINI_SHOGI_TINY -DMINI_SHOGI_STARTPOS_ONLY \
        -DMINI_SHOGI_NO_HISTORY -DMINI_SHOGI_NO_MOVE_NUMBER \
        -DMINI_SHOGI_PACKED_MOVE -DMINI_SHOGI_BINARY_INPLACE \
        -DMINI_SHOGI_INPLACE_LEGAL_MOVE -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,src/freestanding/x86_64-minimal.ld \
        src/tiny_binary.c src/tiny_binary_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "X86_64_MINELF_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 tests/binary_protocol_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "X86_64_MINELF_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "X86_64_MINELF_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/binary_protocol_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "X86_64_MINELF_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    cp "$stripped" "$no_sections"
    if ! objcopy --strip-section-headers "$no_sections" \
        >"$OUT_DIR/$profile-objcopy.log" 2>&1; then
        say "X86_64_MINELF_SECTION_STRIP_FAILED: $profile"
        cat "$OUT_DIR/$profile-objcopy.log" | tee -a "$REPORT"
        return 1
    fi
    if ! python3 tests/binary_protocol_test.py "$no_sections" \
        >"$OUT_DIR/$profile-no-sections.test.log" 2>&1; then
        say "X86_64_MINELF_SECTION_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-no-sections.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "X86_64_MINELF_PROFILE: $profile"
    say "  scope: Linux x86-64 ABI; one PT_LOAD segment; no section-header table; standalone two-byte Shogi protocol"
    say "  unstripped_bytes: $(bytes "$binary")"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  no_section_headers_bytes: $(bytes "$no_sections")"
    say "  format: $(file -b "$no_sections" 2>/dev/null || printf 'unknown')"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  no_section_headers_sha256: $(sha256sum "$no_sections" | awk '{print $1}')"
    say "  program_headers:"
    readelf -lW "$no_sections" 2>&1 | tee -a "$REPORT"
    say ""
}

build_freestanding_i386_clang_minelf_profile()
{
    if [ "$OS" != Linux ] || [ "$ARCH" != x86_64 ] ||
       ! command -v clang >/dev/null 2>&1 ||
       ! clang --print-prog-name=ld.lld 2>/dev/null | grep -q 'ld.lld'; then
        return 0
    fi

    profile=$1
    shift
    binary="$OUT_DIR/mini-shogi-$profile"
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    no_sections="$OUT_DIR/mini-shogi-$profile-no-sections"
    build_log="$OUT_DIR/$profile.build.log"

    if ! clang --target=i386-linux-gnu -m32 -march=i386 -Isrc/freestanding/include -Isrc \
        -std=c11 -Oz -Wall -Wextra -Wpedantic \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -fno-jump-tables -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden "$@" \
        -DMINI_SHOGI_I386_SYSCALL -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY -DMINI_SHOGI_NO_HISTORY \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
        -DMINI_SHOGI_INPLACE_LEGAL_DROP \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -fuse-ld=lld \
        -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,src/freestanding/i386-minimal.ld \
        src/tiny_binary.c src/tiny_binary_i386_start.S \
        src/position.c src/movegen.c \
        -o "$binary" >"$build_log" 2>&1; then
        say "I386_CLANG_BUILD_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! python3 tests/binary_protocol_test.py "$binary" \
        >"$OUT_DIR/$profile.test.log" 2>&1; then
        say "I386_CLANG_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.test.log" | tee -a "$REPORT"
        return 1
    fi

    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        say "I386_CLANG_UNDEFINED_SYMBOLS: $profile"
        printf '%s\n' "$undefined" | tee -a "$REPORT"
        return 1
    fi

    cp "$binary" "$stripped"
    strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    if ! python3 tests/binary_protocol_test.py "$stripped" \
        >"$OUT_DIR/$profile-stripped.test.log" 2>&1; then
        say "I386_CLANG_STRIPPED_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.test.log" | tee -a "$REPORT"
        return 1
    fi

    cp "$stripped" "$no_sections"
    if ! objcopy --strip-section-headers "$no_sections" \
        >"$OUT_DIR/$profile-objcopy.log" 2>&1; then
        say "I386_CLANG_SECTION_STRIP_FAILED: $profile"
        cat "$OUT_DIR/$profile-objcopy.log" | tee -a "$REPORT"
        return 1
    fi
    if ! python3 tests/binary_protocol_test.py "$no_sections" \
        >"$OUT_DIR/$profile-no-sections.test.log" 2>&1; then
        say "I386_CLANG_NO_SECTIONS_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-no-sections.test.log" | tee -a "$REPORT"
        return 1
    fi

    say "I386_CLANG_PROFILE: $profile"
    say "  scope: Linux i386; Clang/LLD; one PT_LOAD; no section-header table; standalone two-byte Shogi protocol"
    say "  clang_version: $(clang --version | head -n 1)"
    say "  stripped_bytes: $(bytes "$stripped")"
    say "  no_section_headers_bytes: $(bytes "$no_sections")"
    say "  dynamic_dependencies: none"
    say "  undefined_symbols: none"
    say "  sha256: $(sha256sum "$no_sections" | awk '{print $1}')"
    say "  program_headers:"
    readelf -lW "$no_sections" 2>&1 | tee -a "$REPORT"
    say ""
}

build_profile()
{
    profile=$1
    shift
    binary="$OUT_DIR/mini-shogi-$profile"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 -DNDEBUG -DMINI_SHOGI_TINY "$@" $SOURCES -o "$binary" >"$build_log" 2>&1; then
        say "PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! sh tests/release_test.sh "$binary" >>"$REPORT" 2>&1; then
        say "PROFILE_TEST_FAILED: $profile"
        return 1
    fi

    unstripped=$(bytes "$binary")
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    cp "$binary" "$stripped"

    if [ "$OS" = Darwin ]; then
        if command -v strip >/dev/null 2>&1; then
            strip -S -x "$stripped" 2>/dev/null || cp "$binary" "$stripped"
        fi
    else
        if command -v strip >/dev/null 2>&1; then
            strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
        fi
    fi

    if ! sh tests/release_test.sh "$stripped" >>"$REPORT" 2>&1; then
        say "STRIPPED_PROFILE_TEST_FAILED: $profile"
        return 1
    fi

    stripped_bytes=$(bytes "$stripped")
    say "PROFILE: $profile"
    say "  unstripped_bytes: $unstripped"
    say "  stripped_bytes:   $stripped_bytes"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    if command -v sha256sum >/dev/null 2>&1; then
        say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    elif command -v shasum >/dev/null 2>&1; then
        say "  sha256: $(shasum -a 256 "$stripped" | awk '{print $1}')"
    fi
    if [ "$OS" = Darwin ] && command -v otool >/dev/null 2>&1; then
        say "  dynamic_dependencies:"
        otool -L "$binary" | sed 's/^/    /' | tee -a "$REPORT"
    elif command -v ldd >/dev/null 2>&1; then
        say "  dynamic_dependencies:"
        ldd "$binary" | sed 's/^/    /' | tee -a "$REPORT"
    fi

    if [ "$SMALLEST" -eq 0 ] || [ "$stripped_bytes" -lt "$SMALLEST" ]; then
        SMALLEST=$stripped_bytes
        SMALLEST_PROFILE=$profile
        SMALLEST_FILE=$stripped
    fi
    say ""
}

build_startpos_only_profile()
{
    profile=$1
    shift
    binary="$OUT_DIR/mini-shogi-$profile"
    build_log="$OUT_DIR/$profile.build.log"

    if ! "$CC" -Isrc -std=c11 -DNDEBUG -DMINI_SHOGI_TINY \
        -DMINI_SHOGI_STARTPOS_ONLY "$@" $SOURCES -o "$binary" \
        >"$build_log" 2>&1; then
        say "STARTPOS_PROFILE_FAILED: $profile"
        cat "$build_log" | tee -a "$REPORT"
        return 1
    fi

    if ! sh tests/release_test.sh "$binary" >"$OUT_DIR/$profile.release-test.log" 2>&1; then
        say "STARTPOS_RELEASE_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.release-test.log" | tee -a "$REPORT"
        return 1
    fi
    if ! sh tests/startpos_only_test.sh "$binary" >"$OUT_DIR/$profile.startpos-test.log" 2>&1; then
        say "STARTPOS_MOVE_REPLAY_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile.startpos-test.log" | tee -a "$REPORT"
        return 1
    fi

    unstripped=$(bytes "$binary")
    stripped="$OUT_DIR/mini-shogi-$profile-stripped"
    cp "$binary" "$stripped"
    if [ "$OS" = Darwin ]; then
        strip -S -x "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    else
        strip --strip-all "$stripped" 2>/dev/null || cp "$binary" "$stripped"
    fi

    if ! sh tests/release_test.sh "$stripped" >"$OUT_DIR/$profile-stripped.release-test.log" 2>&1; then
        say "STARTPOS_STRIPPED_RELEASE_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.release-test.log" | tee -a "$REPORT"
        return 1
    fi
    if ! sh tests/startpos_only_test.sh "$stripped" >"$OUT_DIR/$profile-stripped.startpos-test.log" 2>&1; then
        say "STARTPOS_STRIPPED_MOVE_REPLAY_TEST_FAILED: $profile"
        cat "$OUT_DIR/$profile-stripped.startpos-test.log" | tee -a "$REPORT"
        return 1
    fi

    say "REDUCED_SCOPE_PROFILE: $profile"
    say "  scope: standard start position plus legal USI move replay; arbitrary SFEN loading disabled"
    say "  unstripped_bytes: $unstripped"
    say "  stripped_bytes:   $(bytes "$stripped")"
    say "  format: $(file -b "$binary" 2>/dev/null || printf 'unknown')"
    if command -v sha256sum >/dev/null 2>&1; then
        say "  sha256: $(sha256sum "$stripped" | awk '{print $1}')"
    elif command -v shasum >/dev/null 2>&1; then
        say "  sha256: $(shasum -a 256 "$stripped" | awk '{print $1}')"
    fi
    say ""
}

build_profile O2 -O2 -Wall -Wextra -Wpedantic

build_profile Os -Os -Wall -Wextra -Wpedantic \
    -ffunction-sections -fdata-sections "$LD_GC_FLAG"
build_profile Os-Hidden -Os -Wall -Wextra -Wpedantic \
    -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
    -fmerge-all-constants "$LD_GC_FLAG"

if printf '%s' "$CC_VERSION" | grep -qi clang; then
    build_profile Oz -Oz -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections "$LD_GC_FLAG"
    build_profile Oz-Hidden -Oz -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG"
    if build_profile Oz-NoStack -Oz -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG"; then
        :
    else
        say "Oz-NoStack profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-NoStack-Packed -Oz -flto -Wall -Wextra -Wpedantic \
        -DMINI_SHOGI_PACKED_MOVE -fno-stack-protector \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG"; then
        :
    else
        say "Oz-NoStack-Packed profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-NoJump -Oz -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-jump-tables -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG"; then
        :
    else
        say "Oz-NoJump profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-NoFrame -Oz -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fomit-frame-pointer -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG"; then
        :
    else
        say "Oz-NoFrame profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-MetaTrim -Oz -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants -fno-unwind-tables \
        -fno-asynchronous-unwind-tables "$LD_GC_FLAG"; then
        :
    else
        say "Oz-MetaTrim profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-LTO -Oz -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections "$LD_GC_FLAG"; then
        :
    else
        say "Oz-LTO profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Oz-Hidden-LTO -Oz -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG"; then
        :
    else
        say "Oz-Hidden-LTO profile unavailable or did not pass its protocol smoke test."
    fi
else
    if build_profile Os-LTO -Os -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections "$LD_GC_FLAG"; then
        :
    else
        say "Os-LTO profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-Hidden-LTO -Os -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG"; then
        :
    else
        say "Os-Hidden-LTO profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-NoStack -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG" "$LD_META_FLAG"; then
        :
    else
        say "Os-NoStack profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-ELF-Min -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-plt -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG" "$LD_META_FLAG" -Wl,--hash-style=gnu -no-pie; then
        :
    else
        say "Os-ELF-Min profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-ELF-Min-Packed -Os -flto -Wall -Wextra -Wpedantic \
        -DMINI_SHOGI_PACKED_MOVE -fno-stack-protector -fno-plt \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG" \
        -Wl,--hash-style=gnu -no-pie; then
        :
    else
        say "Os-ELF-Min-Packed profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-ELF-Min-NoJump -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-plt -fno-jump-tables \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG" \
        -Wl,--hash-style=gnu -no-pie; then
        :
    else
        say "Os-ELF-Min-NoJump profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-ELF-Min-NoFrame -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-plt -fomit-frame-pointer \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG" \
        -Wl,--hash-style=gnu -no-pie; then
        :
    else
        say "Os-ELF-Min-NoFrame profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-NoUnwind -Os -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants -fno-unwind-tables \
        -fno-asynchronous-unwind-tables "$LD_GC_FLAG"; then
        :
    else
        say "Os-NoUnwind profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-LinkMeta -Os -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG"; then
        :
    else
        say "Os-LinkMeta profile unavailable or did not pass its protocol smoke test."
    fi
    if build_profile Os-MetaTrim -Os -flto -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants -fno-unwind-tables \
        -fno-asynchronous-unwind-tables "$LD_GC_FLAG" "$LD_META_FLAG"; then
        :
    else
        say "Os-MetaTrim profile unavailable or did not pass its protocol smoke test."
    fi
fi

if printf '%s' "$CC_VERSION" | grep -qi clang; then
    if [ "$OS" = Darwin ]; then
        build_startpos_play_profile StartposPlayOnly-Oz-NoStack -Oz -Wall -Wextra -Wpedantic \
            -fno-stack-protector -ffunction-sections -fdata-sections \
            -fno-ident -fvisibility=hidden -fmerge-all-constants "$LD_GC_FLAG"
        build_startpos_play_profile StartposPlayNoCount-Oz-NoStack -Oz -Wall -Wextra -Wpedantic \
            -DMINI_SHOGI_NO_MOVE_NUMBER -fno-stack-protector \
            -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
            -fmerge-all-constants "$LD_GC_FLAG"
        build_startpos_play_profile StartposPlayNoCount-Oz-LTO -Oz -flto -Wall -Wextra -Wpedantic \
            -DMINI_SHOGI_NO_MOVE_NUMBER -fno-stack-protector -fno-jump-tables \
            -fomit-frame-pointer -ffunction-sections -fdata-sections \
            -fno-ident -fvisibility=hidden -fmerge-all-constants \
            -fno-unwind-tables -fno-asynchronous-unwind-tables "$LD_GC_FLAG"

        build_startpos_only_profile StartposOnly-Oz -Oz -Wall -Wextra -Wpedantic \
            -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
            -fmerge-all-constants "$LD_GC_FLAG"
        build_startpos_only_profile StartposOnly-Oz-NoStack -Oz -Wall -Wextra -Wpedantic \
            -fno-stack-protector -ffunction-sections -fdata-sections \
            -fno-ident -fvisibility=hidden -fmerge-all-constants "$LD_GC_FLAG"
    else
        build_startpos_only_profile StartposOnly-Oz -Oz -Wall -Wextra -Wpedantic \
            -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
            -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG"
    fi
else
    build_startpos_only_profile StartposOnly-Os -Os -Wall -Wextra -Wpedantic \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG"
    build_startpos_only_profile StartposOnly-ELF-Min -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-plt -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG" "$LD_META_FLAG" -Wl,--hash-style=gnu -no-pie
    build_startpos_play_profile StartposPlayOnly-ELF-Min -Os -flto -Wall -Wextra -Wpedantic \
        -fno-stack-protector -fno-plt -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG" "$LD_META_FLAG" -Wl,--hash-style=gnu -no-pie
    build_startpos_play_profile StartposPlayNoCount-ELF-Min -Os -flto -Wall -Wextra -Wpedantic \
        -DMINI_SHOGI_NO_MOVE_NUMBER -fno-stack-protector -fno-plt \
        -ffunction-sections -fdata-sections -fno-ident -fvisibility=hidden \
        -fmerge-all-constants "$LD_GC_FLAG" "$LD_META_FLAG" \
        -Wl,--hash-style=gnu -no-pie
    build_startpos_play_profile StartposPlayNoCount-ELF-Min-NoJump -Os -flto -Wall -Wextra -Wpedantic \
        -DMINI_SHOGI_NO_MOVE_NUMBER -fno-stack-protector -fno-plt -fno-jump-tables \
        -fomit-frame-pointer -ffunction-sections -fdata-sections \
        -fno-ident -fvisibility=hidden -fmerge-all-constants \
        "$LD_GC_FLAG" "$LD_META_FLAG" -Wl,--hash-style=gnu -no-pie
fi

build_freestanding_linux_profile Freestanding-Linux-Os -Os -flto
build_freestanding_linux_profile Freestanding-Linux-Oz -Oz -flto
build_freestanding_linux_profile Freestanding-Linux-Oz-Min -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden
build_freestanding_linux_profile Freestanding-Linux-Oz-Min-RelativeDirs -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_RELATIVE_DIRECTIONS
build_freestanding_linux_profile Freestanding-Linux-Oz-Min-Mailbox -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_MAILBOX
build_freestanding_linux_profile Freestanding-Linux-Oz-Min-Mailbox-SharedDirs -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
build_freestanding_linux_profile Freestanding-Linux-Oz-Min-Mailbox-SharedDirs-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS -Wl,-N
build_freestanding_binary_profile BinaryProtocol-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wl,-N
build_freestanding_binary_profile BinaryProtocol-Inplace-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_BINARY_INPLACE -DMINI_SHOGI_INPLACE_LEGAL_MOVE \
    -DMINI_SHOGI_INPLACE_LEGAL_DROP -Wl,-N
build_freestanding_x86_64_binary_minelf_profile
build_freestanding_snapshot_profile SnapshotProtocol-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedGen-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedGen-NoAlign-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedGen-NoInline-Linux-Oz-OMagic -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -fno-inline-functions -fno-inline-small-functions -fno-inline-functions-called-once \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedInput-TrustedGen-Linux-Oz-OMagic --trusted-input-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_VALID_SNAPSHOT -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedInput-RepMovs-Linux-Oz-OMagic --trusted-input-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_VALID_SNAPSHOT \
    -DMINI_SHOGI_TRUSTED_COPY_REP -Wl,-N
build_freestanding_i386_snapshot_profile
build_freestanding_i386_usi_profile
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-FullStream
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-FullStream-GenericLance \
    -DMINI_SHOGI_LANCE_GENERIC_SLIDE
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualPieceTests \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-TableCaptureMap \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_CAPTURE_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-TablePromotionMap \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_PROMOTION_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-BothTables \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_CAPTURE_MAP \
    -DMINI_SHOGI_TABLE_PROMOTION_MAP
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS12-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS12-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-Optimal-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-NestedIndex-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-NestedIndex-RepStos-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-PieceSideLSB-RepMovsbCopy-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-PieceSideLSB-RepMovsbCopy-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-CachedKings-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-Optimal-FastGenerated-RegABI-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RegABI-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS10-BCJ-Optimal-FastGenerated-RepStos-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-Rel16-Optimal-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS16-FastGenerated-Strict-AtomicFrames
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-DirectDist-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJBranch-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJBranchDirectDist-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-RLE-FastGenerated-RepStos-RepMovsb-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-RLEControl-FastGenerated-RepStos-StaticStartBoard-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-PieceSideLSB-RepMovsbCopy-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-InitializedStart-PieceSideLSB-RepMovsbCopy-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-InitializedStart-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-LZSS-BCJ-Optimal-Sentinel-FastGenerated-RepStos-RepMovsb-StaticStartBoard-InitializedStart-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-InitializedStart-PieceSideLSB-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_lzss_profile BinaryProtocol-i386-RawBody-FastGenerated-RepStos-StaticStartBoard-InitializedStart-Strict-AtomicFrames \
    -DMINI_SHOGI_STARTPOS_STATIC_TABLE -DMINI_SHOGI_INITIALIZED_STARTPOS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-SlideInbounds \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_SLIDE_INBOUNDS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-RepStos-SlideInbounds \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_REP_STOS -DMINI_SHOGI_MAILBOX_SLIDE_INBOUNDS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-RepStos \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_REP_STOS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-RepStos-StaticStartBoard \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_REP_STOS -DMINI_SHOGI_STARTPOS_STATIC_TABLE
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-RepStos-TrackDest \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_REP_STOS -DMINI_SHOGI_MAILBOX_TRACK_DEST
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-TrackDest \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_TRACK_DEST
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-NestedIndex \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_NESTED_INDEX
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-RepStos-NestedIndex \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_MAILBOX_REP_STOS -DMINI_SHOGI_MAILBOX_NESTED_INDEX
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-CachedKings \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_CACHED_KINGS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-EqualAndTables-PackedBoard5 \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_EQUAL_PIECE_TESTS \
    -DMINI_SHOGI_TABLE_CAPTURE_MAP -DMINI_SHOGI_TABLE_PROMOTION_MAP \
    -DMINI_SHOGI_PACKED_BOARD
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-TableCaptureMap \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_CAPTURE_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-TablePromotionMap \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_PROMOTION_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-BothTables \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TABLE_CAPTURE_MAP \
    -DMINI_SHOGI_TABLE_PROMOTION_MAP
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-FixedDropCapacity-TrustedGeneratedDrops \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_FIXED_DROP_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS \
    -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE_DROPS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-TrustedGeneratedDrops \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE_DROPS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-FullStream-GenericLance-TrustedGeneratedDrops \
    -DMINI_SHOGI_LANCE_GENERIC_SLIDE -DMINI_SHOGI_TRUST_GENERATED_DROPS \
    -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE_DROPS
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-SingleDropRollback \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_DROP_SINGLE_ROLLBACK
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-DirectAttack \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_DIRECT_ATTACK
build_freestanding_i386_overlapped_profile BinaryProtocol-i386-Overlapped-Strict-AtomicFrames-GenericLance-SingleDropRollback \
    -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO -DMINI_SHOGI_LANCE_GENERIC_SLIDE \
    -DMINI_SHOGI_DROP_SINGLE_ROLLBACK
build_freestanding_i386_binary_profile
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-Oz
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TinyStart \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_I386_TINY_START
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-ZeroBSS \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-ZeroBSS-TinyStart \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-CompactTables \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-ZeroBSS-TinyStart-CompactTables \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TightSections \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TightSections-AtomicFrames \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TightSections-AtomicFrames-FlatRanks \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO \
    -DMINI_SHOGI_FLAT_RANK_TESTS
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TightSections-AtomicFrames-FastMailboxIndex \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO \
    -DMINI_SHOGI_MAILBOX_FAST_INDEX
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-StrictInputFastGenerated-TightSections-AtomicFrames-Both \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO \
    -DMINI_SHOGI_FLAT_RANK_TESTS -DMINI_SHOGI_MAILBOX_FAST_INDEX
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-Strict-FullStream-FlatRanksFastIndex-GenericLance \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_FLAT_RANK_TESTS \
    -DMINI_SHOGI_MAILBOX_FAST_INDEX -DMINI_SHOGI_LANCE_GENERIC_SLIDE
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-Strict-AtomicFrames-FlatRanksFastIndex-GenericLance \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BINARY_INPUT_PREVALIDATE \
    -DMINI_SHOGI_STARTPOS_ZERO_BSS -DMINI_SHOGI_I386_TINY_START \
    -DMINI_SHOGI_STARTPOS_COMPACT_TABLES -DMINI_SHOGI_BINARY_ATOMIC_PAIR_IO \
    -DMINI_SHOGI_FLAT_RANK_TESTS -DMINI_SHOGI_MAILBOX_FAST_INDEX \
    -DMINI_SHOGI_LANCE_GENERIC_SLIDE
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoInline \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -fno-inline-functions -fno-inline-small-functions -fno-inline-functions-called-once
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-EnumMerge \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -fshort-enums -fmerge-all-constants -fno-tree-loop-distribute-patterns
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-O1 \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -O1
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-Os \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -Os
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-O2 \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -O2
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoSwitchConversion \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -fno-tree-switch-conversion
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoIPA \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -fno-ipa-cp -fno-ipa-sra -fno-partial-inlining
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoSharedDirs \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -UMINI_SHOGI_MAILBOX_SHARED_DIRS
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoMailbox \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -UMINI_SHOGI_MAILBOX -UMINI_SHOGI_MAILBOX_SHARED_DIRS
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-NoInplace \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -UMINI_SHOGI_BINARY_INPLACE -UMINI_SHOGI_INPLACE_LEGAL_MOVE \
    -UMINI_SHOGI_INPLACE_LEGAL_DROP
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-TrustedOpponent \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_freestanding_i386_binary_minelf_profile BinaryProtocol-i386-MinELF-RegABI-TrustedOpponentAndDrop \
    -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_GENERATED_DROPS
build_freestanding_i386_clang_minelf_profile BinaryProtocol-i386-Clang-Oz
build_freestanding_i386_clang_minelf_profile BinaryProtocol-i386-Clang-LTO -flto -fuse-ld=lld
build_freestanding_snapshot_profile SnapshotProtocol-TrustedInput-RepMovs-PlainMove-Linux-Oz-OMagic --trusted-input-test --plain-move -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_VALID_SNAPSHOT \
    -DMINI_SHOGI_TRUSTED_COPY_REP -Wl,-N
build_freestanding_sfx_profile SnapshotSFX-LZSS-Linux-Oz-OMagic
build_freestanding_sfx_profile SnapshotSFX-LZ4-Linux-Oz-OMagic --lz4
build_freestanding_snapshot_profile SnapshotProtocol-TrustedInput-RepMovs-Inplace-Linux-Oz-OMagic --trusted-input-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_VALID_SNAPSHOT \
    -DMINI_SHOGI_TRUSTED_COPY_REP -DMINI_SHOGI_INPLACE_LEGAL_MOVE -Wl,-N
build_freestanding_snapshot_profile SnapshotProtocol-TrustedInput-RepMovs-DirectAttack-Linux-Oz-OMagic --trusted-input-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_TRUST_VALID_SNAPSHOT \
    -DMINI_SHOGI_TRUSTED_COPY_REP -DMINI_SHOGI_DIRECT_ATTACK -Wl,-N
build_freestanding_snapshot_profile SnapshotPacked-Strict-TrustedGen-Linux-Oz-OMagic --packed-strict-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_PACKED_SNAPSHOT -DMINI_SHOGI_TRUST_GENERATED_MOVES -Wl,-N
build_freestanding_snapshot_profile SnapshotPacked-Trusted-TrustedGen-Linux-Oz-OMagic --packed-trusted-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_PACKED_SNAPSHOT -DMINI_SHOGI_TRUST_GENERATED_MOVES \
    -DMINI_SHOGI_TRUST_VALID_SNAPSHOT -Wl,-N
build_freestanding_snapshot_profile SnapshotPacked-Strict-TrustedGen-Linux-Oz-OMagic --packed-strict-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_PACKED_SNAPSHOT -DMINI_SHOGI_TRUST_GENERATED_MOVES -Wl,-N
build_freestanding_snapshot_profile SnapshotPacked-Trusted-TrustedGen-Linux-Oz-OMagic --packed-trusted-test -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_PACKED_SNAPSHOT -DMINI_SHOGI_TRUST_GENERATED_MOVES \
    -DMINI_SHOGI_TRUST_VALID_SNAPSHOT -Wl,-N
build_freestanding_linux_profile Freestanding-Linux-Oz-Min-Mailbox-SharedDirs-NoSeparate -Oz -flto \
    -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden \
    -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
    -Wl,-z,noseparate-code

say "SMALLEST_TESTED_PROFILE: $SMALLEST_PROFILE"
say "SMALLEST_STRIPPED_BYTES: $SMALLEST"
if [ "$FREESTANDING_SMALLEST" -gt 0 ]; then
    say "SMALLEST_FREESTANDING_PROFILE: $FREESTANDING_SMALLEST_PROFILE"
    say "SMALLEST_FREESTANDING_STRIPPED_BYTES: $FREESTANDING_SMALLEST"
    say "SMALLEST_FREESTANDING_BINARY: $FREESTANDING_SMALLEST_FILE"
fi
say "SMALLEST_BINARY: $SMALLEST_FILE"
if [ "$BINARY_PROTOCOL_SMALLEST" -gt 0 ]; then
    say "SMALLEST_BINARY_PROTOCOL_PROFILE: $BINARY_PROTOCOL_SMALLEST_PROFILE"
    say "SMALLEST_BINARY_PROTOCOL_STRIPPED_BYTES: $BINARY_PROTOCOL_SMALLEST"
    say "SMALLEST_BINARY_PROTOCOL_FILE: $BINARY_PROTOCOL_SMALLEST_FILE"
fi
if [ "$SNAPSHOT_PROTOCOL_SMALLEST" -gt 0 ]; then
    say "SMALLEST_SNAPSHOT_PROTOCOL_PROFILE: $SNAPSHOT_PROTOCOL_SMALLEST_PROFILE"
    say "SMALLEST_SNAPSHOT_PROTOCOL_STRIPPED_BYTES: $SNAPSHOT_PROTOCOL_SMALLEST"
    say "SMALLEST_SNAPSHOT_PROTOCOL_FILE: $SNAPSHOT_PROTOCOL_SMALLEST_FILE"
fi
UNSTRIPPED_SMALLEST="$OUT_DIR/mini-shogi-$SMALLEST_PROFILE"
if [ "$OS" = Darwin ]; then
    if command -v size >/dev/null 2>&1; then
        say "SMALLEST_BINARY_SECTION_BREAKDOWN:"
        size -m "$SMALLEST_FILE" 2>&1 | tee -a "$REPORT"
    fi
    if command -v nm >/dev/null 2>&1; then
        say "LARGEST_SYMBOLS (unstripped Mach-O; nm sorted by size):"
        nm -S -sort=size "$UNSTRIPPED_SMALLEST" 2>/dev/null | tail -n 25 | tee -a "$REPORT"
    fi
else
    if command -v size >/dev/null 2>&1; then
        say "SMALLEST_BINARY_SECTION_BREAKDOWN:"
        size -A "$SMALLEST_FILE" 2>&1 | tee -a "$REPORT"
    fi
    if command -v nm >/dev/null 2>&1; then
        say "LARGEST_SYMBOLS (unstripped ELF; nm sorted by size):"
        nm -S --size-sort --radix=d "$UNSTRIPPED_SMALLEST" 2>/dev/null | tail -n 25 | tee -a "$REPORT"
    fi
fi
say "Note: this is a reproducible engineering measurement, not a Guinness-certified result."
say "Note: each candidate was checked with tests/release_test.sh; full rule suites run separately in CI."

if [ "$CLEAN_OUT" -eq 1 ]; then
    rm -rf "$OUT_DIR"
fi
