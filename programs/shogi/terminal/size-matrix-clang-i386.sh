#!/usr/bin/env bash
set -euo pipefail

CC=${CC:-clang}
OUT_DIR=${OUT_DIR:-build/clang-i386-matrix}
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR"/*
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

COMMON=(
  --target=i386-unknown-linux-gnu -Isrc -std=c11 -Oz
  -fomit-frame-pointer -fno-ident -fvisibility=hidden
  -ffreestanding -fno-builtin -fno-pic -fno-stack-protector
  -fno-unwind-tables -fno-asynchronous-unwind-tables
  -ffunction-sections -fdata-sections
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_I386 -DSHOGI_MAX_MOVES=523
)
LINK=(
  -nostdlib -static -no-pie -Wl,-e,_start
  -Wl,--gc-sections -Wl,--build-id=none
  -fuse-ld=lld -Wl,-T,terminal/elf-i386.ld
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
    printf 'BUILD_FAILED %-30s\n' "$name"
    cat "$log"
    return 0
  fi
  cp "$raw" "$bin"
  strip --strip-all "$bin"
  if ! python3 terminal/minimize-elf32.py "$bin" >>"$log" 2>&1; then
    printf 'ELF_TRIM_FAILED %-26s\n' "$name"
    cat "$log"
    return 0
  fi
  if [ -n "$(nm -u "$bin" 2>/dev/null)" ]; then
    printf 'UNDEFINED_SYMBOLS %-22s\n' "$name"
    return 0
  fi
  if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
    printf 'TEST_FAILED %-30s\n' "$name"
    cat "$log"
    return 0
  fi
  local bytes hash loads
  bytes=$(wc -c < "$bin" | tr -d ' ')
  hash=$(sha256sum "$bin" | awk '{print $1}')
  loads=$(readelf -l "$bin" | grep -E '^[[:space:]]*LOAD' | wc -l)
  if [ "$loads" -ne 1 ]; then
    printf 'BAD_LOAD_SEGMENTS %-22s %s\n' "$name" "$loads"
    return 0
  fi
  printf '%-30s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then
    BEST=$bytes
    BEST_NAME=$name
    BEST_FILE=$bin
  fi
}

printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: Linux i386 ELF32; same C sources, move rules, and terminal tests as GCC profiles.\n'
printf 'All candidates are stripped, ELF32 section metadata is removed, and the binary is executed.\n\n'

build clang-oz
build clang-oz-lto -flto
build clang-oz-lto-jump -flto -fjump-tables
build clang-os-lto -Os -flto
build clang-386-lto -march=i386 -flto
build clang-486-lto -march=i486 -flto
build clang-regparm3-lto -mregparm=3 -flto
build clang-regparm3-jump-lto -mregparm=3 -fjump-tables -flto
build clang-no-inline-small-lto -fno-inline-functions -flto

if [ -n "$BEST_FILE" ]; then
  cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal-clang-i386-best"
  printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
  sha256sum "$OUT_DIR/mini-shogi-terminal-clang-i386-best"
else
  printf '\nNo candidate passed.\n' >&2
  exit 1
fi
