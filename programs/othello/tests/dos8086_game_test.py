#!/usr/bin/env python3
"""Run complete 8086 COM Othello matches in DOSBox against an independent oracle."""
from __future__ import annotations
import os
import random
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

DIRECTIONS = [(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]

def initial():
    b = ["."] * 64
    b[27] = b[36] = "X"
    b[28] = b[35] = "O"
    return b

def legal(board, side):
    other = "O" if side == "X" else "X"
    out = []
    for s, cell in enumerate(board):
        if cell != ".":
            continue
        r, c = divmod(s, 8)
        for dr, dc in DIRECTIONS:
            rr, cc, seen = r + dr, c + dc, False
            while 0 <= rr < 8 and 0 <= cc < 8 and board[rr*8+cc] == other:
                rr += dr
                cc += dc
                seen = True
            if seen and 0 <= rr < 8 and 0 <= cc < 8 and board[rr*8+cc] == side:
                out.append(s)
                break
    return out

def play(board, side, square):
    other = "O" if side == "X" else "X"
    out = board[:]
    out[square] = side
    r, c = divmod(square, 8)
    for dr, dc in DIRECTIONS:
        rr, cc = r + dr, c + dc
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
    board, side, human, passes = initial(), "X", [], 0
    for _ in range(130):
        moves = legal(board, side)
        if not moves:
            other = "O" if side == "X" else "X"
            if not legal(board, other):
                return human, board, passes
            side = other
            passes += 1
            continue
        if side == "X":
            square = rng.choice(moves)
            human.append(f"{'abcdefgh'[square%8]}{8-square//8}")
        else:
            square = min(moves)
        board = play(board, side, square)
        side = "O" if side == "X" else "X"
    raise AssertionError("independent oracle did not terminate")

def run_dosbox(folder: Path, command_line: str):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required for this test")
    env = dict(os.environ)
    env["SDL_AUDIODRIVER"] = "dummy"
    command = [
        "xvfb-run", "-a", "dosbox", "-noconsole",
        "-c", f"mount c {folder}",
        "-c", "c:",
        "-c", command_line,
        "-c", "exit",
    ]
    try:
        result = subprocess.run(command, env=env, capture_output=True,
                                text=True, timeout=20)
    except subprocess.TimeoutExpired as exc:
        raise AssertionError(
            f"DOSBox timed out executing {command_line}; the COM did not return to DOS."
        ) from exc
    if result.returncode:
        raise AssertionError(f"DOSBox failed: {result.stdout}\\n{result.stderr}")

def main(release_exe, test_exe):
    release = Path(release_exe).resolve()
    instrumented = Path(test_exe).resolve()
    human, expected, passes = make_game(0)
    if not passes:
        raise AssertionError("oracle fixture must exercise forced-pass handling")
    expected_winner = "Draw" if expected.count("X") == expected.count("O") else (
        "X wins" if expected.count("X") > expected.count("O") else "O wins"
    )
    with tempfile.TemporaryDirectory(prefix="othello8086-") as temp:
        folder = Path(temp)
        shutil.copyfile(release, folder / "OTHELLO.COM")
        shutil.copyfile(instrumented, folder / "OTHTEST.COM")

        # Real release COM: AH=01h reads two raw key characters per move.
        # Redirection therefore contains no line endings.
        (folder / "PLAY.TXT").write_bytes(("a1" + "".join(human)).encode("ascii"))
        run_dosbox(folder, "OTHELLO.COM < PLAY.TXT > PLAY.OUT")
        output = (folder / "PLAY.OUT").read_bytes().decode("ascii", "replace")
        end_code = "=" if expected_winner == "Draw" else expected_winner[0]
        if not output.rstrip().endswith(end_code):
            raise AssertionError(
                f"release COM did not finish with {expected_winner}: {output[-1200:]}"
            )

        # Instrumented variant runs the same move/flip/pass/end code with
        # file-backed keystrokes, then exports the exact 10x10 mailbox.
        (folder / "MOVES.DAT").write_bytes(("a1" + "".join(human)).encode("ascii"))
        run_dosbox(folder, "OTHTEST.COM")
        result_path = folder / "RESULT.DAT"
        if not result_path.exists():
            raise AssertionError("instrumented COM did not reach game over")
        raw = result_path.read_bytes()
        if len(raw) != 101:
            raise AssertionError(f"expected 101 result bytes, got {len(raw)}")
        actual = []
        for row in range(8):
            for col in range(8):
                value = raw[(row + 1) * 10 + (col + 1)]
                actual.append("X" if value == ord("X") else
                              "O" if value == ord("O") else
                              "." if value == ord(".") else f"?{value:02x}")
        if actual != expected:
            raise AssertionError(
                "DOS game board differs from independent Othello oracle\\n"
                f"expected={''.join(expected)}\\nactual={''.join(actual)}"
            )
        if raw[100] != passes:
            raise AssertionError(f"pass count mismatch: expected {passes}, got {raw[100]}")
        x, o = expected.count("X"), expected.count("O")
        print(f"DOS 8086 Othello full-game test: PASS ({release.stat().st_size} bytes; {x}-{o}; {passes} forced passes; illegal a1 rejected)")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: dos8086_game_test.py RELEASE.COM TEST.COM")
    main(sys.argv[1], sys.argv[2])
