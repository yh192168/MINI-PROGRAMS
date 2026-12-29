#!/usr/bin/env python3
"""Reproduce and document the v67 CPU-selection regression against v66."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run

BOARD_BASE = 0x7F00
WINDOW_SIZE = 256


def check(reference: str, candidate: str) -> None:
    if Path(reference).stat().st_size != 295:
        raise AssertionError("v66 reference must be the verified 295-byte image")
    if Path(candidate).stat().st_size != 294:
        raise AssertionError("v67 experiment must be the 294-byte image")

    keys = b"7g7f\r2g2f\r8h7g\rq\r"
    ref_output, ref_replies, ref_board = run(
        reference, keys, board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if len(ref_replies) != 3:
        raise AssertionError(
            f"v66 baseline did not make three replies: {ref_replies!r}; "
            f"output={ref_output!r}"
        )
    if tuple(ref_board[i] for i in (86, 76, 81, 71, 97, 86))[:4] != (0, 1, 0, 1):
        raise AssertionError("v66 baseline pawn moves failed")

    out, replies, board = run(
        candidate, keys, board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies:
        raise AssertionError(
            f"expected v67 CPU-selection regression (no replies), got {replies!r}"
        )
    if (board[86], board[76]) != (0, 1):
        raise AssertionError("v67 did not apply the human move before losing CPU selection")

    print(
        f"v67 rejected as expected: {Path(candidate).stat().st_size} bytes; "
        "human move applies but CPU move generation finds no reply"
    )


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: shogi_minimal_game_v67_test.py V66.COM V67.COM")
    check(sys.argv[1], sys.argv[2])
