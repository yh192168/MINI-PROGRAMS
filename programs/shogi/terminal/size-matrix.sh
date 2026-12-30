#!/usr/bin/env bash
set -u

CC=${CC:-cc}
START_SOURCE=${START_SOURCE:-terminal/start.S}
I386_START_SOURCE=${I386_START_SOURCE:-terminal/start_i386.S}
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
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_MAILBOX_LINEAR_INDEX -DMINI_SHOGI_GLYPH_FAST -DMINI_SHOGI_PACKED_MOVE \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none -Wl,-N \
        terminal/tiny_terminal.c "$START_SOURCE" src/position.c src/movegen.c \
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
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE -DMINI_SHOGI_HAND_COUNTS_LT20 -march=i386 -DMINI_SHOGI_REPLY_PROMOTION_LOOP \
        -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,terminal/elf-x86_64.ld \
        terminal/tiny_terminal.c "$START_SOURCE" src/position.c src/movegen.c \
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

build_elf32_min()
{
    name=$1
    shift
    raw="$OUT_DIR/$name.raw"
    bin="$OUT_DIR/$name"
    log="$OUT_DIR/$name.log"
    if ! "$CC" -m32 -Isrc "$@" \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
        -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
        -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,terminal/elf-i386.ld \
        terminal/tiny_terminal.c "$I386_START_SOURCE" src/position.c src/movegen.c \
        -o "$raw" >"$log" 2>&1; then
        printf 'ELF32_BUILD_FAILED %-21s\n' "$name"
        cat "$log"
        return
    fi
    if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
        printf 'ELF32_UNDEFINED_SYMBOLS %-15s\n' "$name"
        return
    fi
    cp "$raw" "$bin"
    strip --strip-all "$bin" || return
    if ! python3 terminal/minimize_elf32.py "$bin" >>"$log" 2>&1; then
        printf 'ELF32_TRIM_FAILED %-21s\n' "$name"
        cat "$log"
        return
    fi
    if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
        printf 'ELF32_TEST_FAILED %-21s\n' "$name"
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


build_elf32_overlap_min()
{
    name=$1
    shift
    stage="$OUT_DIR/$name.stage"
    raw="$OUT_DIR/$name.raw"
    bin="$OUT_DIR/$name"
    log="$OUT_DIR/$name.log"

    if ! "$CC" -m32 -Isrc "$@" \
        -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
        -fno-unwind-tables -fno-asynchronous-unwind-tables \
        -ffunction-sections -fdata-sections \
        -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
        -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE -DMINI_SHOGI_MOVE_PROMOTE_MID -march=i386 -DMINI_SHOGI_REPLY_PROMOTION_LOOP \
        -DMINI_SHOGI_MAILBOX_LINEAR_INDEX -DMINI_SHOGI_GLYPH_FAST -DMINI_SHOGI_VALID_GLYPH_CODES -DMINI_SHOGI_REUSE_GLYPH_NAMES -DMINI_SHOGI_USE_GENERATED_MOVE_INPUT -DMINI_SHOGI_HAND_COUNTS_LT20 -DMINI_SHOGI_LINE_N_LT_CAP_MINUS_ONE -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
        -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DSHOGI_MAX_MOVES=523 \
        -nostdlib -static -no-pie -Wl,-e,_start \
        -Wl,--gc-sections -Wl,--build-id=none \
        -Wl,-T,terminal/elf-i386-overlap-stage.ld \
        terminal/tiny_terminal.c "$I386_START_SOURCE" src/position.c src/movegen.c \
        -o "$stage" >"$log" 2>&1; then
        printf 'ELF32_OVERLAP_BUILD_FAILED %-13s\n' "$name"
        cat "$log"
        return
    fi
    if [ -n "$(nm -u "$stage" 2>/dev/null)" ]; then
        printf 'ELF32_OVERLAP_UNDEFINED_SYMBOLS %-5s\n' "$name"
        nm -u "$stage" | tee -a "$log"
        return
    fi
    if ! objcopy -O binary --gap-fill=0 "$stage" "$raw" \
        >"$OUT_DIR/$name-objcopy.log" 2>&1; then
        printf 'ELF32_OVERLAP_RAW_FAILED %-16s\n' "$name"
        cat "$OUT_DIR/$name-objcopy.log"
        return
    fi

    entry=$(nm -n "$stage" | awk '$3 == "_start" { print "0x" $1; exit }')
    bss_end=$(nm -n "$stage" | awk '$3 == "__bss_end" { print "0x" $1; exit }')
    if [ -z "$entry" ] || [ -z "$bss_end" ]; then
        printf 'ELF32_OVERLAP_SYMBOL_FAILED %-12s\n' "$name"
        nm -n "$stage" | tee -a "$log"
        return
    fi
    if ! python3 terminal/pack_overlapped_elf32.py "$raw" "$entry" "$bss_end" "$bin" \
        >"$OUT_DIR/$name-pack.log" 2>&1; then
        printf 'ELF32_OVERLAP_PACK_FAILED %-13s\n' "$name"
        cat "$OUT_DIR/$name-pack.log" | tee -a "$log"
        return
    fi
    if ! python3 terminal/test.py "$bin" >"$OUT_DIR/$name-test.log" 2>&1; then
        printf 'ELF32_OVERLAP_TEST_FAILED %-13s\n' "$name"
        cat "$OUT_DIR/$name-test.log" | tee -a "$log"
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
    build_elf_min gcc-lld-shared-search "${COMMON[@]}" -fuse-ld=lld -Wl,-u,tiny_terminal_main -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
    build_elf_min gcc-lld-icf-shared-search "${COMMON[@]}" -fuse-ld=lld -Wl,-u,tiny_terminal_main -Wl,--icf=all -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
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

# Compare 32-bit Linux i386 ELF. Its 52-byte ELF header plus 32-byte
# program header save 36 fixed bytes versus ELF64; compiler output decides
# whether that fixed saving survives the 32-bit code-generation trade-off.
if "$CC" -m32 -x c -c /dev/null -o "$OUT_DIR/i386-toolchain-check.o" >/dev/null 2>&1; then
    build_elf32_min gcc-i386-oz -std=c11 -Oz -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-oz-lto -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-regparm3-lto -std=c11 -Oz -flto -mregparm=3 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-regparm3-stack4-lto -std=c11 -Oz -flto -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic

    # Test whether omitting HLT after the nonreturning Linux SYS_exit
    # call and reducing internal stack alignment combine to shrink the ELF.
    SAVED_I386_START_SOURCE=$I386_START_SOURCE
    I386_START_SOURCE=terminal/start_i386_noreturn.S
    build_elf32_min gcc-i386-nohlt-lto -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-short-enums-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fshort-enums -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-unsigned-char-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -funsigned-char -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-ebx-callused-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fcall-used-ebx -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-esi-callused-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fcall-used-esi -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-edi-callused-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fcall-used-edi -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-all-callused-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fcall-used-ebx -fcall-used-esi -fcall-used-edi -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # Keep the two-byte Move ABI but test different bitfield ordering.
    # All access remains field-based; only the bit positions change.
    build_elf32_min gcc-i386-stack4-nohlt-promote-mid-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_MOVE_PROMOTE_MID -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_min gcc-i386-stack4-nohlt-to-first-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_MOVE_TO_FIRST -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # Linux/i386-only non-canonical ELF: put the single program header at
    # file offset 32, overlapping unused section-table fields, then map the
    # loadable file from offset 52. This reduces fixed headers 84 -> 64 bytes.
    build_elf32_overlap_min gcc-i386-overlap-stack4-nohlt-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-promote-1bit-stack4-nohlt-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_MOVE_PROMOTE_1BIT -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # i386 compiler/code-generation alternatives; every candidate is linked,
    # packed, and run through the same terminal interaction test.
    build_elf32_overlap_min gcc-i386-overlap-os-lto -std=c11 -Os -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-lto-partition-one -std=c11 -Oz -flto -flto-partition=one -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-dominator-lto -std=c11 -Oz -flto -fno-tree-dominator-opts -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-ipa-cp-lto -std=c11 -Oz -flto -fno-ipa-cp -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-inline-small-lto -std=c11 -Oz -flto -fno-inline-small-functions -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-lto -std=c11 -Oz -flto -fpack-struct=1 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-2-lto -std=c11 -Oz -flto -fpack-struct=2 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-4-lto -std=c11 -Oz -flto -fpack-struct=4 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-fixed-reply-length-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_FIXED_REPLY_LENGTH -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pass-input-length-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-reuse-input-reply-buffer-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_REUSE_INPUT_REPLY_BUFFER -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-drop-pointer-scan-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_DROP_PTR_SCAN -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-drop-switch-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_DROP_SWITCH -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-line-n-lt5-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_LINE_N_LT5 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-square-unsigned-range-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_SQUARE_UNSIGNED_RANGE -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-both-length-optimizations-lto -std=c11 -Oz -flto -fpack-struct=1 -DMINI_SHOGI_FIXED_REPLY_LENGTH -DMINI_SHOGI_PASS_INPUT_LENGTH -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-no-dominator-lto -std=c11 -Oz -flto -fpack-struct=1 -fno-tree-dominator-opts -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-no-sra-lto -std=c11 -Oz -flto -fpack-struct=1 -fno-tree-sra -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-no-ter-lto -std=c11 -Oz -flto -fpack-struct=1 -fno-tree-ter -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-pack-struct-align-one-lto -std=c11 -Oz -flto -fpack-struct=1 -falign-functions=1 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # -march remains i386; vary only scheduling/tuning CPU preference.
    build_elf32_overlap_min gcc-i386-overlap-mtune-i386-lto -std=c11 -Oz -flto -march=i386 -mtune=i386 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-mtune-i486-lto -std=c11 -Oz -flto -march=i386 -mtune=i486 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-mtune-pentium-lto -std=c11 -Oz -flto -march=i386 -mtune=pentium -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-mtune-i686-lto -std=c11 -Oz -flto -march=i386 -mtune=i686 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-align-stringops-lto -std=c11 -Oz -flto -march=i386 -mno-align-stringops -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # Linker-only comparisons with the same GCC objects and overlapping ELF packer.
    build_elf32_overlap_min gcc-i386-overlap-lld-lto -std=c11 -Oz -flto -march=i386 -fuse-ld=lld -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-lld-icf-lto -std=c11 -Oz -flto -march=i386 -fuse-ld=lld -Wl,--icf=all -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-bfd-relax-lto -std=c11 -Oz -flto -march=i386 -Wl,--relax -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-regparm3-lto -std=c11 -Oz -flto -march=i386 -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-reorder-blocks-lto -std=c11 -Oz -flto -march=i386 -fno-reorder-blocks -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-reorder-functions-lto -std=c11 -Oz -flto -march=i386 -fno-reorder-functions -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-tree-sra-lto -std=c11 -Oz -flto -march=i386 -fno-tree-sra -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-tree-ter-lto -std=c11 -Oz -flto -march=i386 -fno-tree-ter -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-no-ipa-ra-lto -std=c11 -Oz -flto -march=i386 -fno-ipa-ra -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-static-buffers-lto -std=c11 -Oz -flto -march=i386 -DMINI_SHOGI_STATIC_MOVE_BUFFERS -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-align-one-lto -std=c11 -Oz -flto -falign-functions=1 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-batch-board-lto -std=c11 -Oz -flto -DMINI_SHOGI_BATCH_BOARD_OUTPUT -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    build_elf32_overlap_min gcc-i386-overlap-literal-out-stack4-nohlt-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_LITERAL_OUT -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    # Compare the rollback-based in-place legal-move commit path on i386.
    build_elf32_min gcc-i386-stack4-nohlt-inplace-lto -std=c11 -Oz -flto -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_INPLACE_LEGAL_MOVE -fno-jump-tables -fomit-frame-pointer -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
    I386_START_SOURCE=$SAVED_I386_START_SOURCE
else
    printf 'SKIP i386 matrix: GCC -m32 toolchain unavailable\n'
fi

# Test a smaller _start sequence while keeping the same C game, linker
# script, stripping, ELF trimming and interaction test.
SAVED_START_SOURCE=$START_SOURCE
START_SOURCE=terminal/start_compact.S
build_elf_min gcc-compact-start "${COMMON[@]}" \
    -DMINI_SHOGI_TRUST_GENERATED_MOVES \
    -DMINI_SHOGI_SHARE_MOVE_SEARCH \
    -DMINI_SHOGI_ASSUME_MOVE_CAPACITY
START_SOURCE=$SAVED_START_SOURCE

# Clang + LLD + the same one-load linker script. Earlier Clang probes
# used the generic linker path and therefore did not test this ELF layout.
if command -v clang >/dev/null 2>&1 && command -v ld.lld >/dev/null 2>&1; then
    SAVED_CC=$CC
    CC=clang
    CLANG_ELF_COMMON=(-std=c11 -Oz -fno-jump-tables -fomit-frame-pointer \
                      -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic)
    build_elf_min clang-lld-one-load-oz "${CLANG_ELF_COMMON[@]}" -fuse-ld=lld
    build_elf_min clang-lld-one-load-lto "${CLANG_ELF_COMMON[@]}" -flto -fuse-ld=lld
    build_elf_min clang-lld-one-load-lto-icf "${CLANG_ELF_COMMON[@]}" -flto -fuse-ld=lld -Wl,--icf=all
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
