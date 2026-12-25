#!/usr/bin/env python3
import subprocess, sys

program = sys.argv[1]
cases = {
    "12+30\n": ("42\n", 0),
    "-7 - 8\n": ("-15\n", 0),
    "9*9\n": ("81\n", 0),
    "-7/3\n": ("-2\n", 0),
    "2147483647+2147483647\n": ("4294967294\n", 0),
    "-2147483648/-1\n": ("2147483648\n", 0),
    "0/7\n": ("0\n", 0),
    "1/0\n": ("ERR\n", 1),
    "2147483648+0\n": ("ERR\n", 1),
    "1%2\n": ("ERR\n", 1),
    "abc\n": ("ERR\n", 1),
    "1+2x\n": ("ERR\n", 1),
    "1 + -2\n": ("-1\n", 0),
}
for data, (expected, status) in cases.items():
    p = subprocess.run([program], input=data.encode(), stdout=subprocess.PIPE)
    assert (p.stdout.decode(), p.returncode) == (expected, status), (data, p.stdout, p.returncode)
print(f"{len(cases)} calculator protocol cases passed")
