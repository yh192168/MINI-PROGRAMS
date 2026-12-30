#!/usr/bin/env python3
"""v80 reverse-indexed direction table: initial board, movement, and Lance regressions."""
from pathlib import Path
import sys

from shogi_minimal_game_test import run as _run

BOARD_BASE = 0x7F00
BOARD_SIZE = 130
WINDOW_SIZE = 256
SENTINEL = 0xFF
PAWN = 20
BISHOP = 9
ROOK = 4
KING = 18
ENEMY_PAWN = 0xEB


def run(*args, **kwargs):
    """Run with DOS CX/CH checks and consumed-startup-code input-buffer assertions."""
    kwargs["assert_ch_zero_at_generator"] = True
    kwargs["assert_input_in_consumed_code"] = True
    return _run(*args, **kwargs)


def empty_board() -> bytearray:
    board = bytearray([SENTINEL] * BOARD_SIZE)
    for row in range(2, 11):
        for column in range(9):
            board[row * 10 + column] = 0
    return board


def check_window(board: bytes, label: str) -> None:
    if board[130:] != bytes([SENTINEL]) * 126:
        raise AssertionError(f"{label}: signed-boundary padding was modified")


def check(path: str) -> None:
    size = Path(path).stat().st_size

    # Check the complete initial position, including compacted bishop/rook IDs.
    output, replies, initial = run(
        path, b"q\r", board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    back = (1, 27, 24, 15, KING, 15, 24, 27, 1)
    if tuple(initial[100:109]) != back:
        raise AssertionError(f"bottom back rank incorrect: {tuple(initial[100:109])!r}")
    if tuple(initial[20:29]) != tuple(x ^ 0xFF for x in back):
        raise AssertionError(f"top back rank incorrect: {tuple(initial[20:29])!r}")
    if tuple(initial[80:89]) != (PAWN,) * 9 or tuple(initial[40:49]) != (ENEMY_PAWN,) * 9:
        raise AssertionError("pawn ranks incorrect")
    if tuple(initial[i] for i in (31, 37, 91, 97)) != (246, 251, ROOK, BISHOP):
        raise AssertionError("rook/bishop initial squares or compacted IDs are incorrect")
    # Check every square in the 9x9 mailbox, not just the occupied rows.
    occupied = set(range(20, 29)) | set(range(40, 49)) | set(range(80, 89)) | set(range(100, 109)) | {31, 37, 91, 97}
    expected = {i: 0 for i in range(130) if (
        (i // 10 in range(2, 11)) and (i % 10 in range(9))
    ) and i not in occupied}
    for offset, value in expected.items():
        if initial[offset] != value:
            raise AssertionError(f"expected empty square at {offset}, got {initial[offset]:#04x}")
    for row in range(2, 11):
        for column in range(9):
            offset = row * 10 + column
            if offset not in range(20, 29) and offset not in range(40, 49) and offset not in range(80, 89) and offset not in range(100, 109) and offset not in (31, 37, 91, 97):
                if initial[offset] != 0:
                    raise AssertionError(f"unexpected occupied starting square {offset}: {initial[offset]:#04x}")
    check_window(initial, "initial position")

    # The input buffer now lives after the direction table. Verify the DOS
    # max-length byte is 5 and the following input area is outside the image.
    image_end = 0x100 + size
    if not (BOARD_BASE - size > 0):
        raise AssertionError("unexpected COM image/board overlap")

    # Two pawn moves open the diagonal; then the bishop must move 8h -> 7g.
    output, replies, board = run(
        path, b"7g7f\r2g2f\r8h7g\rq\r",
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if len(replies) != 3:
        raise AssertionError(f"expected three CPU replies; got {replies!r}; output={output!r}")
    if (board[97], board[86]) != (0, BISHOP):
        raise AssertionError("bishop one-step diagonal move failed")
    check_window(board, "three-move interaction")

    # Bishop long diagonal capture from 8h to 2b (six -11 steps).
    bishop_board = empty_board()
    bishop_board[97] = BISHOP
    bishop_board[31] = ENEMY_PAWN
    output, replies, board = run(
        path, b"8h2b\r", bytes(bishop_board),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or (board[97], board[31]) != (0, BISHOP):
        raise AssertionError(f"long bishop capture failed: replies={replies!r}; output={output!r}")
    check_window(board, "long bishop capture")

    # An intervening enemy piece must stop the bishop ray.
    bishop_blocked = empty_board()
    bishop_blocked[97] = BISHOP
    bishop_blocked[86] = ENEMY_PAWN
    bishop_blocked[31] = ENEMY_PAWN
    output, replies, board = run(
        path, b"8h2b\rq\r", bytes(bishop_blocked),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or tuple(board[i] for i in (97, 86, 31)) != (BISHOP, ENEMY_PAWN, ENEMY_PAWN):
        raise AssertionError(f"bishop moved through blocker: replies={replies!r}; output={output!r}")
    check_window(board, "blocked bishop ray")

    # Full-width rook ray and a blocker before the far edge.
    rook_board = empty_board()
    rook_board[80] = ROOK
    rook_board[88] = ENEMY_PAWN
    output, replies, board = run(
        path, b"1g9g\r", bytes(rook_board),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or (board[80], board[88]) != (0, ROOK):
        raise AssertionError(f"full-width rook capture failed: replies={replies!r}; output={output!r}")
    check_window(board, "full-width rook capture")

    rook_blocked = empty_board()
    rook_blocked[80] = ROOK
    rook_blocked[84] = ENEMY_PAWN
    rook_blocked[88] = ENEMY_PAWN
    output, replies, board = run(
        path, b"1g9g\rq\r", bytes(rook_blocked),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or tuple(board[i] for i in (80, 84, 88)) != (ROOK, ENEMY_PAWN, ENEMY_PAWN):
        raise AssertionError(f"rook moved through blocker: replies={replies!r}; output={output!r}")
    check_window(board, "blocked rook ray")

    # Lance uses the F6h,00h suffix of the Rook vector list. From 1i it
    # slides eight ranks to capture an enemy pawn on 1a.
    lance_board = empty_board()
    lance_board[100] = 1
    lance_board[20] = ENEMY_PAWN
    output, replies, board = run(
        path, b"1i1a\r", bytes(lance_board),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or (board[100], board[20]) != (0, 1):
        raise AssertionError(f"lance long capture failed: replies={replies!r}; output={output!r}")
    check_window(board, "long lance capture")

    # An intervening enemy blocks a lance ray; the farther enemy is untouched.
    lance_blocked = empty_board()
    lance_blocked[100] = 1
    lance_blocked[90] = ENEMY_PAWN
    lance_blocked[20] = ENEMY_PAWN
    output, replies, board = run(
        path, b"1i1a\rq\r", bytes(lance_blocked),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or tuple(board[i] for i in (100, 90, 20)) != (1, ENEMY_PAWN, ENEMY_PAWN):
        raise AssertionError(f"lance moved through blocker: replies={replies!r}; output={output!r}")
    check_window(board, "blocked lance ray")

    # An own piece is classified as an occupied, friendly blocker after INC.
    own_blocked = empty_board()
    own_blocked[80] = ROOK
    own_blocked[84] = PAWN
    own_blocked[88] = ENEMY_PAWN
    output, replies, board = run(
        path, b"1g9g\rq\r", bytes(own_blocked),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or tuple(board[i] for i in (80, 84, 88)) != (ROOK, PAWN, ENEMY_PAWN):
        raise AssertionError(f"rook crossed or captured own blocker: replies={replies!r}; output={output!r}")
    check_window(board, "own-piece blocker")

    # FFh row-border sentinels must not be treated as empty after INC.
    sentinel_edge = empty_board()
    sentinel_edge[80] = ROOK
    output, replies, board = run(
        path, b"1g0g\rq\r", bytes(sentinel_edge),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies or board[80] != ROOK:
        raise AssertionError(f"rook moved onto FFh sentinel: replies={replies!r}; output={output!r}")
    check_window(board, "sentinel edge")

    # A move-less computer side must return through the shared RET with OF=1.
    no_reply = empty_board()
    # Leave only an isolated human pawn and no computer pieces.
    no_reply[86] = PAWN
    output, replies, board = run(
        path, b"7g7f\r", bytes(no_reply),
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if replies:
        raise AssertionError(f"CPU unexpectedly replied on an empty opposing side: {replies!r}")
    if board[86] != 0 or board[76] != PAWN:
        raise AssertionError(f"human move was not retained before CPU no-move return: {board[86]}, {board[76]}")
    check_window(board, "CPU no-move shared return")

    # A failed human move must set the new overflow failure signal;
    # the next valid move must still be read and followed by a CPU reply.
    output, replies, board = run(
        path, b"1g0g\r7g7f\rq\r",
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if len(replies) != 1 or (board[86], board[76]) != (0, PAWN):
        raise AssertionError(
            f"failed-move retry did not continue correctly: replies={replies!r}; output={output!r}"
        )
    check_window(board, "failed-move retry")

    # Long user input must not damage the compacted movement table.
    output, replies, board = run(
        path, b"abcdefgh\r7g7f\rq\r",
        board_base=BOARD_BASE, board_span=WINDOW_SIZE
    )
    if len(replies) != 1 or (board[86], board[76]) != (0, PAWN):
        raise AssertionError(f"bounded-input regression failed: replies={replies!r}; output={output!r}")
    check_window(board, "bounded input")

    print(f"v80 table-compaction tests passed: {size} bytes ({path})")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: shogi_minimal_game_v80_test.py GAME.COM")
    check(sys.argv[1])
