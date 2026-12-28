#!/usr/bin/env python3
"""Verify v61 four-character DOS input cap does not overwrite move vectors."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run


def check(path: str) -> None:
    size = Path(path).stat().st_size

    # DOS AH=0Ah must cap the accepted line at four move characters.
    # v60 used a max-length byte of 8 and allowed this line to overwrite the
    # first entries of the direction table before the next valid move.
    output, replies, board = run(path, b"abcdefgh\r7g7f\rq\r")
    if len(replies) != 1:
        raise AssertionError(
            f"expected exactly one CPU reply after a rejected overlong line; "
            f"got {replies!r}; output={output!r}"
        )
    if (board[86], board[76]) != (0, 1):
        raise AssertionError(
            f"valid move after overlong input was not applied: "
            f"7g={board[86]:#04x}, 7f={board[76]:#04x}"
        )

    print(f"v61 bounded-input test passed: {size} bytes ({path})")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_v61_test.py GAME.COM")
    check(sys.argv[1])
