#!/usr/bin/env python3
import socket
import subprocess
import time
import sys

proc = subprocess.Popen([sys.argv[1]])
try:
    for _ in range(100):
        try:
            with socket.create_connection(("127.0.0.1", 8080), timeout=0.1) as s:
                s.sendall(b"GET / HTTP/1.0\r\nHost: localhost\r\n\r\n")
                response = s.recv(1024)
            break
        except OSError:
            time.sleep(0.01)
    else:
        raise AssertionError("server did not accept a loopback connection")
    assert response.startswith(b"HTTP/1.0 200 OK\r\n"), response
    assert response.endswith(b"MINI!\n"), response
    proc.wait(timeout=2)
    assert proc.returncode == 0
    print("Tiny HTTP loopback test passed")
finally:
    if proc.poll() is None:
        proc.terminate()
        proc.wait(timeout=2)
