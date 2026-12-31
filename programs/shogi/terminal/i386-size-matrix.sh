#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

CC="${CC:-cc}"
OUT="build/terminal-i386-matrix"
mkdir -p "$OUT"

BASE=(
  -m32 -march=i386 -nostdinc -Iterminal/i386_include -Isrc
  -std=c11 -fno-jump-tables -fomit-frame-pointer
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector
  -fno-unwind-tables -fno-asynchronous-unwind-tables
  -ffunction-sections -fdata-sections
  -DMINI_SHOGI_I386 -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DSHOGI_MAX_MOVES=523
)
LINK=(
  -m32 -nostdlib -static -no-pie -Wl,-e,_start
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld
)

BEST=999999
BEST_NAME=""
printf 'candidate\tbytes\tsha256\n' > "$OUT/summary.tsv"

build_one() {
  local name="$1"
  local opt="$2"
  shift 2
  local raw="$OUT/$name.raw"
  local bin="$OUT/$name"
  local log="$OUT/$name.log"

  printf '\n== %s (%s) ==\n' "$name" "$opt"
  if ! "$CC" "${BASE[@]}" "$opt" -flto "$@" "-Wl,-Map=$OUT/$name.map" "${LINK[@]}" \
      terminal/tiny_terminal.c terminal/start-i386.S src/position.c src/movegen.c \
      -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %s\n' "$name"
    cat "$log"
    return 1
  fi

  if [ -n "$(nm -u "$raw")" ]; then
    printf 'UNDEFINED_SYMBOLS %s\n' "$name"
    nm -u "$raw"
    return 1
  fi

  {
    printf "\\nLargest linked symbols (decimal bytes):\\n"
    nm -S --size-sort --radix=d "$raw" | tail -n 60
  } >>"$log"

  cp "$raw" "$bin"
  strip --strip-all "$bin"
  python3 terminal/verify_elf32.py "$bin" >>"$log"
  python3 terminal/minimize_elf32.py "$bin" >>"$log"
  python3 terminal/verify_elf32.py "$bin" >>"$log"
  python3 terminal/test.py "$bin" >>"$log"

  local bytes hash
  bytes="$(wc -c < "$bin" | tr -d '[:space:]')"
  hash="$(sha256sum "$bin" | awk '{print $1}')"
  printf '%s\t%s\t%s\n' "$name" "$bytes" "$hash" | tee -a "$OUT/summary.tsv"
  if [ "$bytes" -lt "$BEST" ]; then
    BEST="$bytes"
    BEST_NAME="$name"
    cp "$bin" "$OUT/best"
  fi
}

printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: i386 ELF32 ET_EXEC, one PT_LOAD, exact artifact interaction-tested\n'

build_one gcc-i386-oz-lto -Oz
build_one gcc-i386-os-lto -Os
build_one gcc-i386-oz-no-lto -Oz -fno-lto
build_one gcc-i386-oz-no-inline -Oz -fno-inline
build_one gcc-i386-oz-no-small-inline -Oz -fno-inline-small-functions
build_one gcc-i386-oz-keep-frame -Oz -fno-omit-frame-pointer
build_one gcc-i386-oz-regparm3 -Oz -mregparm=3
build_one gcc-i386-oz-no-dom -Oz -fno-tree-dominator-opts
build_one gcc-i386-oz-no-tail-merge -Oz -fno-tree-tail-merge
build_one gcc-i386-oz-jump-tables -Oz -fjump-tables
build_one gcc-i386-oz-jump-stack4 -Oz -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2
build_one gcc-i386-oz-jump-align1 -Oz -fjump-tables -falign-functions=1 -falign-jumps=1 -falign-loops=1
build_one gcc-i386-oz-jump-stack4-align1 -Oz -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -falign-functions=1 -falign-jumps=1 -falign-loops=1
build_one gcc-i386-oz-jump-regparm3 -Oz -fjump-tables -mregparm=3
build_one gcc-i386-oz-jump-no-crossjump -Oz -fjump-tables -fno-crossjumping
build_one gcc-i386-oz-jump-batch-board -Oz -fjump-tables -DMINI_SHOGI_BATCH_BOARD_OUTPUT
build_one gcc-i386-oz-jump-no-switch-conversion -Oz -fjump-tables -fno-tree-switch-conversion
build_one gcc-i386-oz-jump-no-ipa-icf -Oz -fjump-tables -fno-ipa-icf
build_one gcc-i386-oz-jump-inplace -Oz -fjump-tables -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_one gcc-i386-oz-jump-reply-inplace -Oz -fjump-tables -DMINI_SHOGI_INPLACE_LEGAL_MOVE -DMINI_SHOGI_REPLY_INPLACE
build_one gcc-i386-oz-jump-reply-direct-safe -Oz -fjump-tables -DMINI_SHOGI_REPLY_DIRECT_SAFE
build_one gcc-i386-oz-jump-direct-attack -Oz -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK
build_one gcc-i386-oz-jump-direct-inplace -Oz -fjump-tables -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_INPLACE_LEGAL_MOVE
build_one gcc-i386-oz-jump-assume-initial -Oz -fjump-tables -DMINI_SHOGI_ASSUME_INITIAL_MOVES
build_one gcc-i386-oz-jump-skip-impossible-promotion -Oz -fjump-tables -DMINI_SHOGI_SKIP_IMPOSSIBLE_PROMOTION

printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT/best"
cp "$OUT/best" "$OUT/mini-shogi-terminal-i386-best"
