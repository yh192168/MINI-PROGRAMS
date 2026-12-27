#!/usr/bin/env bash
set -u

CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-build/terminal32-matrix}
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR"/*
BEST=99999999
BEST_NAME=
BEST_FILE=

build32()
{
    name=$1
    shift
    raw="$OUT_DIR/$name.raw"
    bin="$OUT_DIR/$name"
    log="$OUT_DIR/$name.log"
    if ! "$CC" -m32 -march=i386 -Isrc "${COMMON[@]}" "$@" \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_FIRST_LEGAL_ACTION -DMINI_SHOGI_ZERO_INIT_POSITION -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-m,elf_i386 -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld \
        terminal/tiny_terminal.c terminal/start32.S src/position.c src/movegen.c \
        -o "$raw" >"$log" 2>&1; then
        printf 'BUILD_FAILED %-30s\n' "$name"
        cat "$log"
        return
    fi
    if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
        printf 'UNDEFINED_SYMBOLS %-24s\n' "$name"
        return
    fi
    cp "$raw" "$bin"
    strip --strip-all "$bin" || return
    if ! python3 terminal/minimize_elf32.py "$bin" >>"$log" 2>&1; then
        printf 'TRIM_FAILED %-32s\n' "$name"
        cat "$log"
        return
    fi
    if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
        printf 'TEST_FAILED %-31s\n' "$name"
        cat "$log"
        return
    fi
    bytes=$(wc -c < "$bin" | tr -d ' ')
    hash=$(sha256sum "$bin" | awk '{print $1}')
    printf '%-30s %6s bytes  %s\n' "$name" "$bytes" "$hash"
    if [ "$bytes" -lt "$BEST" ]; then
        BEST=$bytes
        BEST_NAME=$name
        BEST_FILE=$bin
    fi
}

COMMON=(-std=c11 -Oz -flto -fno-jump-tables -fno-tree-dominator-opts \
        -fno-tree-tail-merge -fomit-frame-pointer -fno-ident -fvisibility=hidden \
        -Wall -Wextra -Wpedantic)
printf 'Compiler: %s\n' "$("$CC" --version 2>/dev/null | head -n 1)"
printf 'Measured artifact: stripped Linux i386 ELF\n'
printf 'Every candidate runs terminal/test.py after ELF32 trimming.\n\n'

build32 i386-trusted -DMINI_SHOGI_TRUST_GENERATED_MOVES
build32 i386-mailbox10 -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10
build32 i386-table-signed -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build32 i386-table-signed-bulk -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_MAILBOX_BULK_INIT
build32 i386-table-signed-regparm3 -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build32 i386-table-signed-stack4 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build32 i386-mailbox10-table-signed -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
build32 i386-mailbox10-table-signed-bulk -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_MAILBOX_BULK_INIT
build32 i386-mailbox10-table-all -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL
build32 i386-mailbox10-table-all-bulk -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX10 -DMINI_SHOGI_MAILBOX_TABLE_ALL -DMINI_SHOGI_MAILBOX_BULK_INIT
build32 i386-single-write -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SINGLE_WRITE
build32 i386-inplace-drop -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_DROP
build32 i386-inplace-move-drop -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_INPLACE_LEGAL_MOVE -DMINI_SHOGI_INPLACE_LEGAL_DROP
build32 i386-table-signed-inplace-drop -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_MAILBOX_TABLE_SIGNED -DMINI_SHOGI_INPLACE_LEGAL_DROP

if [ -n "$BEST_FILE" ]; then
    cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal32-best"
    printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
    sha256sum "$OUT_DIR/mini-shogi-terminal32-best"
else
    printf '\nNo i386 candidate passed.\n' >&2
    exit 1
fi
