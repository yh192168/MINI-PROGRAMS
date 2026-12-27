#!/usr/bin/env python3
from pathlib import Path
import subprocess
import sys
import tempfile

com = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix="shogi-dos-c-smoke-") as d:
    folder = Path(d)
    (folder / "CSMOKE.COM").write_bytes(com.read_bytes())
    out = folder / "CSMOKE.TXT"
    p = subprocess.run([
        "xvfb-run", "-a", "dosbox",
        "-c", f"mount c {folder}", "-c", "c:",
        "-c", "CSMOKE.COM", "-c", "exit"
    ], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30)
    if not out.exists():
        raise SystemExit(
            f"IA-16 C COM smoke failed: stdout={p.stdout!r}, stderr={p.stderr!r}"
        )
    data = out.read_bytes()
    if data != b"IA16 C ENTRY OK":
        raise SystemExit(f"unexpected C COM output: {data!r}")
    print("IA-16 C function call, stack frame, data segment and DOS I/O: PASS")
