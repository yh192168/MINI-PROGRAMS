#!/usr/bin/env python3
"""PTY smoke test for the normal POSIX terminal game frontends."""
import os
import pty
import select
import subprocess
import sys
import time

if len(sys.argv) != 3 or sys.argv[1] not in ("pong", "tetris"):
    raise SystemExit("usage: reference_terminal_test.py pong|tetris EXECUTABLE")

game, executable = sys.argv[1:]
master, slave = pty.openpty()
proc = subprocess.Popen([executable], stdin=slave, stdout=slave, stderr=slave, close_fds=True)
os.close(slave)
output = bytearray()
start = time.monotonic()
deadline = start + 4.0
sent = False
try:
    while time.monotonic() < deadline:
        if not sent and time.monotonic() - start > 0.20:
            os.write(master, b"q")
            sent = True
        readable, _, _ = select.select([master], [], [], 0.05)
        if readable:
            try:
                output.extend(os.read(master, 8192))
            except OSError:
                break
        if proc.poll() is not None:
            break
    if proc.poll() is None:
        proc.kill()
        raise SystemExit(f"{game}: frontend did not exit after q input")
    if proc.returncode != 0:
        raise SystemExit(f"{game}: frontend exited with status {proc.returncode}")
    required = (b"YOU " if game == "pong" else b"Score ")
    if required not in output:
        raise SystemExit(f"{game}: status line was not rendered")
    if b"\x1b[?25l" not in output or b"\x1b[?25h" not in output:
        raise SystemExit(f"{game}: cursor hide/restore sequence missing")
    print(f"{game.capitalize()} reference PTY test: PASS")
finally:
    if proc.poll() is None:
        proc.kill()
        proc.wait()
    os.close(master)
