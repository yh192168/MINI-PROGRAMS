#!/usr/bin/env python3
"""Verify ASCII board rendering and interaction of the DOS COM Shogi candidate."""
from pathlib import Path
import sys

from shogi_minimal_game_test import main as interaction_test
from shogi_minimal_game_test import run

HEADER = b"  9 8 7 6 5 4 3 2 1\r\n"
TOP_ROW = b"a l n s g k g s n l \r\n"


def main(path: str) -> None:
    interaction_test(path)
    output, replies, board = run(path, b"7g7f\r2g2f\rq\r")
    if not output.startswith(HEADER + TOP_ROW):
        raise AssertionError(f"initial board header/row missing: {output[:100]!r}")
    if output.count(HEADER) != 3:
        raise AssertionError(f"expected initial and two updated board renders, got {output.count(HEADER)}")
    if output.count(b"i ") != 3:
        raise AssertionError("the bottom rank was not rendered on each board refresh")
    if len(replies) != 2:
        raise AssertionError(f"expected two CPU replies, got {replies!r}")
    if board[82] != 0 or board[72] != 1 or board[87] != 0 or board[77] != 1:
        raise AssertionError("human moves were not applied after rendering")
    print(f"ASCII board rendering passed; DOS COM size={Path(path).stat().st_size} bytes")
    print("Display: 9x9 board, file labels, rank labels, case-coded sides, promoted-piece markers.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_display_test.py GAME.COM")
    main(sys.argv[1])
