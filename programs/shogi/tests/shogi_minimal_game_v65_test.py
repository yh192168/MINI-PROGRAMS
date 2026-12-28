#!/usr/bin/env python3
"""Verify v65 signed-boundary scan termination in a high DOS segment offset."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run

BOARD_BASE = 0x7F00
BOARD_SIZE = 130
SENTINEL = 0xFF
ROOK = 36
ENEMY_PAWN = 0xFE


def empty_board() -> bytearray:
    board = bytearray([SENTINEL] * BOARD_SIZE)
    for row in range(2, 11):
        for column in range(9):
            board[row * 10 + column] = 0
    board[86] = ROOK
    return board


def check(path: str) -> None:
    size = Path(path).stat().st_size

    # Inspect the untouched initial board to validate the relocated setup stores.
    _, _, initial = run(path, b"q\r", board_base=BOARD_BASE, board_span=256)
    back = (3, 5, 8, 16, 14, 16, 8, 5, 3)
    if tuple(initial[100:109]) != back:
        raise AssertionError(f"bottom back rank corrupted: {tuple(initial[100:109])!r}")
    if tuple(initial[20:29]) != tuple(value ^ 0xff for value in back):
        raise AssertionError(f"top back rank corrupted: {tuple(initial[20:29])!r}")
    if tuple(initial[80:89]) != (1,) * 9 or tuple(initial[40:49]) != (0xfe,) * 9:
        raise AssertionError("one or both pawn ranks were initialized incorrectly")
    if tuple(initial[i] for i in (31, 37, 91, 97)) != (228, 219, 36, 27):
        raise AssertionError("relocated rook/bishop setup stores are incorrect")
    if initial[130:] != bytes([SENTINEL]) * 126:
        raise AssertionError("initialization modified the signed-boundary padding")

    # Full interaction and outer-loop end detection at BP=0x8000.
    output, replies, board = run(path, b"7g7f\r2g2f\rq\r", board_base=BOARD_BASE, board_span=256)
    if len(replies) != 2:
        raise AssertionError(f"expected two CPU replies; got {replies!r}; output={output!r}")
    if tuple(board[i] for i in (86, 76, 81, 71)) != (0, 1, 0, 1):
        raise AssertionError("human pawn updates failed at the high mailbox address")
    for offset, value in enumerate(board):
        row, column = divmod(offset, 10)
        if not (2 <= row <= 10 and column < 9) and value != SENTINEL:
            raise AssertionError(f"mailbox sentinel corrupted at {offset}: {value:#04x}")
    if board[130:] != bytes([SENTINEL]) * 126:
        raise AssertionError("the 126-byte signed-boundary padding was modified")

    # A long input line must not damage the direction table before the next move.
    output, replies, board = run(path, b"abcdefgh\r7g7f\rq\r", board_base=BOARD_BASE)
    if len(replies) != 1 or tuple(board[i] for i in (86, 76)) != (0, 1):
        raise AssertionError(f"bounded-input regression failed: replies={replies!r}; output={output!r}")

    # A rook may not capture through an enemy blocker.
    blocked = empty_board()
    blocked[85] = ENEMY_PAWN
    blocked[84] = ENEMY_PAWN
    output, replies, board = run(path, b"7g5g\rq\r", bytes(blocked), board_base=BOARD_BASE, board_span=256)
    if replies or tuple(board[i] for i in (86, 85, 84)) != (ROOK, ENEMY_PAWN, ENEMY_PAWN):
        raise AssertionError(f"blocked rook ray accepted: replies={replies!r}; output={output!r}")

    # The same rook can capture directly when the intermediate square is empty.
    unblocked = empty_board()
    unblocked[84] = ENEMY_PAWN
    output, replies, board = run(path, b"7g5g\r", bytes(unblocked), board_base=BOARD_BASE, board_span=256)
    if replies or tuple(board[i] for i in (86, 84)) != (0, ROOK):
        raise AssertionError(f"direct rook capture failed: replies={replies!r}; output={output!r}")

    print(f"v65 signed-boundary tests passed: {size} bytes; board={BOARD_BASE:#06x} ({path})")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_v62_test.py GAME.COM")
    check(sys.argv[1])
