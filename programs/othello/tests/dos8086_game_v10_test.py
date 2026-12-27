#!/usr/bin/env python3
"""Full-match DOSBox verification for the 11-stride Othello v10 game."""
from __future__ import annotations
import random
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

DIRECTIONS=[(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]

def initial():
    b=["."]*64
    b[27]=b[36]="X"
    b[28]=b[35]="O"
    return b

def legal(board,side):
    other="O" if side=="X" else "X"
    out=[]
    for s,cell in enumerate(board):
        if cell!=".": continue
        r,c=divmod(s,8)
        for dr,dc in DIRECTIONS:
            rr,cc,seen=r+dr,c+dc,False
            while 0<=rr<8 and 0<=cc<8 and board[rr*8+cc]==other:
                rr+=dr;cc+=dc;seen=True
            if seen and 0<=rr<8 and 0<=cc<8 and board[rr*8+cc]==side:
                out.append(s);break
    return out

def play(board,side,s):
    other="O" if side=="X" else "X"
    out=board[:];out[s]=side
    r,c=divmod(s,8)
    for dr,dc in DIRECTIONS:
        rr,cc=r+dr,c+dc;line=[]
        while 0<=rr<8 and 0<=cc<8 and out[rr*8+cc]==other:
            line.append(rr*8+cc);rr+=dr;cc+=dc
        if line and 0<=rr<8 and 0<=cc<8 and out[rr*8+cc]==side:
            for x in line: out[x]=side
    return out

def game(seed):
    rng=random.Random(seed);board=initial();side="X";human=[];passes=0
    for _ in range(130):
        ms=legal(board,side)
        if not ms:
            other="O" if side=="X" else "X"
            if not legal(board,other):return human,board,passes
            side=other;passes+=1;continue
        if side=="X":
            s=rng.choice(ms);human.append(f"{'abcdefgh'[s%8]}{8-s//8}")
        else:s=min(ms)
        board=play(board,side,s);side="O" if side=="X" else "X"
    raise AssertionError("oracle did not terminate")

def run(folder,cmd):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run required")
    import os
    env=dict(os.environ);env["SDL_AUDIODRIVER"]="dummy"
    args=["xvfb-run","-a","dosbox","-noconsole","-c",f"mount c {folder}","-c","c:","-c",cmd,"-c","exit"]
    subprocess.run(args,env=env,capture_output=True,text=True,timeout=20,check=True)

def main(release,test):
    release=Path(release).resolve();test=Path(test).resolve()
    moves,want,passes=game(0)
    with tempfile.TemporaryDirectory(prefix="othello-v10-") as t:
        d=Path(t);shutil.copyfile(release,d/"OTHELLO.COM");shutil.copyfile(test,d/"OTHTEST.COM")
        (d/"PLAY.TXT").write_bytes(("a1"+"".join(moves)).encode("ascii"))
        run(d,"OTHELLO.COM < PLAY.TXT > PLAY.OUT")
        output=(d/"PLAY.OUT").read_bytes().decode("ascii","replace")
        x,o=want.count("X"),want.count("O");end="=" if x==o else "X" if x>o else "O"
        if not output.rstrip().endswith(end):
            raise AssertionError(f"release game did not end with {end}: {output[-1000:]}")
        (d/"MOVES.DAT").write_bytes(("a1"+"".join(moves)).encode("ascii"))
        run(d,"OTHTEST.COM")
        raw=(d/"RESULT.DAT").read_bytes()
        if len(raw)!=101:raise AssertionError(f"expected 101 dump bytes, got {len(raw)}")
        got=[]
        for r in range(8):
            for col in range(8):
                v=raw[(r+1)*10+col+1]
                got.append("X" if v==88 else "O" if v==79 else "." if v==32 else f"?{v:02x}")
        if got!=want:raise AssertionError(f"board mismatch\\nwant={''.join(want)}\\ngot={''.join(got)}")
        if raw[100]!=passes:raise AssertionError(f"passes {raw[100]} != {passes}")
        print(f"Othello v10: PASS ({release.stat().st_size} B, {x}-{o}, {passes} passes)")

if __name__=="__main__":
    if len(sys.argv)!=3:raise SystemExit("usage: v10-test RELEASE.COM TEST.COM")
    main(sys.argv[1],sys.argv[2])
