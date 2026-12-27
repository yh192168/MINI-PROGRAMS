#!/bin/sh
set -eu
CC=${CC:-cc}

tmp=${TMPDIR:-/tmp}/shogi-mailbox10-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

common="-std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_PACKED_MOVE"

# Reference coordinate/rank generator.
$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/movegen.c -o "$tmp/ref.o"

$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/position.c -o "$tmp/position.o"

# Ten-column, one-sentinel mailbox generator.
$CC $common -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX10 \
  -DMINI_SHOGI_MAILBOX_SHARED_DIRS -DMINI_SHOGI_MAILBOX_BULK_INIT -DMINI_SHOGI_MAILBOX_NEGATE_DIRS -DMINI_SHOGI_MAILBOX_TABLE \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_mailbox10 \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_mailbox10 \
  -c src/movegen.c -o "$tmp/mailbox10.o"

$CC $common tests/mailbox10_differential.c \
  "$tmp/ref.o" "$tmp/mailbox10.o" "$tmp/position.o" -o "$tmp/test"
"$tmp/test"
