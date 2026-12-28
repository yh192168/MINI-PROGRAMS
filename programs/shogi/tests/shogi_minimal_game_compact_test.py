#!/usr/bin/env python3
"""Independent interaction checks for the compact DOS Shogi v50/v52 line.

The board uses a 10x13 mailbox. For USI coordinates, the parser computes
10 * (rank_letter - 'a' + 1) + (file_digit - '1'), so 7g is offset 86.
This differs from the index tuple used by the older v1 prototype test.
"""
from pathlib import Path
import sys

from shogi_minimal_game_test import run

SENTINEL = 0xC0


def check(path: str, sentinel: int = SENTINEL) -> None:
    size = Path(path).stat().st_size

    # Two accepted human pawn moves and two computer replies.
    out, replies, board = run(path, b"7g7f\r2g2f\rq\r")
    if len(replies) != 2:
        raise AssertionError(f"expected two computer replies, got {replies!r}; output={out!r}")

    # 7g -> 7f maps mailbox 86 -> 76; 2g -> 2f maps 81 -> 71.
    squares = (86, 76, 81, 71)
    if tuple(board[i] for i in squares) != (0, 1, 0, 1):
        raise AssertionError(
            "human pawn moves were not applied at expected mailbox squares: "
            + repr(tuple(board[i] for i in squares))
        )

    for offset, value in enumerate(board):
        row, column = divmod(offset, 10)
        if not (2 <= row <= 10 and column < 9) and value != sentinel:
            raise AssertionError(
                f"mailbox sentinel corrupted at offset {offset}: {value:#04x} != {sentinel:#04x}"
            )

    # Reject a geometrically impossible pawn move, then accept a legal move.
    out, replies, _ = run(path, b"7g7e\r7g7f\rq\r")
    if len(replies) != 1:
        raise AssertionError(f"illegal move handling mismatch: {replies!r}; output={out!r}")

    # The documented single-letter quit command must exit without a reply.
    out, replies, _ = run(path, b"q\r")
    if replies:
        raise AssertionError(f"quit produced an unexpected reply: {replies!r}")

    # Exercise both board edges and a king step near the mailbox border.
    for move in (b"9g9f", b"1g1f", b"5i5h"):
        out, replies, _ = run(path, move + b"\rq\r")
        if len(replies) != 1:
            raise AssertionError(f"edge move {move!r} failed: {out!r}")

    print(f"Compact DOS Shogi interaction passed: {size} bytes ({path})")


if __name__ == "__main__":
    if len(sys.argv) not in (2, 3):
        raise SystemExit("usage: shogi_minimal_game_compact_test.py GAME.COM [SENTINEL]")
    sentinel = int(sys.argv[2], 0) if len(sys.argv) == 3 else SENTINEL
    check(sys.argv[1], sentinel)
