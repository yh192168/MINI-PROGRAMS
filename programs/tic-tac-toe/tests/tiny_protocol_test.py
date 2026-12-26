#!/usr/bin/env python3
"""Differential protocol test for the compact Tic-Tac-Toe move selector."""
import random
import subprocess
import sys

WINS=(0x007,0x038,0x1c0,0x049,0x092,0x124,0x111,0x054)
def status(x,o,turn):
    if turn not in (0,1) or (x|o)&~0x1ff or x&o:return 10
    xw=any(x&m==m for m in WINS);ow=any(o&m==m for m in WINS)
    if xw and ow:return 10
    if xw or ow:return 9
    if (x|o)==0x1ff:return 9
    return next((i for i in range(9) if not ((x|o)&(1<<i))),9)
def run(exe,x,o,turn):
    data=bytes((x&255,x>>8,o&255,o>>8,turn))
    r=subprocess.run([exe],input=data,stdout=subprocess.PIPE,check=True)
    if len(r.stdout)!=1:raise AssertionError(f"bad output length: {r.stdout!r}")
    return r.stdout[0]
def main(exe):
    positions=[(0,0,0),(0x007,0x038,0),(0x1c0,0,1),(0x155,0x0aa,1),
               (0x1ff,0,0),(0x200,0,0),(1,1,0),(0x007,0x038,2)]
    rng=random.Random(0x192)
    for _ in range(1000):
        cells=list(range(9));rng.shuffle(cells)
        x=o=0;turn=0
        for sq in cells[:rng.randrange(10)]:
            if turn==0:x|=1<<sq
            else:o|=1<<sq
            turn^=1
            if any((x&m)==m for m in WINS) or any((o&m)==m for m in WINS):break
        positions.append((x,o,turn))
    for i,(x,o,turn) in enumerate(positions):
        want=status(x,o,turn);got=run(exe,x,o,turn)
        if got!=want:raise AssertionError(f"case {i}: expected {want}, got {got}, x={x:#x}, o={o:#x}, turn={turn}")
    print(f"Tic-Tac-Toe tiny protocol: PASS ({len(positions)} positions)")
if __name__=="__main__":
    if len(sys.argv)!=2:raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
