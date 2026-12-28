#!/usr/bin/env python3
from pathlib import Path
import subprocess
import sys
import tempfile

com = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix="shogi-dos-engine-smoke-") as d:
    folder = Path(d)
    (folder / "ENGINE.COM").write_bytes(com.read_bytes())
    out = folder / "ENGINE.TXT"
    p = subprocess.run([
        "xvfb-run", "-a", "dosbox",
        "-c", f"mount c {folder}", "-c", "c:",
        "-c", "ENGINE.COM", "-c", "exit"
    ], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30)
    if not out.exists():
        raise SystemExit(
            f"IA-16 engine COM smoke failed: stdout={p.stdout!r}, stderr={p.stderr!r}"
        )
    data = out.read_bytes()
    if data != b"ENGINE PASS":
        raise SystemExit(f"IA-16 engine smoke returned {data!r}")
    print("IA-16 position_start + pseudo-legal generation + legal move: PASS")
