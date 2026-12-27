#!/usr/bin/env python3
"""Independent end-to-end tests for the interactive human-vs-CPU game."""
import subprocess
import sys

DIRECTIONS = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]

def initial():
    b = ["."] * 64
    b[36] = b[27] = "X"
    b[35] = b[28] = "O"
    return b

def legal(b, side):
    other = "O" if side == "X" else "X"
    out = []
    for s, cell in enumerate(b):
        if cell != ".":
            continue
        r, c = divmod(s, 8)
        for dr, dc in DIRECTIONS:
            rr, cc, found = r + dr, c + dc, False
            while 0 <= rr < 8 and 0 <= cc < 8 and b[rr*8+cc] == other:
                rr += dr
                cc += dc
                found = True
            if found and 0 <= rr < 8 and 0 <= cc < 8 and b[rr*8+cc] == side:
                out.append(s)
                break
    return out

def play(b, side, s):
    other = "O" if side == "X" else "X"
    b = b[:]
    b[s] = side
    r, c = divmod(s, 8)
    for dr, dc in DIRECTIONS:
        rr, cc = r + dr, c + dc
        line = []
        while 0 <= rr < 8 and 0 <= cc < 8 and b[rr*8+cc] == other:
            line.append(rr*8+cc)
            rr += dr
            cc += dc
        if line and 0 <= rr < 8 and 0 <= cc < 8 and b[rr*8+cc] == side:
            for x in line:
                b[x] = side
    return b

def full_game_input():
    b, side, human_moves = initial(), "X", []
    passes = 0
    for _ in range(130):
        moves = legal(b, side)
        if not moves:
            if not legal(b, "O" if side == "X" else "X"):
                return "".join(human_moves) + "", b
            side = "O" if side == "X" else "X"
            passes += 1
            if passes > 2:
                raise AssertionError("pass loop")
            continue
        passes = 0
        s = moves[0]
        if side == "X":
            human_moves.append(f"{'abcdefgh'[s%8]}{8-s//8}\n")
        b = play(b, side, s)
        side = "O" if side == "X" else "X"
    raise AssertionError("oracle game did not terminate")

def main(exe):
    # Invalid move is rejected and q exits cleanly.
    p = subprocess.run([exe], input="a1\nq\n", text=True,
                       capture_output=True, timeout=5)
    assert p.returncode == 0, (p.returncode, p.stdout, p.stderr)
    assert "Illegal move." in p.stdout
    assert "Othello: you are X; CPU is O." in p.stdout

    # Play a complete deterministic match: independent oracle chooses the
    # lowest-index legal move for both sides, matching the documented CPU.
    moves, final_board = full_game_input()
    p = subprocess.run([exe], input=moves, text=True, capture_output=True,
                       timeout=5)
    assert p.returncode == 0, (p.returncode, p.stdout, p.stderr)
    assert "CPU:" in p.stdout
    assert "Game over." in p.stdout
    x, o = final_board.count("X"), final_board.count("O")
    assert f"X={x} O={o}" in p.stdout, (x, o, p.stdout[-300:])
    assert ("You win." if x > o else "CPU wins." if o > x else "Draw.") in p.stdout
    print(f"Othello interactive end-to-end test: PASS (full game, {x}-{o})")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: interactive_test.py EXECUTABLE")
    main(sys.argv[1])
