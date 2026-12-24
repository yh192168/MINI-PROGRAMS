#!/usr/bin/env python3
"""Run DOS COM protocol tests in one DOSBox session."""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from binary_protocol_test import encode_move, valid_reply


def run_dosbox(directory: Path, commands: list[str]) -> None:
    env = os.environ.copy()
    env.setdefault("SDL_AUDIODRIVER", "dummy")
    batch = directory / "RUN.BAT"
    batch.write_text(
        "@echo off\r\n"
        "echo DOSBOX_READY > C:\\READY.TXT\r\n"
        + "\r\n".join(commands)
        + "\r\nexit\r\n",
        encoding="ascii",
    )
    completed = subprocess.run(
        [
            "xvfb-run", "-a", "dosbox",
            "-c", f"mount c {directory}",
            "-c", "c:",
            "-c", "c:\\RUN.BAT",
        ],
        cwd=directory,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        timeout=60,
        check=False,
    )
    stdout = completed.stdout.decode("utf-8", errors="replace")
    stderr = completed.stderr.decode("utf-8", errors="replace")
    if completed.returncode != 0 or not (directory / "READY.TXT").exists():
        raise SystemExit(
            f"DOSBox batch failed (code={completed.returncode}).\n"
            f"stdout:\n{stdout}\nstderr:\n{stderr}"
        )


def main() -> None:
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "mini-shogi-dos.com")
    if not binary.is_file():
        raise SystemExit(f"missing COM binary: {binary}")
    binary = binary.resolve()

    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos-") as temporary:
        directory = Path(temporary)
        shutil.copy2(binary, directory / "MINI.COM")

        # Legal White moves from the standard initial position. The COM
        # program must produce its opening move and two subsequent replies.
        (directory / "INPUT.BIN").write_bytes(
            encode_move(24, 33) + encode_move(19, 28)
        )
        # Black has no pawn in hand at the start, so a pawn drop is illegal.
        (directory / "ILLEGAL.BIN").write_bytes(bytes((0x80, 0)))

        run_dosbox(
            directory,
            [
                r"C:\MINI.COM < C:\INPUT.BIN > C:\OUTPUT.BIN",
                r"C:\MINI.COM < C:\ILLEGAL.BIN > C:\INVALID.BIN",
            ],
        )

        output = (directory / "OUTPUT.BIN").read_bytes()
        if len(output) != 6:
            raise SystemExit(
                f"expected 3 two-byte replies (6 bytes), got {len(output)}: {output!r}"
            )
        for offset in range(0, len(output), 2):
            reply = output[offset : offset + 2]
            if not valid_reply(reply) or reply == b"\xff\xff":
                raise SystemExit(f"invalid DOS COM reply at {offset}: {reply!r}")

        invalid_output = (directory / "INVALID.BIN").read_bytes()
        if len(invalid_output) != 2:
            raise SystemExit(
                "the COM player did not reject an illegal pawn drop; "
                f"output={invalid_output!r}"
            )

    print("16-bit DOS COM protocol tests passed in a single DOSBox session.")


if __name__ == "__main__":
    main()
