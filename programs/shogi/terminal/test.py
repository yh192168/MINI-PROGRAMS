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
assert "SHOGI" in s
assert "> " in s
assert "CPU:" in s, s
assert "  987654321" in s
assert "B:" in s and "W:" in s

s = run("7g7e\nq\n")
assert "Illegal move." in s, s
assert "CPU:" not in s, s

# The trusted core path must still reject a move by White on Black's turn.
s = run("7a7b\nq\n")
assert "Illegal move." in s, s
assert "CPU:" not in s, s

# A same-square move must not reach the trusted application routine.
s = run("7g7g\nq\n")
assert "Illegal move." in s, s
assert "CPU:" not in s, s

s = run("qbad\nq\n")
assert "Illegal move." in s, s
assert "CPU:" not in s

s = run("q\n")
assert "> " in s
assert "CPU:" not in s

# Reject drops when the player has no piece in hand.
s = run("P*5e\nq\n")
assert "Illegal move." in s, s
assert "CPU:" not in s, s

# Reject malformed coordinates, illegal promotion, and overlong input.
for bad in ("0g7f", "7g7f+", "7g7f++", "123456789012345"):
    s = run(bad + "\nq\n")
    assert "Illegal move." in s, (bad, s)
    assert "CPU:" not in s, (bad, s)

# The game must continue after one complete human/computer turn.
s = run("7g7f\n2g2f\nq\n")
assert s.count("CPU:") == 2, s

print("Terminal Shogi tests passed.")
