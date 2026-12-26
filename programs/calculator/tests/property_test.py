#!/usr/bin/env python3
"""Deterministic arithmetic and parser boundary tests for tiny calculator ELFs."""
import random
import subprocess
import sys

PROGRAM = sys.argv[1]
MIN = -(1 << 31)
MAX = (1 << 31) - 1

def run(expression: str):
    p = subprocess.run([PROGRAM], input=expression.encode(), stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, check=False)
    return p.stdout.decode(), p.returncode

def trunc_div(a: int, b: int) -> int:
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q

checked = 0
edges = [MIN, MIN + 1, -100000, -10, -1, 0, 1, 10, 100000, MAX - 1, MAX]
for a in edges:
    for b in edges:
        for op in "+-*":
            result = a + b if op == "+" else a - b if op == "-" else a * b
            got = run(f"{a} {op} {b}\n")
            want = (f"{result}\n", 0)
            assert got == want, (a, op, b, got, want)
            checked += 1
        if b:
            result = trunc_div(a, b)
            got = run(f"{a}/{b}\n")
            want = (f"{result}\n", 0)
            assert got == want, (a, "/", b, got, want)
            checked += 1
        else:
            assert run(f"{a}/0\n") == ("ERR\n", 1)
            checked += 1

rng = random.Random(0x192168)
for _ in range(80):
    a = rng.randint(MIN, MAX)
    b = rng.randint(MIN, MAX)
    op = rng.choice("+-*/")
    if op == "/":
        if b == 0:
            b = 1
        result = trunc_div(a, b)
    elif op == "+":
        result = a + b
    elif op == "-":
        result = a - b
    else:
        result = a * b
    got = run(f" {a}\t{op}  {b} \n")
    want = (f"{result}\n", 0)
    assert got == want, (a, op, b, got, want)
    checked += 1

invalid = [
    "", " ", "+", "-", "1", "1+", "+1+", "1 2", "1**2", "1//2",
    "2147483648+0", "-2147483649+0", "0+2147483648",
    "1+2x", "1%2", "1/0", "1+\t", "1\n2", "１２+３",
]
for expression in invalid:
    assert run(expression) == ("ERR\n", 1), (expression, run(expression))
    checked += 1

print(f"Calculator arithmetic/property tests passed: {checked} cases")
