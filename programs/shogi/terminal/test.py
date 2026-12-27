#!/usr/bin/env python3
import subprocess
import sys

exe = sys.argv[1]

def run(commands):
    p = subprocess.run([exe], input=commands, text=True,
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                       timeout=5, check=False)
    assert p.returncode == 0, (p.returncode, p.stdout, p.stderr)
    return p.stdout

s = run("7g7f\nq\n")
assert "MINI-SHOGI" in s
assert "Your move" in s
assert "Computer:" in s, s
assert "  9 8 7 6 5 4 3 2 1" in s
assert "B:" in s and "W:" in s

s = run("7g7e\nq\n")
assert "Illegal move." in s, s
assert "Computer:" not in s, s

# The trusted core path must still reject a move by White on Black's turn.
s = run("7a7b\nq\n")
assert "Illegal move." in s, s
assert "Computer:" not in s, s

# A same-square move must not reach the trusted application routine.
s = run("7g7g\nq\n")
assert "Illegal move." in s, s
assert "Computer:" not in s, s

s = run("q\n")
assert "Your move" in s
assert "Computer:" not in s
print("Terminal Shogi tests passed.")
