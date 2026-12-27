#!/usr/bin/env python3
"""Run the real 8086 COM game in DOSBox and verify complete matches independently."""
from __future__ import annotations
import random
import re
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
            for pos in line:
                out[pos] = side
    return out

def make_game(seed):
    rng = random.Random(seed)
    board, side = initial(), "X"
    inputs, passes = [], 0
    for _ in range(130):
        moves = legal(board, side)
        if not moves:
            other = "O" if side == "X" else "X"
            if not legal(board, other):
                return inputs, board, passes
            side = other
            passes += 1
            continue
        if side == "X":
            square = rng.choice(moves)
            inputs.append(f"{'abcdefgh'[square%8]}{8-square//8}")
        else:
            square = min(moves)  # Must match the assembly CPU policy.
        board = play(board, side, square)
        side = "O" if side == "X" else "X"
    raise AssertionError("independent oracle did not terminate")

def dosbox_run(folder: Path, input_name: str, output_name: str):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required for the full-game test")
    env = dict(__import__("os").environ)
    env["SDL_AUDIODRIVER"] = "dummy"
    command = [
        "xvfb-run", "-a", "dosbox", "-noconsole",
        "-c", f"mount c {folder}",
        "-c", "c:",
        "-c", f"OTHELLO.COM < {input_name} > {output_name}",
        "-c", "exit",
    ]
    try:
        result = subprocess.run(command, env=env, capture_output=True,
                                text=True, timeout=20)
    except subprocess.TimeoutExpired as exc:
        output = folder / output_name
        partial = output.read_bytes().decode("ascii", "replace") if output.exists() else "<no output file>"
        raise AssertionError(
            f"DOSBox timed out while running {input_name}; partial output:\\n{partial[-2500:]}\\n"
            f"stdout={exc.stdout!r} stderr={exc.stderr!r}"
        ) from exc
    if result.returncode:
        raise AssertionError(f"DOSBox failed: {result.stdout}\\n{result.stderr}")

def parse_final_board(output):
    rows = []
    for line in output.splitlines():
        if len(line) >= 2 and line[0] in "12345678" and line[1] == " ":
            cells = re.findall(r"[XO.]", line[2:])
            if len(cells) == 8:
                rows.append(cells)
    if len(rows) < 8:
        raise AssertionError(f"Could not find rendered board in output:\n{output[-2000:]}")
    return sum(rows[-8:], [])

def main(exe):
    source = Path(exe).resolve()
    with tempfile.TemporaryDirectory(prefix="othello8086-") as temp:
        folder = Path(temp)
        shutil.copyfile(source, folder / "OTHELLO.COM")
        (folder / "QUIT.TXT").write_bytes(b"a1\r\nq\r\n")
        inputs, final, passes = make_game(0x192)
        (folder / "GAME.TXT").write_bytes(("".join(x+"\r\n" for x in inputs)).encode("ascii"))
        dosbox_run(folder, "QUIT.TXT", "QUIT.OUT")

        quit_output = (folder / "QUIT.OUT").read_bytes().decode("ascii", "replace")
        assert "Illegal move" in quit_output, quit_output[-1000:]
        assert "X move" in quit_output, quit_output[-1000:]

        dosbox_run(folder, "GAME.TXT", "GAME.OUT")
        output = (folder / "GAME.OUT").read_bytes().decode("ascii", "replace")
        got = parse_final_board(output)
        assert got == final, (
            "final board differs from independent rules oracle\n"
            f"expected={''.join(final)}\nactual={''.join(got)}\n"
            f"tail={output[-1000:]}"
        )
        x, o = final.count("X"), final.count("O")
        expected = "Draw" if x == o else "X wins" if x > o else "O wins"
        assert expected in output, (expected, output[-500:])
        assert output.count("PASS") == passes, (passes, output.count("PASS"), output[-1000:])
        size = source.stat().st_size
        print(f"DOS 8086 Othello full-game test: PASS ({size} bytes, {x}-{o}, {passes} passes)")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: dos8086_game_test.py OTHELLO.COM")
    main(sys.argv[1])
