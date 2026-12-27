#!/usr/bin/env bash
# Compare NASM optimizer modes without changing the Othello source or contract.
# Every resulting release is run against the same independent full-game oracle.
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../../.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
SRC="$ROOT/programs/othello/dos8086/othello_game_v46.asm"
ORACLE="$ROOT/programs/othello/tests/othello_game_v46_oracle.py"

printf 'NASM: '
nasm -v
printf 'Profile\tBytes\tSHA-256\n'

for profile in default O0 O1 Ox; do
    flags=()
    case "$profile" in
        default) ;;
        O0) flags=(-O0) ;;
        O1) flags=(-O1) ;;
        Ox) flags=(-Ox) ;;
    esac

    release="$TMP/othello-$profile.com"
    test_image="$TMP/othello-$profile-test.com"
    nasm "${flags[@]}" -f bin -o "$release" "$SRC"
    nasm "${flags[@]}" -DTEST_FILE_INPUT=1 -f bin -o "$test_image" "$SRC"

    # The oracle compares full games, not merely assembly success or byte count.
    python3 "$ORACLE" "$release" "$test_image"
    bytes=$(wc -c < "$release" | tr -d '[:space:]')
    hash=$(sha256sum "$release" | awk '{print $1}')
    printf '%s\t%s\t%s\n' "$profile" "$bytes" "$hash"
done
