#!/usr/bin/env python3
"""Targeted v59 ray-stop checks: blocked and unblocked rook captures."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run

BOARD_SIZE = 130
SENTINEL = 0xC0
ROOK = 36
ENEMY_PAWN = 0xC1


def empty_board() -> bytearray:
    board = bytearray([SENTINEL] * BOARD_SIZE)
    for row in range(2, 11):
        for column in range(9):
            board[row * 10 + column] = 0
    board[86] = ROOK  # 7g
    return board


def check(path: str) -> None:
    size = Path(path).stat().st_size

    # A rook must not capture a piece beyond an intervening enemy piece.
    blocked = empty_board()
    blocked[85] = ENEMY_PAWN  # 6g: the first occupied square on the ray
    blocked[84] = ENEMY_PAWN  # 5g: must not be reachable through 6g
    out, replies, blocked_final = run(path, b"7g5g\rq\r", bytes(blocked))
    if replies:
        raise AssertionError(f"blocked rook ray was accepted; replies={replies!r}, output={out!r}")
    if tuple(blocked_final[i] for i in (86, 85, 84)) != (ROOK, ENEMY_PAWN, ENEMY_PAWN):
        raise AssertionError("blocked ray changed the source, blocker, or square beyond blocker")

    # With the intermediate square empty, the same rook capture is reachable.
    unblocked = empty_board()
    unblocked[84] = ENEMY_PAWN
    out, replies, final_board = run(path, b"7g5g\r", bytes(unblocked))
    if replies:
        raise AssertionError(f"CPU unexpectedly moved after all opposing pieces were captured: {replies!r}")
    if tuple(final_board[i] for i in (86, 84)) != (0, ROOK):
        raise AssertionError(
            f"direct rook capture failed: source={final_board[86]:#04x}, "
            f"destination={final_board[84]:#04x}, output={out!r}"
        )

    # Verify that the mailbox sentinels remain intact in both test boards.
    for label, board in (("blocked", blocked_final), ("unblocked", final_board)):
        for offset, value in enumerate(board):
            row, column = divmod(offset, 10)
            if not (2 <= row <= 10 and column < 9) and value != SENTINEL:
                raise AssertionError(f"{label} mailbox sentinel corrupted at {offset}: {value:#04x}")

    print(f"v59 capture-ray tests passed: {size} bytes ({path})")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_v59_test.py GAME.COM")
    check(sys.argv[1])
