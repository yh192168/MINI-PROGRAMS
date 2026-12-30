#!/usr/bin/env python3
"""Check Black-hand formatting for all counts in the standard-start range."""
from __future__ import annotations

import subprocess
import sys

PIECES = "PLNSGBR"
EXPECTED = ["B:-\n"]
for count in range(1, 19):
    digits = str(count)
    EXPECTED.append(f"B: P{digits}\n")
expected = "".join(EXPECTED)

def main(executable: str) -> None:
    proc = subprocess.run(
        [executable],
        stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        timeout=5,
        check=False,
    )
    if proc.returncode != 0:
        raise SystemExit(
            f"hand formatter exited {proc.returncode}: {proc.stderr!r}"
        )
    if proc.stdout != expected:
        raise SystemExit(
            "hand formatter output mismatch\n"
            f"expected={expected!r}\nactual={proc.stdout!r}"
        )
    print("Hand formatter counts 0..18 passed.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: hand_bound_test.py EXECUTABLE")
    main(sys.argv[1])
