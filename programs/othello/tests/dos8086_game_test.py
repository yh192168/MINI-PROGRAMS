#!/usr/bin/env python3
"""Run the 8086 COM game under DOSBox; compare the final board with an independent oracle."""
from __future__ import annotations
import random
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

DIRECTIONS = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]

def initial():
    board = ["."] * 64
    board[27] = board[36] = "X"
    board[28] = board[35] = "O"
    return board

def legal(board, side):
    other = "O" if side == "X" else "X"
    out = []
    for square, cell in enumerate(board):
        if cell != ".":
            continue
        row, col = divmod(square, 8)
        for dr, dc in DIRECTIONS:
            rr, cc, seen = row + dr, col + dc, False
            while 0 <= rr < 8 and 0 <= cc < 8 and board[rr*8+cc] == other:
                rr += dr
                cc += dc
                seen = True
            if seen and 0 <= rr < 8 and 0 <= cc < 8 and board[rr*8+cc] == side:
                out.append(square)
                break
    return out

def play(board, side, square):
    other = "O" if side == "X" else "X"
    out = board[:]
    out[square] = side
    row, col = divmod(square, 8)
    for dr, dc in DIRECTIONS:
        rr, cc = row + dr, col + dc
        line = []
        while 0 <= rr < 8 and 0 <= cc < 8 and out[rr*8+cc] == other:
            line.append(rr*8+cc)
            rr += dr
            cc += dc
        if line and 0 <= rr < 8 and 0 <= cc < 8 and out[rr*8+cc] == side:
            for target in line:
                out[target] = side
    return out

def make_game(seed):
    rng = random.Random(seed)
    board, side = initial(), "X"
    human = []
    forced_passes = 0
    for _ in range(130):
        moves = legal(board, side)
        if not moves:
            other = "O" if side == "X" else "X"
            if not legal(board, other):
                return "".join(human), board, forced_passes
            side = other
            forced_passes += 1
            continue
        if side == "X":
            square = rng.choice(moves)
            human.append(f"{'abcdefgh'[square%8]}{8-square//8}")
        else:
            square = min(moves)
        board = play(board, side, square)
        side = "O" if side == "X" else "X"
    raise AssertionError("independent oracle did not terminate")

def run_dosbox(folder: Path):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required for this test")
    env = dict(__import__("os").environ)
    env["SDL_AUDIODRIVER"] = "dummy"
    command = [
        "xvfb-run", "-a", "dosbox", "-noconsole",
        "-c", f"mount c {folder}",
        "-c", "c:",
        "-c", "OTHELLO.COM",
        "-c", "exit",
    ]
    try:
        result = subprocess.run(command, env=env, capture_output=True,
                                text=True, timeout=20)
    except subprocess.TimeoutExpired as exc:
        raise AssertionError(
            "DOSBox did not return to its command shell after the test match; "
            "the game may have stalled or failed to terminate."
        ) from exc
    if result.returncode:
        raise AssertionError(f"DOSBox failed: {result.stdout}\\n{result.stderr}")

def main(exe):
    source = Path(exe).resolve()
    with tempfile.TemporaryDirectory(prefix="othello8086-") as temp:
        folder = Path(temp)
        shutil.copyfile(source, folder / "OTHELLO.COM")
        human, expected, passes = make_game(0)
        if not passes:
            raise AssertionError('selected oracle game must exercise forced-pass handling')

        # a1 is illegal in the opening. It must be rejected without changing
        # the board; the following oracle-generated moves must complete the game.
        (folder / "MOVES.DAT").write_bytes(("a1" + human).encode("ascii"))
        run_dosbox(folder)

        result_path = folder / "RESULT.DAT"
        if not result_path.exists():
            raise AssertionError("the COM did not write RESULT.DAT; match did not reach game over")
        raw = result_path.read_bytes()
        if len(raw) != 101:
            raise AssertionError(f"expected 101 result bytes, got {len(raw)}")

        actual = []
        for row in range(8):
            for col in range(8):
                value = raw[(row + 1) * 10 + (col + 1)]
                actual.append("X" if value == ord("X") else "O" if value == ord("O") else "." if value == ord(".") else f"?{value:02x}")
        if actual != expected:
            raise AssertionError(
                "DOS game board differs from independent Othello oracle\\n"
                f"expected={''.join(expected)}\\nactual={''.join(actual)}"
            )
        if raw[100] != passes:
            raise AssertionError(f"pass count mismatch: expected {passes}, got {raw[100]}")
        x, o = expected.count("X"), expected.count("O")
        print(f"DOS 8086 Othello full-game test: PASS ({source.stat().st_size} test-image bytes, {x}-{o}, {passes} forced passes; illegal a1 rejected)")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: dos8086_game_test.py TEST-OTHELLO.COM")
    main(sys.argv[1])
