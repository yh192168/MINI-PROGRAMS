#!/usr/bin/env python3
"""Run release and instrumented 8086 COM games in DOSBox against an independent oracle."""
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
                return human, board, forced_passes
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

def run_dosbox(folder: Path, command_line: str):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required for this test")
    env = dict(__import__("os").environ)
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
            f"DOSBox timed out executing {command_line}; "
            "the COM program did not return to DOS."
        ) from exc
    if result.returncode:
        raise AssertionError(f"DOSBox failed: {result.stdout}\\n{result.stderr}")

def winner(board):
    x, o = board.count("X"), board.count("O")
    return "Draw" if x == o else "X wins" if x > o else "O wins"

def main(release_exe, test_exe):
    release = Path(release_exe).resolve()
    instrumented = Path(test_exe).resolve()
    with tempfile.TemporaryDirectory(prefix="othello8086-") as temp:
        folder = Path(temp)
        shutil.copyfile(release, folder / "OTHELLO.COM")
        shutil.copyfile(instrumented, folder / "OTHTEST.COM")
        human, expected, passes = make_game(0)
        if not passes:
            raise AssertionError("oracle fixture must exercise forced-pass handling")

        # The actual release image receives ordinary DOS line input and must
        # play the entire match, reject the first illegal move, and announce
        # the oracle's final result.
        release_input = "a1\r\n" + "".join(move + "\r\n" for move in human)
        (folder / "PLAY.TXT").write_bytes(release_input.encode("ascii"))
        run_dosbox(folder, "OTHELLO.COM < PLAY.TXT > PLAY.OUT")
        release_output = (folder / "PLAY.OUT").read_bytes().decode("ascii", "replace")
        expected_winner = winner(expected)
        if "Illegal" not in release_output or expected_winner not in release_output:
            raise AssertionError(
                f"release COM output did not contain illegal-move rejection and {expected_winner}: "
                f"{release_output[-1200:]}"
            )

        # Instrumented build uses only a deterministic file-input shim and a
        # result dump; the Othello move/flip/pass/terminal code is identical.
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
        print(
            f"DOS 8086 Othello release-game test: PASS "
            f"({release.stat().st_size} bytes; full match {x}-{o}; "
            f"{passes} forced passes; illegal a1 rejected)"
        )

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: dos8086_game_test.py RELEASE.COM TEST.COM")
    main(sys.argv[1], sys.argv[2])
