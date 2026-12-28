#!/usr/bin/env python3
"""Reproduce the v64 long-king-move regression against verified v63."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run

BOARD_BASE = 0x7F00
BOARD_SIZE = 130
SENTINEL = 0xFF
KING = 14


def king_only_board() -> bytes:
    board = bytearray([SENTINEL] * BOARD_SIZE)
    for row in range(2, 11):
        for column in range(9):
            board[row * 10 + column] = 0
    board[104] = KING  # 5i
    return bytes(board)


def check(v63_path: str, v64_path: str) -> None:
    fixture = king_only_board()

    _, _, good_board = run(
        v63_path, b"5i5a\rq\r", fixture,
        board_base=BOARD_BASE, board_span=256
    )
    if (good_board[104], good_board[24]) != (KING, 0):
        raise AssertionError(
            "verified v63 baseline unexpectedly accepted the long king move: "
            f"source={good_board[104]:#04x}, target={good_board[24]:#04x}"
        )

    _, _, bad_board = run(
        v64_path, b"5i5a\rq\r", fixture,
        board_base=BOARD_BASE, board_span=256
    )
    if (bad_board[104], bad_board[24]) != (0, KING):
        raise AssertionError(
            "expected v64's oversized single-step counter bug was not reproduced: "
            f"source={bad_board[104]:#04x}, target={bad_board[24]:#04x}"
        )

    print(
        f"v64 rejected as expected: v63 rejects the 5i-to-5a king move, "
        f"v64 accepts it ({Path(v64_path).stat().st_size} bytes)"
    )


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: shogi_minimal_game_v64_rejected_test.py V63.COM V64.COM")
    check(sys.argv[1], sys.argv[2])
