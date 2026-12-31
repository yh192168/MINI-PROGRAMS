#!/usr/bin/env python3
"""Pure-Python reference model for mailbox Shogi pseudo-legal moves.

No CPU emulator dependencies: this module is shared by the DOS/8086 and
Z80 differential test harnesses.
"""

WIDTH = 10
ROWS = 13
BOARD_BYTES = WIDTH * ROWS
SENTINEL = 0x0f
BACK = [2, 3, 4, 5, 8, 5, 4, 3, 2]


def empty_board() -> bytearray:
    board = bytearray([SENTINEL] * BOARD_BYTES)
    for row in range(2, 11):
        for col in range(0, 9):
            board[row * WIDTH + col] = 0
    return board


def start_position() -> bytearray:
    board = empty_board()
    board[2 * WIDTH:2 * WIDTH + 9] = bytes(p | 128 for p in BACK)
    board[3 * WIDTH + 1] = 135
    board[3 * WIDTH + 7] = 134
    board[4 * WIDTH:4 * WIDTH + 9] = bytes([129] * 9)
    board[8 * WIDTH:8 * WIDTH + 9] = bytes([1] * 9)
    board[9 * WIDTH + 1] = 6
    board[9 * WIDTH + 7] = 7
    board[10 * WIDTH:10 * WIDTH + 9] = bytes(BACK)
    return board


def move_vectors(kind: int, side: int):
    forward = 1 if side else -1
    step = lambda dr, dc: (dr * forward, dc, 1)
    ray = lambda dr, dc: (dr * forward, dc, 9)
    gold = [
        step(1, -1), step(1, 0), step(1, 1),
        step(0, -1), step(0, 1), step(-1, 0),
    ]
    if kind == 1:
        return [step(1, 0)]
    if kind == 2:
        return [ray(1, 0)]
    if kind == 3:
        return [step(2, -1), step(2, 1)]
    if kind == 4:
        return [step(1, -1), step(1, 0), step(1, 1),
                step(-1, -1), step(-1, 1)]
    if kind in (5, 9, 10, 11, 12):
        return gold
    if kind == 6:
        return [ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
    if kind == 7:
        return [ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
    if kind == 8:
        return [step(dr, dc) for dr in (-1, 0, 1)
                for dc in (-1, 0, 1) if (dr, dc) != (0, 0)]
    if kind == 13:
        return ([ray(-1, -1), ray(-1, 1), ray(1, -1), ray(1, 1)]
                + [step(-1, 0), step(0, -1), step(0, 1), step(1, 0)])
    if kind == 14:
        return ([ray(-1, 0), ray(0, -1), ray(0, 1), ray(1, 0)]
                + [step(-1, -1), step(-1, 1), step(1, -1), step(1, 1)])
    raise AssertionError(f"invalid piece kind {kind}")


def expected_moves(board: bytearray, side: int):
    out = []
    for row in range(2, 11):
        for col in range(0, 9):
            source = row * WIDTH + col
            piece = board[source]
            if piece in (0, SENTINEL) or ((piece >> 7) & 1) != side:
                continue
            kind = piece & 15
            for dr, dc, limit in move_vectors(kind, side):
                rr, cc = row, col
                for _ in range(limit):
                    rr += dr
                    cc += dc
                    destination = rr * WIDTH + cc
                    occupant = board[destination]
                    if occupant == SENTINEL:
                        break
                    if occupant:
                        if ((occupant >> 7) & 1) != side:
                            out.append((source, destination))
                        break
                    out.append((source, destination))
    return out


def expected_one_step_moves(board: bytearray, side: int):
    """Return only the first square in each movement direction.

    Sliding pieces deliberately produce one adjacent candidate per ray here.
    This oracle is for the tiny Z80 selector, not a complete move generator.
    """
    out = []
    for row in range(2, 11):
        for col in range(0, 9):
            source = row * WIDTH + col
            piece = board[source]
            if piece in (0, SENTINEL) or ((piece >> 7) & 1) != side:
                continue
            kind = piece & 15
            for dr, dc, _limit in move_vectors(kind, side):
                rr = row + dr
                cc = col + dc
                destination = rr * WIDTH + cc
                occupant = board[destination]
                if occupant == SENTINEL:
                    continue
                if occupant and ((occupant >> 7) & 1) == side:
                    continue
                out.append((source, destination))
    return out
