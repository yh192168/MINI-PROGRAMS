#!/usr/bin/env python3
"""Run complete 8086 Othello matches in DOSBox and compare with an independent oracle."""
from __future__ import annotations
import os
import random
import shutil
import subprocess
import sys
import tempfile
import time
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

def run_instrumented(folder: Path):
    command = [
        "dosbox", "-noconsole",
        "-c", f"mount c {folder}",
        "-c", "c:",
        "-c", "OTHTEST.COM",
        "-c", "exit",
    ]
    env = dict(os.environ)
    env["SDL_AUDIODRIVER"] = "dummy"
    result = subprocess.run(command, env=env, capture_output=True,
                            text=True, timeout=20)
    if result.returncode:
        raise AssertionError(f"DOSBox test-image run failed: {result.stdout}\\n{result.stderr}")

def run_release_with_keyboard(exe: Path, moves: list[str]):
    if not shutil.which("dosbox") or not shutil.which("xdotool"):
        raise SystemExit("DOSBox and xdotool are required for release keyboard testing")
    with tempfile.TemporaryDirectory(prefix="othello-release-") as temp:
        folder = Path(temp)
        shutil.copyfile(exe, folder / "OTHELLO.COM")
        command = [
            "dosbox", "-noconsole",
            "-c", f"mount c {folder}",
            "-c", "c:",
            "-c", "OTHELLO.COM",
            "-c", "exit",
        ]
        env = dict(os.environ)
        env["SDL_AUDIODRIVER"] = "dummy"
        proc = subprocess.Popen(command, env=env, stdout=subprocess.DEVNULL,
                                stderr=subprocess.PIPE, text=True)
        try:
            window = subprocess.check_output(
                ["xdotool", "search", "--sync", "--onlyvisible", "--class", "dosbox"],
                text=True, timeout=8
            ).splitlines()[0]
            subprocess.run(["xdotool", "windowactivate", "--sync", window], check=True)
            time.sleep(0.6)
            # The first move is deliberately illegal; then every human move
            # comes from the independent oracle. Each pair is two raw keys.
            for move in ["a1", *moves]:
                if proc.poll() is not None:
                    raise AssertionError("release COM exited before the full match was entered")
                subprocess.run(
                    ["xdotool", "type", "--clearmodifiers", "--delay", "25", move],
                    check=True, timeout=3
                )
                time.sleep(0.16)
            try:
                code = proc.wait(timeout=15)
            except subprocess.TimeoutExpired as exc:
                raise AssertionError(
                    "release COM did not return to DOS after all oracle moves; "
                    "the interactive input path may have stalled."
                ) from exc
            if code:
                stderr = proc.stderr.read() if proc.stderr else ""
                raise AssertionError(f"release DOSBox exited {code}: {stderr}")
        finally:
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    proc.kill()

def main(release_exe, test_exe):
    release = Path(release_exe).resolve()
    instrumented = Path(test_exe).resolve()
    human, expected, passes = make_game(0)
    if not passes:
        raise AssertionError("oracle fixture must exercise forced-pass handling")

    # Test actual release binary with real keyboard events, not stdin redirection.
    run_release_with_keyboard(release, human)

    # Then run the instrumented variant to export its final mailbox for an
    # exact comparison against the independent Python rules implementation.
    with tempfile.TemporaryDirectory(prefix="othello8086-test-") as temp:
        folder = Path(temp)
        shutil.copyfile(instrumented, folder / "OTHTEST.COM")
        (folder / "MOVES.DAT").write_bytes(("a1" + "".join(human)).encode("ascii"))
        run_instrumented(folder)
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
            f"DOS 8086 Othello full-game test: PASS "
            f"(release {release.stat().st_size} bytes; {x}-{o}; "
            f"{passes} forced passes; illegal a1 rejected)"
        )

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: dos8086_game_test.py RELEASE.COM TEST.COM")
    main(sys.argv[1], sys.argv[2])
