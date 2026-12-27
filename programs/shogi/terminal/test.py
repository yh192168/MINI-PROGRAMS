#!/usr/bin/env python3
import re
import subprocess
import sys

exe = sys.argv[1]

def run(commands):
    p = subprocess.run([exe], input=commands, text=True,
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                       timeout=5, check=False)
    assert p.returncode == 0, (p.returncode, p.stdout, p.stderr)
    return p.stdout

s = run("7g7f\\nq\\n")
assert "SHOGI\\n" in s
assert "> " in s
assert re.search(r"(?m)^[a-i].{9}$", s), s
assert re.search(r"(?m)^=[1-9][a-i][1-9][a-i]\\+?$", s), s
assert "B:" in s and "W:" in s

s = run("7g7e\\nq\\n")
assert "!\\n" in s, s
assert not re.search(r"(?m)^=", s), s

s = run("q\\n")
assert "> " in s
assert not re.search(r"(?m)^=", s)
print("Compact terminal Shogi tests passed.")
