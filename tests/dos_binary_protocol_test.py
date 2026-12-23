#!/usr/bin/env python3
"""Run the 16-bit DOS COM player under DOSBox using redirected standard handles."""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from binary_protocol_test import encode_move, valid_reply


def run_dosbox(directory: Path, command: str) -> None:
    env = os.environ.copy()
    env.setdefault("SDL_AUDIODRIVER", "dummy")
    command = (
        command.replace("mini.com", r"c:\\mini.com")
        .replace("input.bin", r"c:\\input.bin")
        .replace("output.bin", r"c:\\output.bin")
        .replace("invalid.bin", r"c:\\invalid.bin")
    )
    completed = subprocess.run(
        [
            "xvfb-run", "-a", "dosbox",
            "-c", f"mount c {directory}",
            "-c", "c:",
            "-c", r"echo DOSBOX_READY > c:\\ready.txt",
            "-c", r"dir c:\\",
            "-c", command,
            "-c", "exit",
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
    if completed.returncode != 0 or not (directory / "ready.txt").exists():
        raise SystemExit(
            f"DOSBox failed (code={completed.returncode}).\\n"
            f"stdout:\\n{stdout}\\nstderr:\\n{stderr}"
        )
    if not (directory / "output.bin").exists() and command.startswith("mini.com"):
        raise SystemExit(
            f"DOSBox did not create the redirected output file.\\n"
            f"stdout:\\n{stdout}\\nstderr:\\n{stderr}"
        )


def main() -> None:
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "mini-shogi-dos.com")
    if not binary.is_file():
        raise SystemExit(f"missing COM binary: {binary}")
    binary = binary.resolve()

    with tempfile.TemporaryDirectory(prefix="mini-shogi-dos-") as temporary:
        directory = Path(temporary)
        shutil.copy2(binary, directory / "mini.com")

        # Two legal White moves from the initial position. The COM program
        # must produce its first move and two replies, then exit on EOF.
        (directory / "input.bin").write_bytes(
            encode_move(24, 33) + encode_move(19, 28)
        )
        run_dosbox(directory, "mini.com < input.bin > output.bin")
        output = (directory / "output.bin").read_bytes()
        if len(output) != 6:
            raise SystemExit(
                f"expected 3 two-byte replies (6 bytes), got {len(output)}: {output!r}"
            )
        for offset in range(0, len(output), 2):
            reply = output[offset : offset + 2]
            if not valid_reply(reply) or reply == b"\\xff\\xff":
                raise SystemExit(f"invalid DOS COM reply at {offset}: {reply!r}")

        # A pawn drop is illegal when Black has no pawn in hand. The program
        # should stop after its initial move rather than emit a second reply.
        (directory / "input.bin").write_bytes(bytes((0x80, 0)))
        run_dosbox(directory, "mini.com < input.bin > invalid.bin")
        invalid_output = (directory / "invalid.bin").read_bytes()
        if len(invalid_output) != 2:
            raise SystemExit(
                "the COM player did not reject an illegal pawn drop; "
                f"output={invalid_output!r}"
            )

    print("16-bit DOS COM protocol tests passed.")


if __name__ == "__main__":
    main()
