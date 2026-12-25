#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${DIST_DIR:-$ROOT/dist/packages}"
WORK="${PACKAGE_WORK_DIR:-${RUNNER_TEMP:-/tmp}/mini-programs-package-work}"
PYTHON="${PYTHON:-python3}"
CC="${CC:-cc}"
export PYTHON CC

rm -rf "$OUT" "$WORK"
mkdir -p "$OUT" "$WORK"

copy_project_meta() {
  local slug="$1"
  local dest="$OUT/$slug"
  mkdir -p "$dest"
  cp "$ROOT/packages/$slug/PACKAGE.md" "$dest/PACKAGE.md"
  cp "$ROOT/packages/$slug/manifest.json" "$dest/manifest.json"
  cp "$ROOT/packages/$slug/build.sh" "$dest/build.sh"
  chmod +x "$dest/build.sh"
  {
    printf 'source_commit=%s\n' "$(git -C "$ROOT" rev-parse HEAD)"
    printf 'cc=%s\n' "$("$CC" --version | sed -n '1p')"
    printf 'nasm=%s\n' "$(nasm -v 2>/dev/null || echo not-installed)"
    printf 'python=%s\n' "$("$PYTHON" --version 2>&1)"
  } > "$dest/BUILD-INFO.txt"
}

verify() {
  local file="$1" bytes="$2" sha="$3"
  local actual_bytes actual_sha
  actual_bytes="$(wc -c < "$file" | tr -d ' ')"
  actual_sha="$(sha256sum "$file" | cut -d ' ' -f1)"
  test "$actual_bytes" = "$bytes" || {
    echo "SIZE MISMATCH: $file: $actual_bytes (expected $bytes)" >&2
    exit 1
  }
  test "$actual_sha" = "$sha" || {
    echo "SHA256 MISMATCH: $file: $actual_sha (expected $sha)" >&2
    exit 1
  }
  printf '%s  %s bytes  %s\n' "$actual_sha" "$actual_bytes" "$file"
}

# 1. Shogi — 145-byte RAM-input DOS COM pseudo-legal move generator.
P="$OUT/shogi-145b"
copy_project_meta shogi-145b
mkdir -p "$P/src" "$P/tests" "$P/docs"
cp "$ROOT/programs/shogi/dos8086/shogi_ram_movegen.asm" "$P/src/"
cp "$ROOT/programs/shogi/dos8086/shogi_movegen.asm" "$P/src/"
cp "$ROOT/programs/shogi/tests/dos8086_movegen_test.py" "$P/tests/"
cp "$ROOT/programs/shogi/README.md" "$P/docs/"
cp "$ROOT/programs/shogi/docs/100-byte-target.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/shogi-ram-movegen-145b.com" 145 31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8

# 2. Calculator — 880-byte freestanding Linux x86-64 ELF.
P="$OUT/calculator-880b"
copy_project_meta calculator-880b
mkdir -p "$P/src" "$P/tests" "$P/docs"
cp "$ROOT/programs/calculator/tiny/linux_x86_64.c" "$P/src/"
cp "$ROOT/programs/othello/tiny/elf-x86_64.ld" "$P/src/"
cp "$ROOT/programs/calculator/tests/test.py" "$P/tests/"
cp "$ROOT/programs/calculator/README.md" "$P/docs/"
cp "$ROOT/programs/calculator/SPEC.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/calculator-linux-x86_64" 880 e14942f01a5eab236484fedeb0b08266ea633e0f06fa83676a0f3f434f026400

# 3. Othello — 57-byte DOS COM candidate plus 520-byte Linux binary profile.
P="$OUT/othello-57b"
copy_project_meta othello-57b
mkdir -p "$P/src" "$P/tests" "$P/docs"
cp "$ROOT/programs/othello/dos8086/othello_movegen_v23.asm" "$P/src/"
cp "$ROOT/programs/othello/tiny/linux_binary.c" "$P/src/"
cp "$ROOT/programs/othello/tiny/core.h" "$P/src/"
cp "$ROOT/programs/othello/tiny/elf-x86_64.ld" "$P/src/"
cp "$ROOT/programs/othello/tiny/minimize_elf.py" "$P/src/"
cp "$ROOT/programs/othello/tests/dos8086_test.py" "$P/tests/"
cp "$ROOT/programs/othello/tests/binary_differential.py" "$P/tests/"
cp "$ROOT/programs/othello/README.md" "$P/docs/"
cp "$ROOT/programs/othello/SPEC-BINARY.md" "$P/docs/"
cp "$ROOT/programs/othello/dos8086/README.md" "$P/docs/dos8086-README.md"
cp "$ROOT/programs/othello/dos8086/optimization-log.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/othello-v23-57b.com" 57 a9dace255df585b3bc54e92a8198babebb5804fd81037aa83124f2b85ade4b1c
verify "$P/bin/othello-linux-binary" 520 3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927

# 4. Chess — 4,248-byte freestanding FEN-to-UCI Linux ELF.
P="$OUT/chess-4248b"
copy_project_meta chess-4248b
mkdir -p "$P/reference" "$P/tiny" "$P/tests" "$P/docs" "$P/src"
cp "$ROOT/programs/chess/reference/chess.c" "$P/reference/"
cp "$ROOT/programs/chess/reference/chess.h" "$P/reference/"
cp "$ROOT/programs/chess/reference/main.c" "$P/reference/"
cp "$ROOT/programs/chess/tiny/linux_x86_64.c" "$P/tiny/"
cp "$ROOT/programs/othello/tiny/elf-x86_64.ld" "$P/src/"
cp "$ROOT/programs/chess/tests/test.c" "$P/tests/"
cp "$ROOT/programs/chess/tests/tiny_protocol_test.py" "$P/tests/"
cp "$ROOT/programs/chess/README.md" "$P/docs/"
cp "$ROOT/programs/chess/SPEC.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/chess-linux-x86_64" 4248 b0296e2c41ba3553f4bca73a15a011f931cec7b6766b0af28cebfcc2a50e3f69

# 5. Pong — 1,728-byte complete freestanding Linux terminal game.
P="$OUT/pong-1728b"
copy_project_meta pong-1728b
mkdir -p "$P/reference" "$P/tiny" "$P/tests" "$P/docs" "$P/src"
cp "$ROOT/programs/computer-game/pong/reference/pong.c" "$P/reference/"
cp "$ROOT/programs/computer-game/pong/reference/pong.h" "$P/reference/"
cp "$ROOT/programs/computer-game/pong/tiny/linux_x86_64.c" "$P/tiny/"
cp "$ROOT/programs/othello/tiny/elf-x86_64.ld" "$P/src/"
cp "$ROOT/programs/computer-game/pong/tests/test.c" "$P/tests/"
cp "$ROOT/programs/computer-game/pong/tests/tiny_terminal_test.py" "$P/tests/"
cp "$ROOT/programs/computer-game/pong/README.md" "$P/docs/"
cp "$ROOT/programs/computer-game/pong/SPEC.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/pong-linux-x86_64" 1728 6f684797446ebbc05153245a49765897b84bad04ce5f28cbb5130211113d0d3a

# 6. Standalone executable — two 512-byte BIOS boot-sector variants.
P="$OUT/standalone-512b"
copy_project_meta standalone-512b
mkdir -p "$P/src" "$P/tests" "$P/docs"
cp "$ROOT/programs/standalone-executable/boot.asm" "$P/src/"
cp "$ROOT/programs/standalone-executable/boot_bios_tty.asm" "$P/src/"
cp "$ROOT/programs/standalone-executable/tests/test_boot.py" "$P/tests/"
cp "$ROOT/programs/standalone-executable/tests/test_bios_tty.py" "$P/tests/"
cp "$ROOT/programs/standalone-executable/README.md" "$P/docs/"
cp "$ROOT/programs/standalone-executable/optimization-log.md" "$P/docs/"
(cd "$P" && ./build.sh)
verify "$P/bin/standalone-direct-vga-512b.img" 512 411a290aa089b7e8a5665cdcb36f65ee7bff92f9a040ff37dd2aa88fe9e0bad3
verify "$P/bin/standalone-bios-tty-512b.img" 512 ffcbe5ee47904ee9fa596dd7119faf9ce06352411cdb12db19369e28a33de004

# Preserve the executable bit for runnable ELF and COM binaries in the ZIPs.
for P in "$OUT"/*; do
  if [ -d "$P/bin" ]; then
    find "$P/bin" -maxdepth 1 -type f -exec chmod 755 {} +
  fi
done

# Add a self-contained checksum list to every project package.
for P in "$OUT"/*; do
  (
    cd "$P"
    find . -type f ! -name SHA256SUMS -print0 | sort -z | xargs -0 sha256sum > SHA256SUMS
  )
done

# Per-project ZIPs.
(
  cd "$OUT"
  zip -9 -X -qr YH192-MINI-PROGRAMS-Shogi-145B-v1.0.0.zip shogi-145b
  zip -9 -X -qr YH192-MINI-PROGRAMS-Calculator-880B-v1.0.0.zip calculator-880b
  zip -9 -X -qr YH192-MINI-PROGRAMS-Othello-57B-v1.0.0.zip othello-57b
  zip -9 -X -qr YH192-MINI-PROGRAMS-Chess-4248B-v1.0.0.zip chess-4248b
  zip -9 -X -qr YH192-MINI-PROGRAMS-Pong-1728B-v1.0.0.zip pong-1728b
  zip -9 -X -qr YH192-MINI-PROGRAMS-Standalone-512B-v1.0.0.zip standalone-512b
)

# One combined archive with the six unpacked, independently rebuildable packages.
mkdir -p "$WORK/all"
cp -R "$OUT/shogi-145b" "$OUT/calculator-880b" "$OUT/othello-57b" "$OUT/chess-4248b" "$OUT/pong-1728b" "$OUT/standalone-512b" "$WORK/all/"
cp "$ROOT/packages/README.md" "$WORK/all/README.md"
cp "$ROOT/packages/manifest.json" "$WORK/all/manifest.json"
cp "$ROOT/packages/RELEASE_NOTES.md" "$WORK/all/RELEASE_NOTES.md"
(
  cd "$WORK"
  zip -9 -X -qr "$OUT/YH192-MINI-PROGRAMS-All-Smallest-Candidates-v1.0.0.zip" all
)

(
  cd "$OUT"
  sha256sum ./*.zip > SHA256SUMS.txt
)
cp "$ROOT/packages/README.md" "$OUT/README.txt"
cp "$ROOT/packages/manifest.json" "$OUT/manifest.json"
cp "$ROOT/packages/RELEASE_NOTES.md" "$OUT/RELEASE_NOTES.md"

echo
echo "All six packages built and verified."
ls -lh "$OUT"/*.zip "$OUT"/SHA256SUMS.txt
