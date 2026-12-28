#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/.." && pwd)
CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-build/upx-elf}
mkdir -p "$OUT_DIR"
cd "$ROOT"

build_one() {
  name=$1
  shift
  raw="$OUT_DIR/$name.raw"
  bin="$OUT_DIR/$name"
  log="$OUT_DIR/$name.log"
  if ! "$@" -o "$raw" >"$log" 2>&1; then
    cat "$log" >&2
    return 1
  fi
  test -z "$(nm -u "$raw")"
  cp "$raw" "$bin"
  strip --strip-all "$bin"
  python3 terminal/minimize-elf-for-upx.py "$bin"
  readelf -l "$bin"
  python3 terminal/test.py "$bin"
  printf '%s: ' "$name"
  wc -c < "$bin" | tr -d ' '
  printf ' bytes\n'
  sha256sum "$bin"
}

# x86-64 default is the smaller measured profile (without trusted-input guards).
build_one SHOGI-X64 \
  "$CC" -Isrc -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer \
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
  -fno-unwind-tables -fno-asynchronous-unwind-tables \
  -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_STATIC_ZERO_POSITION \
  -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER \
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-x86_64-upx.ld \
  terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c

# Retain the larger experimental x86-64 trusted-input build for UPX comparison.
build_one SHOGI-X64-TRUSTED \
  "$CC" -Isrc -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer \
  -fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
  -ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
  -fno-unwind-tables -fno-asynchronous-unwind-tables \
  -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS \
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_STATIC_ZERO_POSITION \
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-x86_64-upx.ld \
  terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c

# i386 baseline versus its smaller 3,692-byte trusted-input profile.
build_one SHOGI-I386-BASE \
  "$CC" -m32 -Isrc -std=c11 -Oz -flto -fjump-tables -march=i386 \
  -fomit-frame-pointer -fno-ident -fvisibility=hidden \
  -Wall -Wextra -Wpedantic -ffreestanding -fno-builtin \
  -fno-pie -fno-stack-protector -fno-unwind-tables \
  -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_STATIC_ZERO_POSITION \
  -DMINI_SHOGI_I386 -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386-upx.ld \
  terminal/tiny_terminal.c terminal/start-i386.S src/position.c src/movegen.c

build_one SHOGI-I386 \
  "$CC" -m32 -Isrc -std=c11 -Oz -flto -fjump-tables -march=i386 \
  -fomit-frame-pointer -fno-ident -fvisibility=hidden \
  -Wall -Wextra -Wpedantic -ffreestanding -fno-builtin \
  -fno-pie -fno-stack-protector -fno-unwind-tables \
  -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections \
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_TRUST_GENERATED_DROPS \
  -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_STATIC_ZERO_POSITION \
  -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER \
  -DMINI_SHOGI_FAST_GLYPH -DMINI_SHOGI_I386 -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
  -nostdlib -static -no-pie -Wl,-e,_start \
  -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386-upx.ld \
  terminal/tiny_terminal.c terminal/start-i386.S src/position.c src/movegen.c
