#!/usr/bin/env bash
set -euo pipefail

CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-build/i386-matrix}
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR"/*
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

COMMON=(
  -m32 -Isrc -std=c11 -Oz -flto -fno-jump-tables
  -fno-tree-dominator-opts -fno-tree-tail-merge -fomit-frame-pointer
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector
  -fno-unwind-tables -fno-asynchronous-unwind-tables
  -ffunction-sections -fdata-sections
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_I386 -DSHOGI_MAX_MOVES=523
)
LINK=(
  -nostdlib -static -no-pie -Wl,-e,_start
  -Wl,--gc-sections -Wl,--build-id=none
  -Wl,-T,terminal/elf-i386.ld
)
BEST=99999999
BEST_NAME=
BEST_FILE=

build() {
  local name=$1
  shift
  local raw="$OUT_DIR/$name.raw"
  local bin="$OUT_DIR/$name"
  local log="$OUT_DIR/$name.log"
  if ! "$CC" "${COMMON[@]}" "$@" "${LINK[@]}" \
    terminal/tiny_terminal.c terminal/start-i386.S \
    src/position.c src/movegen.c -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %-34s\n' "$name"
    cat "$log"
    return 0
  fi
  if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
    printf 'UNDEFINED_SYMBOLS %-28s\n' "$name"
    return 0
  fi
  cp "$raw" "$bin"
  strip --strip-all "$bin"
  if ! python3 terminal/minimize-elf32.py "$bin" >>"$log" 2>&1; then
    printf 'ELF_TRIM_FAILED %-30s\n' "$name"
    cat "$log"
    return 0
  fi
  if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
    printf 'TEST_FAILED %-34s\n' "$name"
    cat "$log"
    return 0
  fi
  local bytes hash loads
  bytes=$(wc -c < "$bin" | tr -d ' ')
  hash=$(sha256sum "$bin" | awk '{print $1}')
  loads=$(readelf -l "$bin" | grep -E '^[[:space:]]*LOAD' | wc -l)
  if [ "$loads" -ne 1 ]; then
    printf 'BAD_LOAD_SEGMENTS %-26s %s\n' "$name" "$loads"
    return 0
  fi
  printf '%-34s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then
    BEST=$bytes
    BEST_NAME=$name
    BEST_FILE=$bin
  fi
}

printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: Linux i386 ELF32, same standard-start text-only Shogi rules and interface\n'
printf 'Every candidate is stripped, section-header-trimmed, symbol-checked, and executed.\n\n'

build gcc-i386-baseline
build gcc-i386-Os -Os
build gcc-i386-no-lto -fno-lto
build gcc-i386-jump-tables -fjump-tables
build gcc-i386-tree-dominator -ftree-dominator-opts
build gcc-i386-tree-tail-merge -ftree-tail-merge
build gcc-i386-no-inline-small -fno-inline-small-functions
build gcc-i386-no-ipa-cp -fno-ipa-cp
build gcc-i386-lto-one -flto-partition=one
build gcc-i386-regparm3 -mregparm=3
build gcc-i386-regparm3-stack4 -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2
build gcc-i386-stack4 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2
build gcc-i386-386 -march=i386
build gcc-i386-486 -march=i486
build gcc-i386-586 -march=i586
build gcc-i386-no-simd -mno-sse -mno-sse2 -mno-mmx -mno-80387
build gcc-i386-386-jump -march=i386 -fjump-tables
build gcc-i386-486-jump -march=i486 -fjump-tables
build gcc-i386-regparm3-jump -mregparm=3 -fjump-tables
build gcc-i386-stack4-jump -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fjump-tables
build gcc-i386-regparm3-stack4-jump -mregparm=3 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fjump-tables
build gcc-i386-tree-dominator-jump -ftree-dominator-opts -fjump-tables
build gcc-i386-tree-tail-jump -ftree-tail-merge -fjump-tables

if [ -n "$BEST_FILE" ]; then
  cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal-i386-best"
  printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
  sha256sum "$OUT_DIR/mini-shogi-terminal-i386-best"
else
  printf '\nNo candidate passed.\n' >&2
  exit 1
fi
