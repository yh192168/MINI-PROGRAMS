#!/usr/bin/env python3
"""Differential test for the Othello text protocol using an independent Python oracle."""
from __future__ import annotations
import random
import subprocess
import sys

DIRECTIONS = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]

def initial():
    b = ["."] * 64
    b[36] = b[27] = "X"
    b[35] = b[28] = "O"
    return b

def legal(board, side):
    other = "O" if side == "X" else "X"
    out = []
    for s, cell in enumerate(board):
        if cell != ".":
            continue
        r, c = divmod(s, 8)
        for dr, dc in DIRECTIONS:
            rr, cc = r + dr, c + dc
            found = False
            while 0 <= rr < 8 and 0 <= cc < 8 and board[rr * 8 + cc] == other:
                found = True
                rr += dr
                cc += dc
            if found and 0 <= rr < 8 and 0 <= cc < 8 and board[rr * 8 + cc] == side:
                out.append(s)
                break
    return out

def play(board, side, square):
    other = "O" if side == "X" else "X"
    result = board[:]
    r, c = divmod(square, 8)
    result[square] = side
    for dr, dc in DIRECTIONS:
        rr, cc = r + dr, c + dc
        line = []
        while 0 <= rr < 8 and 0 <= cc < 8 and result[rr * 8 + cc] == other:
            line.append(rr * 8 + cc)
            rr += dr
            cc += dc
        if line and 0 <= rr < 8 and 0 <= cc < 8 and result[rr * 8 + cc] == side:
            for x in line:
                result[x] = side
    return result

def expected(board, side):
    moves = legal(board, side)
    if not moves:
        return "END" if not legal(board, "O" if side == "X" else "X") else "PASS"
    s = min(moves)
    return f"{'abcdefgh'[s % 8]}{8 - s // 8}"

def run(exe, board, side):
    result = subprocess.run(
        [exe], input="".join(board) + "\n" + side + "\n",
        text=True, capture_output=True, check=True
    )
    return result.stdout.strip()

def main(exe):
    checked = 0
    for seed in range(12):
        rng = random.Random(0x192 + seed)
        board, side = initial(), "X"
        passes = 0
        for _ in range(130):
            want = expected(board, side)
            got = run(exe, board, side)
            if got != want:
                raise AssertionError(
                    f"seed={seed} turn={side}: expected {want}, got {got}; "
                    f"board={''.join(board)}"
                )
            checked += 1
            if want == "END":
                break
            moves = legal(board, side)
            if not moves:
                side = "O" if side == "X" else "X"
                passes += 1
                if passes > 2:
                    raise AssertionError("pass handling failed to terminate")
                continue
            passes = 0
            board = play(board, side, rng.choice(moves))
            side = "O" if side == "X" else "X"
        else:
            raise AssertionError("game did not terminate within 130 plies")
    print(f"Othello differential protocol test: PASS ({checked} positions)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: differential.py OTHELLO_EXECUTABLE")
    main(sys.argv[1])
