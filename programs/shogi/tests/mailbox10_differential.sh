#!/bin/sh
set -eu

tmp=${TMPDIR:-/tmp}/shogi-mailbox10-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

common="-std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_PACKED_MOVE"

# Reference coordinate/rank generator.
cc $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/movegen.c -o "$tmp/ref.o"

# Ten-column, one-sentinel mailbox generator.
cc $common -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX10 \
  -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_mailbox10 \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_mailbox10 \
  -c src/movegen.c -o "$tmp/mailbox10.o"

cc $common tests/mailbox10_differential.c \
  "$tmp/ref.o" "$tmp/mailbox10.o" -o "$tmp/test"
"$tmp/test"
