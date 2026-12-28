#!/usr/bin/env bash
set -euo pipefail
CC=${CC:-clang}
OUT_DIR=${OUT_DIR:-build/clang-i386-matrix}
mkdir -p "$OUT_DIR"; rm -f "$OUT_DIR"/*
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd); cd "$ROOT"
COMMON=(
  --target=i386-unknown-linux-gnu -Isrc -std=c11 -Oz -flto
  -fomit-frame-pointer -fno-ident -fvisibility=hidden
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector
  -fno-unwind-tables -fno-asynchronous-unwind-tables
  -ffunction-sections -fdata-sections
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_STATIC_ZERO_POSITION
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_I386
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523
)
LINK=(-nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections
      -Wl,--build-id=none -fuse-ld=lld -Wl,-T,terminal/elf-i386.ld)
BEST=99999999; BEST_NAME=; BEST_FILE=
build() {
  local name=$1; shift
  local raw="$OUT_DIR/$name.raw" bin="$OUT_DIR/$name" log="$OUT_DIR/$name.log"
  if ! "$CC" "${COMMON[@]}" "$@" "${LINK[@]}" \
      terminal/tiny_terminal.c terminal/start-i386.S \
      src/position.c src/movegen.c -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %-30s\n' "$name"; cat "$log"; return 0
  fi
  cp "$raw" "$bin"; strip --strip-all "$bin"
  if ! python3 terminal/minimize-elf32.py "$bin" >>"$log" 2>&1; then
    printf 'TRIM_FAILED %-34s\n' "$name"; cat "$log"; return 0
  fi
  if [ -n "$(nm -u "$bin" 2>/dev/null)" ]; then
    printf 'UNDEFINED_SYMBOLS %-22s\n' "$name"; return 0
  fi
  if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
    printf 'TEST_FAILED %-32s\n' "$name"; cat "$log"; return 0
  fi
  local bytes hash loads
  bytes=$(wc -c < "$bin" | tr -d ' ')
  hash=$(sha256sum "$bin" | awk '{print $1}')
  loads=$(readelf -l "$bin" | grep -E '^[[:space:]]*LOAD' | wc -l)
  [ "$loads" -eq 1 ] || { printf 'BAD_LOADS %s %s\n' "$name" "$loads"; return 0; }
  printf '%-30s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then BEST=$bytes; BEST_NAME=$name; BEST_FILE=$bin; fi
}
printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: Clang Linux i386 ELF32, identical game source and test contract.\n\n'
build clang-i386-oz
build clang-i386-oz-jump -fjump-tables
build clang-i386-march386 -march=i386
build clang-i386-march386-jump -march=i386 -fjump-tables
build clang-i386-regparm3 -mregparm=3
build clang-i386-no-inline -fno-inline-functions
build clang-i386-direct-reply -march=i386 -fjump-tables -DMINI_SHOGI_DIRECT_REPLY_APPLY
build clang-i386-direct-reply-union -march=i386 -fjump-tables -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build clang-i386-dry-run -march=i386 -fjump-tables -DMINI_SHOGI_REPLY_DRY_RUN
build clang-i386-dry-run-union -march=i386 -fjump-tables -DMINI_SHOGI_REPLY_DRY_RUN -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build clang-i386-rep-string -march=i386 -fjump-tables -DMINI_SHOGI_REP_STRING_ROUTINES
build clang-i386-direct-attack -march=i386 -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK
build clang-i386-direct-attack-fast-glyph -march=i386 -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_FAST_GLYPH
build clang-i386-inplace-drop -march=i386 -fjump-tables -DMINI_SHOGI_INPLACE_DROP
if [ -z "$BEST_FILE" ]; then echo "No passing candidate" >&2; exit 1; fi
cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal-clang-i386-best"
printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT_DIR/mini-shogi-terminal-clang-i386-best"
