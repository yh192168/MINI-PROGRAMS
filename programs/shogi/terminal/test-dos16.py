#!/usr/bin/env python3
"""Compare the IA-16 GCC DOS COM game's output with the native terminal build."""
from __future__ import annotations
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

def run_host(exe: Path, commands: str) -> bytes:
    p = subprocess.run([str(exe)], input=commands.encode("ascii"),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                       timeout=8, check=False)
    if p.returncode:
        raise AssertionError((p.returncode, p.stdout[-200:], p.stderr[-200:]))
    return p.stdout

def run_dos(com: Path, folder: Path, commands: str, case: int) -> bytes:
    (folder / "INPUT.TXT").write_bytes(commands.encode("ascii"))
    out = folder / "OUTPUT.TXT"
    if out.exists():
        out.unlink()
    argv = [
        "xvfb-run", "-a", "dosbox", "-noconsole",
        "-c", f"mount c {folder}", "-c", "c:",
        "-c", "SHOGI.COM < INPUT.TXT > OUTPUT.TXT", "-c", "exit",
    ]
    proc = subprocess.run(argv, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          timeout=25, check=False)
    if not out.is_file():
        raise AssertionError(
            f"DOSBox case {case}: no output file; "
            f"stdout={proc.stdout[-300:]!r}, stderr={proc.stderr[-300:]!r}"
        )
    return out.read_bytes()

def main(com_path: str, host_path: str) -> None:
    com, host = Path(com_path).resolve(), Path(host_path).resolve()
    if not com.is_file() or not host.is_file():
        raise SystemExit("DOS COM and host executable are required")
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required")
    cases = ("7g7e\n7g7f+\nP*7f\n7g7f\nq\n", "q\n")
    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos16-") as temp:
        folder = Path(temp)
        shutil.copyfile(com, folder / "SHOGI.COM")
        for i, commands in enumerate(cases, 1):
            expected = run_host(host, commands)
            actual = run_dos(com, folder, commands, i)
            if actual != expected:
                lim = min(len(actual), len(expected))
                at = next((k for k in range(lim) if actual[k] != expected[k]), lim)
                raise AssertionError(
                    f"case {i}: DOS/host output differs at {at}; "
                    f"DOS={len(actual)} B, host={len(expected)} B; "
                    f"DOS={actual[max(0,at-24):at+48]!r}; "
                    f"host={expected[max(0,at-24):at+48]!r}"
                )
            print(f"DOS COM case {i}: PASS ({len(actual)} bytes, exact parity)")
    print(f"IA-16 DOS COM terminal parity: PASS ({com.stat().st_size} bytes)")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: test-dos16.py SHOGI.COM HOST_EXECUTABLE")
    main(sys.argv[1], sys.argv[2])
