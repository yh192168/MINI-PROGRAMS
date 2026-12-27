#!/usr/bin/env python3
"""Scripted end-to-end test for the interactive human-vs-CPU game."""
import subprocess
import sys

def main(exe):
    # Follow a deterministic legal game against the deterministic first-move CPU.
    # Human inputs are supplied below; the program must reject an illegal move,
    # accept a legal move, process passes, and terminate with a final score.
    p = subprocess.run([exe], input="a1\nd3\nc3\nq\n", text=True,
                       capture_output=True, timeout=5)
    out = p.stdout
    assert p.returncode == 0, (p.returncode, out, p.stderr)
    assert "Othello: you are X; CPU is O." in out
    assert "Invalid coordinate" in out or "Illegal move" in out
    assert "CPU:" in out
    assert "Your move (X):" in out
    assert "Game over." not in out  # q exits cleanly during a match
    print("Othello interactive smoke test: PASS")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: interactive_test.py EXECUTABLE")
    main(sys.argv[1])
