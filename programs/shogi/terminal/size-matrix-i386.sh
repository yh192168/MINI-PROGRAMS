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
  -fomit-frame-pointer -fno-ident -fvisibility=hidden
  -Wall -Wextra -Wpedantic -ffreestanding -fno-builtin
  -fno-pie -fno-stack-protector -fno-unwind-tables
  -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections
  -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS
  -DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE
  -DMINI_SHOGI_STATIC_ZERO_POSITION
  -DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH
  -DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_I386
  -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523
)
LINK=(-nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections
      -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld)
BEST=99999999
BEST_NAME=
BEST_FILE=

build() {
  local name=$1; shift
  local raw="$OUT_DIR/$name.raw" bin="$OUT_DIR/$name" log="$OUT_DIR/$name.log"
  if ! "$CC" "${COMMON[@]}" "$@" "${LINK[@]}" \
      terminal/tiny_terminal.c terminal/start-i386.S \
      src/position.c src/movegen.c -o "$raw" >"$log" 2>&1; then
    printf 'BUILD_FAILED %-32s\n' "$name"; cat "$log"; return 0
  fi
  if [ -n "$(nm -u "$raw" 2>/dev/null)" ]; then
    printf 'UNDEFINED_SYMBOLS %-24s\n' "$name"; return 0
  fi
  cp "$raw" "$bin"; strip --strip-all "$bin"
  if ! python3 terminal/minimize-elf32.py "$bin" >>"$log" 2>&1; then
    printf 'TRIM_FAILED %-34s\n' "$name"; cat "$log"; return 0
  fi
  if ! python3 terminal/test.py "$bin" >>"$log" 2>&1; then
    printf 'TEST_FAILED %-33s\n' "$name"; cat "$log"; return 0
  fi
  local bytes hash loads
  bytes=$(wc -c < "$bin" | tr -d ' ')
  hash=$(sha256sum "$bin" | awk '{print $1}')
  loads=$(readelf -l "$bin" | grep -E '^[[:space:]]*LOAD' | wc -l)
  [ "$loads" -eq 1 ] || { printf 'BAD_LOADS %s %s\n' "$name" "$loads"; return 0; }
  printf '%-32s %6s bytes  %s\n' "$name" "$bytes" "$hash"
  if [ "$bytes" -lt "$BEST" ]; then BEST=$bytes; BEST_NAME=$name; BEST_FILE=$bin; fi
}

printf 'Compiler: %s\n' "$("$CC" --version | head -n 1)"
printf 'Target: Linux i386 ELF32; same terminal source, macros and interaction tests.\n'
printf 'All candidates are stripped, section-trimmed, symbol-checked and executed.\n\n'

build gcc-i386-default
build gcc-i386-jump -fjump-tables
build gcc-i386-march386 -march=i386 -fjump-tables
build gcc-i386-trusted-inputs -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS
build gcc-i386-trusted-union -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build gcc-i386-direct-reply -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY
build gcc-i386-direct-reply-union -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build gcc-i386-static-scratch -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_SHARED_CANDIDATE_BUFFER
build gcc-i386-direct-union-fast-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-square -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_SQUARE
build gcc-i386-direct-union-fast-square-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_SQUARE -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-inplace-drop -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_INPLACE_DROP
build gcc-i386-rep-string -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REP_STRING_ROUTINES
build gcc-i386-rep-string-direct-union -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REP_STRING_ROUTINES -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build gcc-i386-dry-run -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REPLY_DRY_RUN
build gcc-i386-dry-run-union -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REPLY_DRY_RUN -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build gcc-i386-fast-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-dry-run-fast-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REPLY_DRY_RUN -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-trusted-regparm3 -march=i386 -fjump-tables -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS
build gcc-i386-trusted-direct-attack -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_ATTACK
build gcc-i386-trusted-direct-attack-fast-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_ATTACK -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-fast-square -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_FAST_SQUARE
build gcc-i386-fast-square-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_FAST_SQUARE -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-inplace-drop -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_INPLACE_DROP
build gcc-i386-inplace-drop-dry-run -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_INPLACE_DROP -DMINI_SHOGI_REPLY_DRY_RUN
build gcc-i386-trusted-stack4 -march=i386 -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS
build gcc-i386-dry-run-rep-union -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REPLY_DRY_RUN -DMINI_SHOGI_REP_STRING_ROUTINES -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER
build gcc-i386-dry-run-rep-union-glyph -march=i386 -fjump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_REPLY_DRY_RUN -DMINI_SHOGI_REP_STRING_ROUTINES -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-march486 -march=i486 -fjump-tables
build gcc-i386-Os -Os
build gcc-i386-no-lto -fno-lto
build gcc-i386-regparm3 -mregparm=3 -fjump-tables
build gcc-i386-stack4 -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fjump-tables
build gcc-i386-no-inline -fno-inline-small-functions
build gcc-i386-no-dominator -fno-tree-dominator-opts
build gcc-i386-no-tail -fno-tree-tail-merge
build gcc-i386-no-ipa-cp -fno-ipa-cp
build gcc-i386-lto-one -flto-partition=one
build gcc-i386-march386-no-dom -march=i386 -fjump-tables -fno-tree-dominator-opts
build gcc-i386-march386-no-tail -march=i386 -fjump-tables -fno-tree-tail-merge
build gcc-i386-march386-stack4 -march=i386 -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2
build gcc-i386-march386-regparm -march=i386 -fjump-tables -mregparm=3

build gcc-i386-direct-union-fast-glyph-no-align -march=i386 -fjump-tables -fno-align-functions -fno-align-jumps -fno-align-labels -fno-align-loops -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-align1 -march=i386 -fjump-tables -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-no-functions-align -march=i386 -fjump-tables -fno-align-functions -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-no-top-reorder -march=i386 -fjump-tables -fno-toplevel-reorder -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-stack4 -march=i386 -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-regparm3 -march=i386 -fjump-tables -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-stack4-regparm3 -march=i386 -fjump-tables -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-link-relax -march=i386 -fjump-tables -Wl,--relax -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-link-opt1 -march=i386 -fjump-tables -Wl,-O1 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-link-relax-opt1 -march=i386 -fjump-tables -Wl,--relax -Wl,-O1 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-no-switch-convert -march=i386 -fjump-tables -fno-tree-switch-conversion -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-no-jump-tables -march=i386 -fno-jump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-no-switch-no-jumps -march=i386 -fno-jump-tables -fno-tree-switch-conversion -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd -march=i386 -fjump-tables -mrtd -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-fastcall -march=i386 -fjump-tables -mfastcall -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-regparm3 -march=i386 -fjump-tables -mrtd -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-callused-ebx -march=i386 -fjump-tables -fcall-used-ebx -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-callused-esi -march=i386 -fjump-tables -fcall-used-esi -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-callused-edi -march=i386 -fjump-tables -fcall-used-edi -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-callused-callee-saves -march=i386 -fjump-tables -fcall-used-ebx -fcall-used-esi -fcall-used-edi -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-fastcall-stack4 -march=i386 -fjump-tables -mfastcall -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-regparm1 -march=i386 -fjump-tables -mrtd -mregparm=1 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-regparm2 -march=i386 -fjump-tables -mrtd -mregparm=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-push-args -march=i386 -fjump-tables -mrtd -mno-push-args -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-accumulate -march=i386 -fjump-tables -mrtd -maccumulate-outgoing-args -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-accumulate-regparm2 -march=i386 -fjump-tables -mrtd -maccumulate-outgoing-args -mregparm=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-jump-tables -march=i386 -mrtd -fno-jump-tables -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-switch-convert -march=i386 -fjump-tables -mrtd -fno-tree-switch-conversion -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-switch-no-jumps -march=i386 -mrtd -fno-jump-tables -fno-tree-switch-conversion -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-dominator -march=i386 -fjump-tables -mrtd -fno-tree-dominator-opts -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-no-tail-merge -march=i386 -fjump-tables -mrtd -fno-tree-tail-merge -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-tune-i386 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mtune=i386 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-tune-i486 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mtune=i486 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-tune-pentium -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mtune=pentium -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-tune-pentiumpro -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mtune=pentiumpro -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-no-peephole2 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-peephole2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-no-reorder-blocks -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-reorder-blocks -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-no-sibling-calls -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-optimize-sibling-calls -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-no-ipa-icf -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-ipa-icf -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-no-loop-patterns -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -fno-tree-loop-distribute-patterns -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-regparm3 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mregparm=3 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
build gcc-i386-direct-union-fast-glyph-rtd-stack4-regparm2 -march=i386 -fjump-tables -mrtd -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -mregparm=2 -DMINI_SHOGI_TRUST_GENERATED_DROPS -DMINI_SHOGI_TRUST_TERMINAL_INPUTS -DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER -DMINI_SHOGI_FAST_GLYPH
if [ -z "$BEST_FILE" ]; then echo "No passing candidate" >&2; exit 1; fi
cp "$BEST_FILE" "$OUT_DIR/mini-shogi-terminal-i386-best"
printf '\nBEST: %s (%s bytes)\n' "$BEST_NAME" "$BEST"
sha256sum "$OUT_DIR/mini-shogi-terminal-i386-best"
