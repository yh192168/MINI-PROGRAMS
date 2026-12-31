#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

CC="${CC:-clang}"
OUT="build/terminal-i386-clang-matrix"
mkdir -p "$OUT"

BASE=(
  -m32 -march=i386 -nostdinc -Iterminal/i386_include -Isrc
  -std=c11 -Oz -flto -fomit-frame-pointer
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
  -fuse-ld=lld -m32 -nostdlib -static -no-pie -Wl,-e,_start
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld
)

BEST=999999
BEST_NAME=""
printf 'candidate\tbytes\tsha256\n' > "$OUT/summary.tsv"

build_one() {
  local name="$1"
  shift
  local raw="$OUT/$name.raw"
  local bin="$OUT/$name"
  local log="$OUT/$name.log"

  printf '\n== %s ==\n' "$name"
  if ! "$CC" "${BASE[@]}" "$@" "-Wl,-Map=$OUT/$name.map" "${LINK[@]}" \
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
ld.lld --version
printf 'Target: i386 ELF32 ET_EXEC, one PT_LOAD, exact artifact interaction-tested\n'

# Compare compiler code generation with the same C sources, target ABI,
# linker script, runtime boundary, and post-link tests as the GCC matrix.
build_one clang-i386-oz-no-jump-tables -fno-jump-tables
build_one clang-i386-oz-jump-tables -fjump-tables
build_one clang-i386-oz-jump-direct-safe -fjump-tables -DMINI_SHOGI_REPLY_DIRECT_SAFE
build_one clang-i386-oz-no-lto -fno-lto
build_one clang-i386-os-jump-direct-safe -Os -fjump-tables -DMINI_SHOGI_REPLY_DIRECT_SAFE
build_one clang-i386-oz-no-inline-direct-safe -fno-inline -fjump-tables -DMINI_SHOGI_REPLY_DIRECT_SAFE

printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT/best"
cp "$OUT/best" "$OUT/mini-shogi-terminal-i386-clang-best"
