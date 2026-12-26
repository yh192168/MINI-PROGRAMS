#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-"$ROOT/build/linux-binary-matrix"}
mkdir -p "$OUT_DIR"

COMMON="-std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections"
LINK="-nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,$ROOT/tiny/elf-x86_64.ld -s"

build_one()
{
    name=$1
    source=$2
    opts=$3
    binary="$OUT_DIR/$name"
    # Deliberate word splitting allows the profile-specific compiler flags.
    # shellcheck disable=SC2086
    "$CC" $COMMON $opts $LINK "$source" -o "$binary"
    python3 "$ROOT/tiny/minimize_elf.py" "$binary"
    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        printf '%s\n' "Undefined symbols in $name:" "$undefined" >&2
        return 1
    fi
    python3 "$ROOT/tests/binary_differential.py" "$binary"
    printf '%-34s %6s bytes  %s\n' "$name" "$(wc -c < "$binary" | tr -d '[:space:]')" "$(sha256sum "$binary" | awk '{print $1}')"
}

printf 'Compiler: '
"$CC" --version | sed -n '1p'
printf 'Binary protocol candidates (each passed the independent Othello oracle):\n'

BASE="$ROOT/tiny/linux_binary.c"
UNROLLED="$ROOT/tiny/linux_binary_unrolled.c"

build_one binary-oz "$BASE" "-Oz -flto"
build_one binary-os "$BASE" "-Os -flto"
build_one binary-o2 "$BASE" "-O2 -flto"
build_one binary-oz-no-jump-tables "$BASE" "-Oz -flto -fno-jump-tables"
build_one binary-oz-no-switch-conversion "$BASE" "-Oz -flto -fno-tree-switch-conversion"
build_one binary-oz-no-inline-small "$BASE" "-Oz -flto -fno-inline-small-functions"
build_one binary-oz-no-ipa-cp "$BASE" "-Oz -flto -fno-ipa-cp"
build_one binary-oz-no-gcse "$BASE" "-Oz -flto -fno-gcse"
build_one binary-oz-omagic "$BASE" "-Oz -flto -Wl,-N"
build_one binary-oz-nojt-omagic "$BASE" "-Oz -flto -fno-jump-tables -Wl,-N"

build_one unrolled-oz "$UNROLLED" "-Oz -flto"
build_one unrolled-oz-no-jump-tables "$UNROLLED" "-Oz -flto -fno-jump-tables"
build_one unrolled-oz-omagic "$UNROLLED" "-Oz -flto -Wl,-N"

printf '\nSorted candidates:\n'
for binary in "$OUT_DIR"/*; do
    [ -f "$binary" ] || continue
    printf '%s\t%s\n' "$(wc -c < "$binary" | tr -d '[:space:]')" "$(basename "$binary")"
done | sort -n
