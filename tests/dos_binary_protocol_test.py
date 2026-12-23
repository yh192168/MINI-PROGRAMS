#!/usr/bin/env python3
"""Run the 16-bit DOS COM player under DOSBox using a batch-controlled test."""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from binary_protocol_test import encode_move, valid_reply


def run_dosbox(directory: Path, command: str, output_name: str) -> bytes:
    env = os.environ.copy()
    env.setdefault("SDL_AUDIODRIVER", "dummy")
    batch = directory / "run.bat"
    batch.write_text(
        "@echo off\r\n"
        "echo DOSBOX_READY > C:\\READY.TXT\r\n"
        + command + "\r\n"
        + "exit\r\n",
        encoding="ascii",
    )
    completed = subprocess.run(
        [
            "xvfb-run", "-a", "dosbox",
            "-c", f"mount c {directory}",
            "-c", "c:",
            "-c", "c:\\run.bat",
        ],
        cwd=directory,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        timeout=45,
        check=False,
    )
    stdout = completed.stdout.decode("utf-8", errors="replace")
    stderr = completed.stderr.decode("utf-8", errors="replace")
    if completed.returncode != 0 or not (directory / "READY.TXT").exists():
        raise SystemExit(
            f"DOSBox batch failed (code={completed.returncode}).\n"
            f"stdout:\n{stdout}\nstderr:\n{stderr}"
        )
    output_path = directory / output_name
    if not output_path.exists():
        raise SystemExit(
            f"DOSBox did not create {output_name}.\n"
            f"stdout:\n{stdout}\nstderr:\n{stderr}"
        )
    return output_path.read_bytes()


def main() -> None:
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "mini-shogi-dos.com")
    if not binary.is_file():
        raise SystemExit(f"missing COM binary: {binary}")
    binary = binary.resolve()

    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos-") as temporary:
        directory = Path(temporary)
        shutil.copy2(binary, directory / "MINI.COM")

        # Two legal White moves from the initial position. The COM program
        # must produce its first move and two replies, then exit on EOF.
        (directory / "INPUT.BIN").write_bytes(
            encode_move(24, 33) + encode_move(19, 28)
        )
        output = run_dosbox(
            directory,
            r"C:\MINI.COM < C:\INPUT.BIN > C:\OUTPUT.BIN",
            "OUTPUT.BIN",
        )
        if len(output) != 6:
            raise SystemExit(
                f"expected 3 two-byte replies (6 bytes), got {len(output)}: {output!r}"
            )
        for offset in range(0, len(output), 2):
            reply = output[offset : offset + 2]
            if not valid_reply(reply) or reply == b"\xff\xff":
                raise SystemExit(f"invalid DOS COM reply at {offset}: {reply!r}")

        # A pawn drop is illegal when Black has no pawn in hand. The program
        # should stop after its initial move rather than emit a second reply.
        (directory / "INPUT.BIN").write_bytes(bytes((0x80, 0)))
        invalid_output = run_dosbox(
            directory,
            r"C:\MINI.COM < C:\INPUT.BIN > C:\INVALID.BIN",
            "INVALID.BIN",
        )
        if len(invalid_output) != 2:
            raise SystemExit(
                "the COM player did not reject an illegal pawn drop; "
                f"output={invalid_output!r}"
            )

    print("16-bit DOS COM protocol tests passed.")


if __name__ == "__main__":
    main()
