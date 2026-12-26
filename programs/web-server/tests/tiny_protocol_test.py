#!/usr/bin/env python3
"""Loopback-only integration test for the one-request HTTP/1.0 server."""
import select
import socket
import subprocess
import sys

def exercise(exe, request, expected_status, expected_body):
    proc = subprocess.Popen([exe], stdin=subprocess.DEVNULL,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    try:
        ready, _, _ = select.select([proc.stdout], [], [], 5)
        if not ready:
            raise AssertionError("server did not publish its ephemeral port")
        port_bytes = proc.stdout.read(2)
        if len(port_bytes) != 2:
            raise AssertionError(f"port record truncated: {port_bytes!r}")
        port = int.from_bytes(port_bytes, "big")
        if not port:
            raise AssertionError("server announced port zero")

        with socket.create_connection(("127.0.0.1", port), timeout=5) as client:
            client.settimeout(5)
            client.sendall(request)
            client.shutdown(socket.SHUT_WR)
            chunks = []
            while True:
                block = client.recv(4096)
                if not block:
                    break
                chunks.append(block)
        response = b"".join(chunks)
        status_line = f"HTTP/1.0 {expected_status} ".encode()
        if not response.startswith(status_line):
            raise AssertionError(f"wrong status line: {response!r}")
        if b"\r\n\r\n" not in response:
            raise AssertionError("missing HTTP header terminator")
        body = response.split(b"\r\n\r\n", 1)[1]
        if body != expected_body:
            raise AssertionError(f"body mismatch: {body!r}")
        code = proc.wait(timeout=5)
        if code != 0:
            raise AssertionError(f"server exit code {code}")
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait(timeout=2)
        if proc.stdout:
            proc.stdout.close()
        if proc.stderr:
            proc.stderr.close()

def main(exe):
    exercise(exe, b"GET / HTTP/1.0\r\nHost: localhost\r\n\r\n",
             200, b"Hello, world!")
    exercise(exe, b"POST / HTTP/1.0\r\nHost: localhost\r\n\r\n",
             400, b"")
    exercise(exe, b"G", 400, b"")
    print("Tiny HTTP server loopback protocol: PASS (200, 400, short request)")
if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
