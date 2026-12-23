#!/usr/bin/env python3
import subprocess
import sys

PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, KING = range(1, 9)
WHITE = 16


def fail(message: str) -> None:
    raise SystemExit(message)


def start_snapshot(side: int = 0) -> bytes:
    board = bytearray(81)
    back = [LANCE, KNIGHT, SILVER, GOLD, KING, GOLD, SILVER, KNIGHT, LANCE]
    for file, kind in enumerate(back):
        board[file] = WHITE + kind
        board[72 + file] = kind
        board[2 * 9 + file] = WHITE + PAWN
        board[6 * 9 + file] = PAWN
    board[9 + 1] = WHITE + ROOK
    board[9 + 7] = WHITE + BISHOP
    board[7 * 9 + 1] = BISHOP
    board[7 * 9 + 7] = ROOK
    hands = bytes(14)
    return bytes(board) + hands + bytes((side,))


def request(engine: str, snapshots: list[bytes]) -> list[bytes]:
    for item in snapshots:
        if len(item) != 96:
            raise ValueError("each position snapshot must be 96 bytes")
    result = subprocess.run(
        [engine],
        input=b"".join(snapshots),
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
        timeout=5,
    )
    if result.returncode != 0:
        fail(f"snapshot engine exited {result.returncode}: {result.stderr!r}")
    if len(result.stdout) != 2 * len(snapshots):
        fail(f"expected {2 * len(snapshots)} output bytes, got {len(result.stdout)}")
    return [result.stdout[i:i + 2] for i in range(0, len(result.stdout), 2)]


def main(engine: str) -> None:
    black = start_snapshot(0)
    white = start_snapshot(1)

    # Wrong side-to-move value and missing material must be rejected.
    bad_side = bytearray(black)
    bad_side[95] = 2
    bad_material = bytearray(black)
    bad_material[2 * 9] = 0

    replies = request(engine, [black, white, bytes(bad_side), bytes(bad_material)])
    if replies[0] != bytes((54, 45)):
        fail(f"unexpected first Black move: {replies[0]!r}")
    if replies[1] != bytes((0, 9)):
        fail(f"unexpected first White move: {replies[1]!r}")
    if replies[2] != b"\xfe\xff" or replies[3] != b"\xfe\xff":
        fail(f"invalid snapshots were not rejected: {replies[2:]!r}")

    print("Freestanding snapshot protocol tests passed.")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-snapshot")
