#!/usr/bin/env python3
from pathlib import Path
import subprocess, sys, tempfile

com = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix="shogi-dos-smoke-") as d:
    folder = Path(d)
    (folder / "SMOKE.COM").write_bytes(com.read_bytes())
    out = folder / "SMOKE.TXT"
    try:
        p = subprocess.run([
            "xvfb-run", "-a", "dosbox",
            "-c", f"mount c {folder}", "-c", "c:",
            "-c", "SMOKE.COM", "-c", "exit"
        ], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30)
    except subprocess.TimeoutExpired as exc:
        raise SystemExit(
            "DOSBox did not exit after COM test; "
            f"stdout={exc.stdout!r}, stderr={exc.stderr!r}"
        )
    if not out.exists():
        raise SystemExit(f"DOS COM smoke failed: stdout={p.stdout!r} stderr={p.stderr!r}")
    data = out.read_bytes()
    if data != b"IA16 COM START OK":
        raise SystemExit(f"unexpected DOS COM smoke output: {data!r}")
    print("IA-16 DOS COM startup and DOS file API: PASS")
