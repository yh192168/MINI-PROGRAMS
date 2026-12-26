#!/usr/bin/env python3
"""PTY smoke test for the freestanding terminal Tetris executable."""
import os
import pty
import select
import subprocess
import sys
import time

if len(sys.argv) != 2:
    raise SystemExit("usage: tiny_terminal_test.py TETRIS")

master, slave = pty.openpty()
proc = subprocess.Popen([sys.argv[1]], stdin=slave, stdout=slave, stderr=slave, close_fds=True)
os.close(slave)
output = bytearray()
start = time.monotonic()
deadline = start + 3.0
sent = False
try:
    while time.monotonic() < deadline:
        if not sent and time.monotonic() - start > 0.15:
            os.write(master, b"adws q")
            sent = True
        readable, _, _ = select.select([master], [], [], 0.05)
        if readable:
            try:
                output.extend(os.read(master, 4096))
            except OSError:
                break
        if proc.poll() is not None:
            break
    if proc.poll() is None:
        proc.kill()
        raise SystemExit("Tetris did not exit after q input")
    if proc.returncode != 0:
        raise SystemExit(f"Tetris exited with status {proc.returncode}")
    if b"Score " not in output or b"Lines " not in output or b"\x1b[?25h" not in output:
        raise SystemExit("Tetris did not render the status line or restore the cursor")
    print("Freestanding Tetris PTY test: PASS")
finally:
    if proc.poll() is None:
        proc.kill()
        proc.wait()
    os.close(master)
