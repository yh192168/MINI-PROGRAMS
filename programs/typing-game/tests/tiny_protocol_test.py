#!/usr/bin/env python3
"""Input/output and score checks for the fixed-phrase terminal typing game."""
import re
import subprocess
import sys

TARGET = b"SMALL CODE BUILDS FAST"

def run(exe, data):
    return subprocess.run([exe], input=data, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False)

def check(exe, data, expected_correct, expected_accuracy):
    result = run(exe, data)
    if result.returncode != 0:
        raise AssertionError(f"exit={result.returncode}: {result.stderr!r}")
    if b"Type: " + TARGET + b"\n" not in result.stdout:
        raise AssertionError(f"challenge prompt missing: {result.stdout!r}")
    match = re.search(
        rb"Correct: (\d+)/22 Accuracy: (\d+)% Time: (\d+) ms WPM: (\d+)\n",
        result.stdout
    )
    if not match:
        raise AssertionError(f"result line malformed: {result.stdout!r}")
    correct, accuracy, elapsed, wpm = map(int, match.groups())
    if (correct, accuracy) != (expected_correct, expected_accuracy):
        raise AssertionError(f"score {(correct, accuracy)} != "
                             f"{(expected_correct, expected_accuracy)}")
    if elapsed < 1 or wpm < 0:
        raise AssertionError(f"invalid timing result: {elapsed=}, {wpm=}")
    return elapsed, wpm

def main(exe):
    check(exe, TARGET + b"\n", 22, 100)
    check(exe, b"small code builds fast\n", 3, 13)
    check(exe, b"SMALL\n", 5, 22)
    check(exe, b"SMALL CODE BUILDS FAST extra\n", 22, 100)
    for partial in (b"", b"SMALL"):
        result = run(exe, partial)
        if result.returncode == 0:
            raise AssertionError("EOF without a line terminator accepted")
    print("Typing game tiny terminal protocol: PASS (4 score cases, EOF rejection)")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
