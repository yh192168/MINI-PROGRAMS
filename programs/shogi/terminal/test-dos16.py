#!/usr/bin/env python3
"""Run the DOS COM Shogi game in DOSBox and compare output with the Linux build."""
from __future__ import annotations
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

def main(com_path: str, host_path: str) -> None:
    com = Path(com_path).resolve()
    host = Path(host_path).resolve()
    if not com.is_file() or not host.is_file():
        raise SystemExit("DOS COM and host reference executable must both exist")
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required")

    cases = ("7g7f\nq\n", "7g7e\nq\n", "q\n")
    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos16-") as temp:
        folder = Path(temp)
        shutil.copyfile(com, folder / "SHOGI.COM")
        for index, commands in enumerate(cases, 1):
            expected = subprocess.run(
                [str(host)], input=commands, text=True,
                stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                timeout=5, check=True,
            ).stdout.encode("ascii")
            (folder / "INPUT.TXT").write_bytes(commands.encode("ascii"))
            output = folder / "OUTPUT.TXT"
            if output.exists():
                output.unlink()
            dosbox_cmd = [
                "xvfb-run", "-a", "dosbox", "-noconsole",
                "-c", f"mount c {folder}",
                "-c", "c:",
                "-c", "SHOGI.COM < INPUT.TXT > OUTPUT.TXT",
                "-c", "exit",
            ]
            proc = subprocess.run(
                dosbox_cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                timeout=25, check=False,
            )
            if not output.is_file():
                raise AssertionError(
                    f"case {index}: DOSBox did not create OUTPUT.TXT; "
                    f"stdout={proc.stdout[-400:]!r} stderr={proc.stderr[-400:]!r}"
                )
            actual = output.read_bytes()
            if actual != expected:
                limit = min(len(actual), len(expected))
                mismatch = next((i for i in range(limit) if actual[i] != expected[i]), limit)
                raise AssertionError(
                    f"case {index}: DOS/host output differs at byte {mismatch}; "
                    f"DOS={len(actual)} bytes, host={len(expected)} bytes; "
                    f"DOS excerpt={actual[max(0,mismatch-32):mismatch+64]!r}; "
                    f"host excerpt={expected[max(0,mismatch-32):mismatch+64]!r}"
                )
            print(f"DOS COM case {index}: PASS ({len(actual)} output bytes; exact host parity)")
    print(f"DOS 16-bit Shogi terminal verification: PASS ({com.stat().st_size} bytes)")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: test-dos16.py SHOGI.COM HOST_EXECUTABLE")
    main(sys.argv[1], sys.argv[2])
