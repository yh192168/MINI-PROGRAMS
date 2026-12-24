#!/usr/bin/env python3
"""Protocol tests when the referee guarantees every incoming move is legal."""
from __future__ import annotations

import subprocess
import sys

from binary_protocol_test import encode_move, valid_reply


def main() -> None:
    engine = sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-trusted"
    process = subprocess.Popen(
        [engine],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    assert process.stdin is not None
    assert process.stdout is not None

    first = process.stdout.read(2)
    if not valid_reply(first) or first == b"\xff\xff":
        process.kill()
        raise SystemExit(f"invalid opening move: {first!r}")

    # The external referee sends only legal moves from the standard game.
    for source, target in ((24, 33), (19, 28)):
        process.stdin.write(encode_move(source, target))
        process.stdin.flush()
        reply = process.stdout.read(2)
        if not valid_reply(reply):
            process.kill()
            raise SystemExit(f"invalid engine reply: {reply!r}")
        if reply == b"\xff\xff":
            break

    process.stdin.close()
    code = process.wait(timeout=5)
    error = process.stderr.read() if process.stderr is not None else b""
    if code != 0:
        raise SystemExit(f"engine exit {code}: {error!r}")

    print("Trusted-referee binary protocol tests passed.")


if __name__ == "__main__":
    main()
