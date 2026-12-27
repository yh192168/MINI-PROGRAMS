#!/usr/bin/env bash
set -u

CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-build/terminal-matrix}
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR"/*
BEST=99999999
BEST_NAME=
BEST_FILE=

build()
{
    name=$1
    shift
    raw="$OUT_DIR/$name.raw"
    bin="$OUT_DIR/$name"
    log="$OUT_DIR/$name.log"
    if ! "$CC" -Isrc "$@" \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_FIRST_LEGAL_ACTION -DMINI_SHOGI_ZERO_INIT_POSITION \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none -Wl,-N \
        terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c \
        -o "$raw" >"$log" 2>&1; then
        printf 'BUILD_FAILED %-28s\n' "$name"
        cat "$log"
        return
    fi
    if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
        printf 'UNDEFINED_SYMBOLS %-22s\n' "$name"
        return
    fi
    cp "$raw" "$bin"
    strip --strip-all "$bin" || return
    if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
        printf 'TEST_FAILED %-28s\n' "$name"
        cat "$log"
        return
    fi
    bytes=$(wc -c < "$bin" | tr -d ' ')
    hash=$(sha256sum "$bin" | awk '{print $1}')
    printf '%-28s %6s bytes  %s\n' "$name" "$bytes" "$hash"
    if [ "$bytes" -lt "$BEST" ]; then
        BEST=$bytes
        BEST_NAME=$name
        BEST_FILE=$bin
    fi
}


build_elf_min()
{
    name=$1
    shift
    raw="$OUT_DIR/$name.raw"
    bin="$OUT_DIR/$name"
    log="$OUT_DIR/$name.log"
    if ! "$CC" -Isrc "$@" \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_FIRST_LEGAL_ACTION -DMINI_SHOGI_ZERO_INIT_POSITION \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,terminal/elf-x86_64.ld \
        terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c \
        -o "$raw" >"$log" 2>&1; then
        printf 'ELF_BUILD_FAILED %-24s\n' "$name"
        cat "$log"
        return
    fi
    if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
        printf 'UNDEFINED_SYMBOLS %-22s\n' "$name"
        return
    fi
    cp "$raw" "$bin"
    strip --strip-all "$bin" || return
    if ! python3 ../othello/tiny/minimize_elf.py "$bin" >>"$log" 2>&1; then
        printf 'ELF_TRIM_FAILED %-24s\n' "$name"
        cat "$log"
        return
    fi
    if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
        printf 'ELF_TEST_FAILED %-24s\n' "$name"
        cat "$log"
        return
    fi
    bytes=$(wc -c < "$bin" | tr -d ' ')
    hash=$(sha256sum "$bin" | awk '{print $1}')
    printf '%-28s %6s bytes  %s\n' "$name" "$bytes" "$hash"
    if [ "$bytes" -lt "$BEST" ]; then
        BEST=$bytes
        BEST_NAME=$name
        BEST_FILE=$bin
    fi
}

COMMON=(-std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer \
        -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic)
printf 'Compiler: %s\n' "$("$CC" --version 2>/dev/null | head -n 1)"
printf 'Measured artifact: stripped Linux x86-64 ELF\n'
printf 'Each candidate is executed by terminal/test.py after stripping.\n\n'

build gcc-base "${COMMON[@]}"
build gcc-direct "${COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK
build gcc-inplace "${COMMON[@]}" -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build gcc-direct-inplace "${COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build gcc-no-dominator "${COMMON[@]}" -fno-tree-dominator-opts
build gcc-no-inline-small "${COMMON[@]}" -fno-inline-small-functions
build gcc-direct-inplace-no-dom "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build gcc-no-ipa-cp-no-dom "${COMMON[@]}" -fno-ipa-cp -fno-tree-dominator-opts
build gcc-no-early-inline "${COMMON[@]}" -fno-early-inlining
build gcc-no-tail-merge "${COMMON[@]}" -fno-tree-tail-merge
build gcc-no-loop-patterns "${COMMON[@]}" -fno-tree-loop-distribute-patterns
build gcc-no-ipa-clone "${COMMON[@]}" -fno-ipa-cp-clone -fno-partial-inlining
build gcc-no-inline-functions "${COMMON[@]}" -fno-inline-functions
build gcc-lto-one "${COMMON[@]}" -flto-partition=one
build_elf_min gcc-one-load "${COMMON[@]}" -fno-tree-dominator-opts
build_elf_min gcc-one-load-trusted "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-single-write "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SINGLE_WRITE
build_elf_min gcc-one-load-bulk-init "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox-table "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE
build_elf_min gcc-one-load-mailbox10-table "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE
build_elf_min gcc-one-load-mailbox-table-all "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_ALL
build_elf_min gcc-one-load-mailbox10-table-all "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL
build_elf_min gcc-one-load-mailbox10-table-all-fast "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox-table-signed "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build_elf_min gcc-one-load-mailbox-table-signed-bulk "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox10-table-signed "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build_elf_min gcc-one-load-mailbox10-table-signed-fast "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox10-table-fast "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox-table-all "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_ALL
build_elf_min gcc-one-load-mailbox10-table-all "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL
build_elf_min gcc-one-load-mailbox10-table-all-fast "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox10 "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10
build_elf_min gcc-one-load-mailbox10-bulk-init "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_BULK_INIT
build_elf_min gcc-one-load-mailbox10-inplace "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE -DMINI_SHOGI_MAILBOX10
build_elf_min gcc-one-load-mailbox10-noalign "${COMMON[@]}" -fno-tree-dominator-opts -fno-align-functions -fno-align-jumps -fno-align-labels -fno-align-loops -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10
build_elf_min gcc-one-load-shared-syscall "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_FIRST_LEGAL_ACTION -DMINI_SHOGI_SHARED_SYSCALL
build_elf_min gcc-one-load-trusted-no-tail "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-no-align "${COMMON[@]}" -fno-tree-dominator-opts -fno-align-functions -fno-align-jumps -fno-align-labels -fno-align-loops -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-no-tail-no-align "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-align-functions -fno-align-jumps -fno-align-labels -fno-align-loops -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-nosse "${COMMON[@]}" -fno-tree-dominator-opts -mno-sse -mno-sse2 -mno-mmx -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-stack8 "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -mpreferred-stack-boundary=3 -mincoming-stack-boundary=3 -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-trusted-direct "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_DIRECT_ATTACK
build_elf_min gcc-one-load-trusted-inplace "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_elf_min gcc-one-load-trusted-inplace-drop "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE -DMINI_SHOGI_INPLACE_LEGAL_DROP
build_elf_min gcc-one-load-trusted-inplace-drop-only "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_DROP
build_elf_min gcc-one-load-mailbox10-table-signed-inplace-drop "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_INPLACE_LEGAL_DROP
build_elf_min gcc-one-load-trusted-direct-inplace "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_elf_min gcc-one-load-no-tail "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge
build_elf_min gcc-one-load-no-inline-small "${COMMON[@]}" -fno-tree-dominator-opts -fno-inline-small-functions
build_elf_min gcc-one-load-no-early-inline "${COMMON[@]}" -fno-tree-dominator-opts -fno-early-inlining
build_elf_min gcc-one-load-no-ipa-cp "${COMMON[@]}" -fno-tree-dominator-opts -fno-ipa-cp
build_elf_min gcc-one-load-no-loop-patterns "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-loop-distribute-patterns
build_elf_min gcc-one-load-no-inline-functions "${COMMON[@]}" -fno-tree-dominator-opts -fno-inline-functions
build_elf_min gcc-one-load-no-tail-no-inline-small "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-inline-small-functions
build_elf_min gcc-one-load-no-tail-no-early-inline "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-early-inlining
build_elf_min gcc-one-load-no-tail-no-ipa-cp "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-ipa-cp
build_elf_min gcc-one-load-no-tail-no-loop-patterns "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-tree-loop-distribute-patterns
build_elf_min gcc-one-load-no-tail-no-inline-functions "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-inline-functions
build_elf_min gcc-one-load-no-tail-no-ipa-clone "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -fno-ipa-cp-clone -fno-partial-inlining

if command -v clang >/dev/null 2>&1; then
    CLANG_COMMON=(-std=c11 -Oz -fno-jump-tables -fomit-frame-pointer \
                  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic)
    # Clang is measured without LTO as its linker plugin availability varies.
    SAVED_CC=$CC
    CC=clang
    build clang-oz "${CLANG_COMMON[@]}"
    build clang-oz-direct "${CLANG_COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK
    build clang-oz-inplace "${CLANG_COMMON[@]}" -DMINI_SHOGI_INPLACE_LEGAL_MOVE
    build clang-oz-direct-inplace "${CLANG_COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE
    CC=$SAVED_CC
fi

if [ -n "$BEST_FILE" ]; then
    cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal-best"
    printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
    sha256sum "$OUT_DIR/mini-shogi-terminal-best"
else
    printf '\nNo candidate passed.\n' >&2
    exit 1
fi
