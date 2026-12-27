#!/usr/bin/env python3
"""Verify IA-16 DOS COM terminal output against the native host executable."""
from __future__ import annotations
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

CASES = (
    "7g7e\n7g7f+\nP*7f\n0g7f\n7g7z\nP*0f\nP*7j\nABCDEFGHXYZ\n7g7f\nq\n",
    "7g7f\nq\n",
    "q\n",
)

def run_host(exe: Path, commands: str) -> bytes:
    p = subprocess.run([str(exe)], input=commands.encode("ascii"),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                       timeout=8, check=False)
    if p.returncode:
        raise AssertionError((p.returncode, p.stdout[-200:], p.stderr[-200:]))
    return p.stdout

def run_dos(com_name: str, folder: Path, commands: str, case: int) -> bytes:
    (folder / "INPUT.TXT").write_bytes(commands.encode("ascii"))
    out = folder / "OUTPUT.TXT"
    env = __import__("os").environ.copy()
    env["SDL_AUDIODRIVER"] = "dummy"
    last_error = None

    # Parallel GitHub Actions jobs occasionally fail to initialize Xvfb.
    # Retry only a display-startup failure; game/test failures remain fatal.
    for attempt in range(3):
        if out.exists():
            out.unlink()
        argv = [
            "xvfb-run", "-a", "-s", "-screen 0 640x480x16 -nolisten tcp",
            "dosbox", "-noconsole",
            "-c", f"mount c {folder}", "-c", "c:",
            "-c", com_name, "-c", "exit",
        ]
        proc = subprocess.run(
            argv, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
            timeout=25, check=False, env=env
        )
        if out.is_file():
            return out.read_bytes()

        stdout = proc.stdout[-500:]
        stderr = proc.stderr[-500:]
        last_error = (stdout, stderr)
        display_error = (
            b"Couldn't open X11 display" in stdout
            or b"cannot open display" in stdout.lower()
            or b"cannot open display" in stderr.lower()
        )
        if not display_error or attempt == 2:
            break
        __import__("time").sleep(0.25)

    assert last_error is not None
    stdout, stderr = last_error
    raise AssertionError(
        f"DOSBox case {case}: no output file after display retry; "
        f"stdout={stdout!r}, stderr={stderr!r}"
    )

def main(com_path: str, host_path: str) -> None:
    com, host = Path(com_path).resolve(), Path(host_path).resolve()
    if not com.is_file() or not host.is_file():
        raise SystemExit("DOS COM test image and host oracle are required")
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required")
    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos16-") as temp:
        folder = Path(temp)
        com_name = "SHOGITST.COM"
        shutil.copyfile(com, folder / com_name)
        for i, commands in enumerate(CASES, 1):
            expected = run_host(host, commands)
            actual = run_dos(com_name, folder, commands, i)
            if actual != expected:
                limit = min(len(actual), len(expected))
                at = next((k for k in range(limit) if actual[k] != expected[k]), limit)
                state_path = folder / "STATE.BIN"
                state = state_path.read_bytes().hex() if state_path.exists() else "missing"
                raise AssertionError(
                    f"DOS/host output mismatch in case {i} at byte {at}; "
                    f"DOS={len(actual)} B, host={len(expected)} B; "
                    f"DOS={actual[max(0,at-24):at+48]!r}; "
                    f"host={expected[max(0,at-24):at+48]!r}; "
                    f"STATE.BIN={state}"
                )
            print(f"DOS COM case {i}: PASS ({len(actual)} bytes, exact parity)")
    print(f"IA-16 DOS COM game parity: PASS ({com.stat().st_size} test-image bytes)")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: test-dos16.py TEST.COM HOST_EXECUTABLE")
    main(sys.argv[1], sys.argv[2])
