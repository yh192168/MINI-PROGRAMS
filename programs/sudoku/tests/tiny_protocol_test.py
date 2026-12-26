#!/usr/bin/env python3
"""Independent Sudoku result validator for the 81-byte input / 82-byte output protocol."""
import subprocess
import sys

PUZZLE = bytes([
    5,3,0,0,7,0,0,0,0,
    6,0,0,1,9,5,0,0,0,
    0,9,8,0,0,0,0,6,0,
    8,0,0,0,6,0,0,0,3,
    4,0,0,8,0,3,0,0,1,
    7,0,0,0,2,0,0,0,6,
    0,6,0,0,0,0,2,8,0,
    0,0,0,4,1,9,0,0,5,
    0,0,0,0,8,0,0,7,9
])
HARD = bytes([
    1,0,0,0,0,7,0,9,0,
    0,3,0,0,2,0,0,0,8,
    0,0,9,6,0,0,5,0,0,
    0,0,5,3,0,0,9,0,0,
    0,1,0,0,8,0,0,0,2,
    6,0,0,0,0,4,0,0,0,
    3,0,0,0,0,0,0,1,0,
    0,4,0,0,0,0,0,0,7,
    0,0,7,0,0,0,3,0,0
])
UNIQUE = bytes([
    5,3,4,6,7,8,9,1,2,
    6,7,2,1,9,5,3,4,8,
    1,9,8,3,4,2,5,6,7,
    8,5,9,7,6,1,4,2,3,
    4,2,6,8,5,3,7,9,1,
    7,1,3,9,2,4,8,5,6,
    9,6,1,5,3,7,2,8,4,
    2,8,7,4,1,9,6,3,5,
    3,4,5,2,8,6,1,7,9
])

def valid_solution(puzzle, result):
    if len(result) != 81 or any(v < 1 or v > 9 for v in result):
        return False
    for r in range(9):
        if set(result[r*9:r*9+9]) != set(range(1,10)):
            return False
        if {result[c*9+r] for c in range(9)} != set(range(1,10)):
            return False
    for br in range(3):
        for bc in range(3):
            box = {result[(br*3+r)*9+bc*3+c]
                   for r in range(3) for c in range(3)}
            if box != set(range(1,10)):
                return False
    return all(not given or result[i] == given
               for i, given in enumerate(puzzle))

def run(exe, packet):
    return subprocess.run([exe], input=packet, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, check=False, timeout=15)

def check(exe, puzzle, expected_status):
    result = run(exe, puzzle)
    if result.returncode != 0:
        raise AssertionError(f"solver exit {result.returncode}")
    if len(result.stdout) != 82:
        raise AssertionError(f"expected 82 bytes, got {len(result.stdout)}")
    status, board = result.stdout[0], result.stdout[1:]
    if status != expected_status:
        raise AssertionError(f"status {status} != {expected_status}")
    if status:
        if not valid_solution(puzzle, board):
            raise AssertionError("returned board is not a valid Sudoku solution")
    elif any(board):
        raise AssertionError("no-solution output must be zero-filled")

def main(exe):
    check(exe, PUZZLE, 1)
    check(exe, HARD, 1)
    check(exe, bytes(81), 2)
    duplicate = bytearray(81)
    duplicate[0] = duplicate[1] = 1
    check(exe, bytes(duplicate), 0)
    invalid = bytearray(81)
    invalid[-1] = 10
    check(exe, bytes(invalid), 0)

    impossible = bytearray(81)
    for c in range(1, 9):
        impossible[c] = c
    for r, digit in enumerate((3,4,2,5,6,7,8,9), start=1):
        impossible[r*9] = digit
    check(exe, bytes(impossible), 0)

    for malformed in (b"", bytes(80)):
        result = run(exe, malformed)
        if result.returncode == 0 or result.stdout:
            raise AssertionError("short input accepted")

    trailing = run(exe, PUZZLE + b"ignored")
    if trailing.returncode != 0 or len(trailing.stdout) != 82:
        raise AssertionError("trailing-input contract failed")
    if trailing.stdout[0] != 1 or trailing.stdout[1:] != UNIQUE:
        raise AssertionError("trailing-input output mismatch")
    print("Sudoku tiny protocol: PASS (6 puzzle classes incl. sparse hard puzzle, 2 short inputs)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
