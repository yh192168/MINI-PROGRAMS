#!/usr/bin/env python3
"""Protocol tests including a two-byte move split across separate writes."""
from __future__ import annotations

import os
import subprocess
import sys
import time

from binary_protocol_test import (
    encode_move,
    reject_illegal_board_move,
    reject_illegal_input,
    run_game,
    valid_reply,
)


def test_fragmented_frame(engine: str) -> None:
    process = subprocess.Popen(
        [engine],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    assert process.stdin is not None
    assert process.stdout is not None

    initial = process.stdout.read(2)
    if not valid_reply(initial) or initial == b"\xff\xff":
        process.kill()
        raise SystemExit(f"invalid initial move before fragmented-frame test: {initial!r}")

    frame = encode_move(24, 33)
    try:
        # Deliver one byte, allow the child to consume it and block waiting
        # for the second byte, then deliver the rest of the frame.
        os.write(process.stdin.fileno(), frame[:1])
        time.sleep(0.05)
        os.write(process.stdin.fileno(), frame[1:])
    except (BrokenPipeError, OSError) as exc:
        process.kill()
        raise SystemExit(f"engine rejected a fragmented two-byte frame: {exc}") from exc

    reply = process.stdout.read(2)
    if not valid_reply(reply):
        process.kill()
        raise SystemExit(f"invalid reply after fragmented move frame: {reply!r}")

    process.stdin.close()
    code = process.wait(timeout=5)
    stderr = process.stderr.read() if process.stderr is not None else b""
    if code != 0:
        raise SystemExit(f"engine exited with {code} after fragmented frame: {stderr!r}")


if __name__ == "__main__":
    engine = sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-overlapped"
    run_game(engine)
    reject_illegal_input(engine)
    reject_illegal_board_move(engine)
    test_fragmented_frame(engine)
    print("Freestanding fragmented-stream binary protocol tests passed.")
