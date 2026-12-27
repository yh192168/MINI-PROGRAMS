#!/usr/bin/env python3
"""Black-box tests for the freestanding human-vs-computer terminal game."""
import subprocess
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: test.py EXECUTABLE")

exe = sys.argv[1]


def play(data: bytes) -> str:
    result = subprocess.run(
        [exe], input=data, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        timeout=5, check=True,
    )
    return result.stdout.decode("ascii")


out = play(b"e2e4\nq\n")
assert "CHESS / human: White / computer: Black" in out
assert "r n b q k b n r" in out
assert "you: e2e4" in out
assert "computer: a7a6" in out
assert "white> " in out
assert "Quit." in out

out = play(b"e2e5\nq\n")
assert "Illegal move." in out
assert not any(line.startswith("computer: ") for line in out.splitlines())
assert "Quit." in out

out = play(b"q\n")
assert "Quit." in out
print("Chess terminal game tests: PASS")
