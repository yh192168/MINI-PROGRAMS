#!/usr/bin/env bash
set -euo pipefail

CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-build/movegen-matrix}
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR"/*
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

BASE=(
  -Isrc -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector
  -fno-unwind-tables -fno-asynchronous-unwind-tables
  -ffunction-sections -fdata-sections
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_STATIC_ZERO_POSITION
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523
)
LINK=(
  -nostdlib -static -no-pie -Wl,-e,_start
  -Wl,--gc-sections -Wl,--build-id=none
  -Wl,-T,terminal/elf-x86_64.ld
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
  if ! "$CC" "${BASE[@]}" "$@" "${LINK[@]}" \
      terminal/tiny_terminal.c terminal/start.S \
      src/position.c src/movegen.c -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %-25s\n' "$name"
    cat "$log"
    return 0
  fi
  if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
    printf 'UNDEFINED_SYMBOLS %-17s\n' "$name"
    return 0
  fi
  cp "$raw" "$bin"
  strip --strip-all "$bin"
  if ! python3 ../othello/tiny/minimize_elf.py "$bin" >>"$log" 2>&1; then
    printf 'TRIM_FAILED %-21s\n' "$name"
    cat "$log"
    return 0
  fi
  if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
    printf 'TEST_FAILED %-21s\n' "$name"
    cat "$log"
    return 0
  fi
  local bytes hash
  bytes=$(wc -c < "$bin" | tr -d ' ')
  hash=$(sha256sum "$bin" | awk '{print $1}')
  printf '%-25s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then
    BEST=$bytes
    BEST_NAME=$name
    BEST_FILE=$bin
  fi
}

printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Same game logic, interface, compiler flags and terminal tests; only movegen representation changes.\n\n'
build mailbox-shared -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
build mailbox-split -DMINI_SHOGI_MAILBOX
build grid-coordinate
build grid-relative -DMINI_SHOGI_RELATIVE_DIRECTIONS

if [ -z "$BEST_FILE" ]; then
  echo "No candidate passed." >&2
  exit 1
fi
cp "$BEST_FILE" "$OUT_DIR/mini-shogi-movegen-best"
printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT_DIR/mini-shogi-movegen-best"
