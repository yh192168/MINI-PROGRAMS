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
build_elf_min gcc-one-load-no-tail "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge
build_elf_min gcc-one-load-trust-generated "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES
build_elf_min gcc-one-load-shared-move-search "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-one-load-shared-search-default "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-proven-capacity "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY
build_elf_min gcc-shared-search-mailbox-memset "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT
build_elf_min gcc-shared-search-zeroed-startpos "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_ZEROED_STORAGE
build_elf_min gcc-shared-search-static-startpos "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STATIC_START_POSITION
build_elf_min gcc-shared-search-sparse-startpos "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_SPARSE_BSS
build_elf_min gcc-sparse-startpos-assume-elf-stack "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_SPARSE_BSS -DMINI_SHOGI_ASSUME_ELF_STACK_ALIGNMENT
build_elf_min gcc-shared-search-sparse-startpos-memset-pawns "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_SPARSE_BSS_MEMSET
build_elf_min gcc-shared-search-startpos-board-image "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_ZEROED_STORAGE -DMINI_SHOGI_STARTPOS_BOARD_IMAGE
build_elf_min gcc-shared-search-zeroed-startpos-memcpy-rows "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_STARTPOS_ZEROED_STORAGE -DMINI_SHOGI_MAILBOX_MEMCPY_ROWS
build_elf_min gcc-shared-search-mailbox-memset-memcpy-rows "${COMMON[@]}" -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT -DMINI_SHOGI_MAILBOX_MEMCPY_ROWS
build_elf_min gcc-one-load-shared-search-no-dom "${COMMON[@]}" -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-one-load-shared-search-no-tail "${COMMON[@]}" -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-one-load-shared-search-inplace "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_elf_min gcc-shared-search-no-ipa-cp "${COMMON[@]}" -fno-ipa-cp -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-no-inline-small "${COMMON[@]}" -fno-inline-small-functions -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-no-early-inline "${COMMON[@]}" -fno-early-inlining -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-no-loop-patterns "${COMMON[@]}" -fno-tree-loop-distribute-patterns -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-no-ipa-clone "${COMMON[@]}" -fno-ipa-cp-clone -fno-partial-inlining -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-no-inline-fns "${COMMON[@]}" -fno-inline-functions -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
build_elf_min gcc-shared-search-whole-program "${COMMON[@]}" -fwhole-program -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
if command -v ld.lld >/dev/null 2>&1; then
    build_elf_min gcc-lld-shared-search "${COMMON[@]}" -fuse-ld=lld -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
    build_elf_min gcc-lld-icf-shared-search "${COMMON[@]}" -fuse-ld=lld -Wl,--icf=all -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
fi
build_elf_min gcc-one-load-trust-generated-inplace "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_elf_min gcc-one-load-trust-generated-batched-board "${COMMON[@]}" -fno-tree-dominator-opts -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_BATCH_BOARD_OUTPUT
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
    printf "\nClang compiler: %s\n" "$(clang --version 2>/dev/null | head -n 1)"
    if command -v ld.lld >/dev/null 2>&1; then
        printf "LLD linker: %s\n" "$(ld.lld --version 2>/dev/null | head -n 1)"
    else
        printf "LLD linker: not installed (Clang LTO profiles skipped)\n"
    fi
    CLANG_COMMON=(-std=c11 -Oz -fno-jump-tables -fomit-frame-pointer \
                  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic)
    SAVED_CC=$CC
    CC=clang
    # First compare the same pre-link flags as the existing GCC matrix.
    build clang-oz "${CLANG_COMMON[@]}"
    build clang-oz-direct "${CLANG_COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK
    build clang-oz-inplace "${CLANG_COMMON[@]}" -DMINI_SHOGI_INPLACE_LEGAL_MOVE
    build clang-oz-direct-inplace "${CLANG_COMMON[@]}" -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE

    # Then measure the same one-load ELF contract as the 4,144-byte release.
    build_elf_min clang-one-load "${CLANG_COMMON[@]}"
    build_elf_min clang-one-load-trusted-generated "${CLANG_COMMON[@]}" \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES
    build_elf_min clang-one-load-shared-search "${CLANG_COMMON[@]}" \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
    build_elf_min clang-one-load-shared-capacity "${CLANG_COMMON[@]}" \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
        -DMINI_SHOGI_ASSUME_MOVE_CAPACITY
    build_elf_min clang-one-load-shared-capacity-mailbox-memset "${CLANG_COMMON[@]}" \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
        -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT
    build_elf_min clang-one-load-shared-capacity-zeroed-startpos "${CLANG_COMMON[@]}" \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
        -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_MAILBOX_MEMSET_INIT \
        -DMINI_SHOGI_STARTPOS_ZEROED_STORAGE

    # LLVM LTO is a separate profile requiring the LLD linker plugin.
    if command -v ld.lld >/dev/null 2>&1; then
        build_elf_min clang-lto-shared-search "${CLANG_COMMON[@]}" \
            -flto -fuse-ld=lld -DMINI_SHOGI_TRUST_GENERATED_MOVES \
            -DMINI_SHOGI_SHARE_MOVE_SEARCH
        build_elf_min clang-lto-shared-capacity "${CLANG_COMMON[@]}" \
            -flto -fuse-ld=lld -DMINI_SHOGI_TRUST_GENERATED_MOVES \
            -DMINI_SHOGI_SHARE_MOVE_SEARCH -DMINI_SHOGI_ASSUME_MOVE_CAPACITY
    else
        printf 'SKIP clang-lto: ld.lld not installed\n'
    fi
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
