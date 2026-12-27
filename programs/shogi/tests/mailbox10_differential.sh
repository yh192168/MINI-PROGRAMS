#!/bin/sh
set -eu
CC=${CC:-cc}

tmp=${TMPDIR:-/tmp}/shogi-mailbox10-$$
mkdir -p "$tmp"
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

common="-std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc -DSHOGI_MAX_MOVES=523 -DMINI_SHOGI_PACKED_MOVE"

# Compile the independent coordinate/rank reference generator and rule engine.
$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/movegen.c -o "$tmp/ref.o"
$CC $common \
  -Dgenerate_pseudo_legal=generate_pseudo_legal_ref \
  -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_ref \
  -c src/position.c -o "$tmp/position.o"

build_variant()
{
    name=$1
    shift
    $CC $common -DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX10 \
      -DMINI_SHOGI_MAILBOX_SHARED_DIRS -DMINI_SHOGI_MAILBOX_BULK_INIT \
      -DMINI_SHOGI_MAILBOX_NEGATE_DIRS "$@" \
      -Dgenerate_pseudo_legal=generate_pseudo_legal_mailbox10 \
      -Dgenerate_pseudo_legal_drops=generate_pseudo_legal_drops_mailbox10 \
      -c src/movegen.c -o "$tmp/$name.o"
    $CC $common tests/mailbox10_differential.c \
      "$tmp/ref.o" "$tmp/$name.o" "$tmp/position.o" -o "$tmp/$name"
    "$tmp/$name"
}

# Same independent oracle for each implementation variant.
build_variant mailbox10-switch
build_variant mailbox10-table -DMINI_SHOGI_MAILBOX_TABLE
build_variant mailbox10-table-all -DMINI_SHOGI_MAILBOX_TABLE_ALL
build_variant mailbox10-table-signed -DMINI_SHOGI_MAILBOX_TABLE_SIGNED
