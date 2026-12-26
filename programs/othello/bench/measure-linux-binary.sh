#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CC=${CC:-cc}
OUT_DIR=${OUT_DIR:-"$ROOT/build/linux-binary-matrix"}
mkdir -p "$OUT_DIR"

COMMON="-std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections"
LINK="-nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,$ROOT/tiny/elf-x86_64.ld -s"
SOURCE="$ROOT/tiny/linux_binary.c"

build_one()
{
    name=$1
    opts=$2
    binary="$OUT_DIR/$name"
    # Deliberate word splitting allows profile-specific compiler/linker flags.
    # shellcheck disable=SC2086
    "$CC" $COMMON $opts $LINK "$SOURCE" -o "$binary"
    python3 "$ROOT/tiny/minimize_elf.py" "$binary"
    undefined=$(nm -u "$binary" 2>/dev/null || true)
    if [ -n "$undefined" ]; then
        printf '%s\n' "Undefined symbols in $name:" "$undefined" >&2
        return 1
    fi
    python3 "$ROOT/tests/binary_differential.py" "$binary"
    printf '%-38s %6s bytes  %s\n' "$name" "$(wc -c < "$binary" | tr -d '[:space:]')" "$(sha256sum "$binary" | awk '{print $1}')"
}

printf 'Compiler: '
"$CC" --version | sed -n '1p'
printf 'Binary protocol candidates (each passed the independent Othello oracle):\n'

build_one binary-oz "-Oz -flto"
build_one binary-os "-Os -flto"
build_one binary-o2 "-O2 -flto"
build_one binary-oz-no-jump-tables "-Oz -flto -fno-jump-tables"
build_one binary-oz-no-switch-conversion "-Oz -flto -fno-tree-switch-conversion"
build_one binary-oz-no-inline-small "-Oz -flto -fno-inline-small-functions"
build_one binary-oz-no-ipa-cp "-Oz -flto -fno-ipa-cp"
build_one binary-oz-no-gcse "-Oz -flto -fno-gcse"
build_one binary-oz-omagic "-Oz -flto -Wl,-N"
build_one binary-oz-nojt-omagic "-Oz -flto -fno-jump-tables -Wl,-N"

# Alternative source-level encodings of the eight directional shifts.
build_one binary-oz-nojt-branch "-Oz -flto -fno-jump-tables -DOTHELLO_BRANCH_SHIFT"
build_one binary-oz-nojt-table "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT"
build_one binary-oz-nojt-compact-mask "-Oz -flto -fno-jump-tables -DOTHELLO_COMPACT_MASK_SHIFT"
build_one binary-oz-nojt-table-inline "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -DOTHELLO_FORCE_INLINE_SHIFT"
build_one binary-oz-nojt-table-nonvolatile "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT"
build_one binary-oz-nojt-table-no-bmi "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -mno-bmi -mno-bmi2"
build_one binary-oz-nojt-table-baseline-x64 "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -march=x86-64 -mtune=generic -mno-bmi -mno-bmi2"
build_one binary-oz-nojt-table-no-cet "-Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -fcf-protection=none"
build_one binary-oz-nojt-table-nv-baseline "-Oz -flto -fno-jump-tables -march=x86-64 -mtune=generic -mno-bmi -mno-bmi2 -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT"
build_one binary-oz-nojt-table-nv-nocet "-Oz -flto -fno-jump-tables -fcf-protection=none -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT"
build_one binary-oz-nojt-table-nv-baseline-nocet "-Oz -flto -fno-jump-tables -march=x86-64 -mtune=generic -mno-bmi -mno-bmi2 -fcf-protection=none -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT"
build_one binary-oz-nojt-table-nv-nobmi-nocet "-Oz -flto -fno-jump-tables -mno-bmi -mno-bmi2 -fcf-protection=none -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT"

# Last-mile Linux ELF experiment: store the eight direction bytes in the
# unspecified System V p_paddr field, then trim the old EOF table.
header_binary="$OUT_DIR/binary-oz-nojt-table-elf-header"
# shellcheck disable=SC2086
"$CC" $COMMON -Oz -flto -fno-jump-tables -march=x86-64 -mtune=generic \
    -mno-bmi -mno-bmi2 -fcf-protection=none \
    -DOTHELLO_TABLE_SHIFT -DOTHELLO_NONVOLATILE_INPUT \
    $LINK "$SOURCE" -o "$header_binary"
python3 "$ROOT/tiny/minimize_elf.py" "$header_binary"
python3 "$ROOT/tiny/embed_direction_table.py" "$header_binary"
undefined=$(nm -u "$header_binary" 2>/dev/null || true)
if [ -n "$undefined" ]; then
    printf '%s\n' "Undefined symbols in header-table candidate:" "$undefined" >&2
    exit 1
fi
python3 "$ROOT/tests/binary_differential.py" "$header_binary"
test "$(readelf -lW "$header_binary" | grep -c ' LOAD ')" -eq 1
printf '%-38s %6s bytes  %s\n' "binary-oz-nojt-table-elf-header" \
    "$(wc -c < "$header_binary" | tr -d '[:space:]')" \
    "$(sha256sum "$header_binary" | awk '{print $1}')"
build_one binary-oz-branch "-Oz -flto -DOTHELLO_BRANCH_SHIFT"
build_one binary-oz-table "-Oz -flto -DOTHELLO_TABLE_SHIFT"

# Combined GCC backend probes around the smallest compiler-only profile.
build_one binary-oz-nojt-no-early-inline "-Oz -flto -fno-jump-tables -fno-early-inlining"
build_one binary-oz-nojt-no-tail-merge "-Oz -flto -fno-jump-tables -fno-tree-tail-merge"
build_one binary-oz-nojt-no-dominator "-Oz -flto -fno-jump-tables -fno-tree-dominator-opts"
build_one binary-oz-nojt-no-ipa-sra "-Oz -flto -fno-jump-tables -fno-ipa-sra"
build_one binary-oz-nojt-lto-one "-Oz -flto -fno-jump-tables -flto-partition=one"
build_one binary-oz-nojt-align1 "-Oz -flto -fno-jump-tables -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1"

printf '\nSorted candidates:\n'
for binary in "$OUT_DIR"/*; do
    [ -f "$binary" ] || continue
    printf '%s\t%s\n' "$(wc -c < "$binary" | tr -d '[:space:]')" "$(basename "$binary")"
done | sort -n

printf '\nSelected 424-byte image disassembly and ELF headers:\n'
dd if="$OUT_DIR/binary-oz-table" of="$OUT_DIR/selected-code.bin" bs=1 skip=120 status=none
objdump -D -b binary -m i386:x86-64 --adjust-vma=0x400078 "$OUT_DIR/selected-code.bin"
readelf -h -lW "$OUT_DIR/binary-oz-table"
