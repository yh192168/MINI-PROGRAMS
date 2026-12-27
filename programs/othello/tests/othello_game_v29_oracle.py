#!/usr/bin/env python3
"""Multi-outcome DOSBox verification for complete Othello v29."""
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
            for x in line:out[x]=side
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
            s=rng.choice(ms);human.append(f"{'abcdefgh'[s%8]}{s//8+1}")
        else:s=min(ms)
        board=play(board,side,s);side="O" if side=="X" else "X"
    raise AssertionError("oracle did not terminate")

def run(folder,cmd):
    if not shutil.which("dosbox") or not shutil.which("xvfb-run"):
        raise SystemExit("DOSBox and xvfb-run are required")
    import os
    env=dict(os.environ);env["SDL_AUDIODRIVER"]="dummy"
    args=["xvfb-run","-a","dosbox","-noconsole","-c",f"mount c {folder}","-c","c:","-c",cmd,"-c","exit"]
    subprocess.run(args,env=env,capture_output=True,text=True,timeout=20,check=True)

def marker(board):
    x,o=board.count("X"),board.count("O")
    return ">" if x>o else "<" if o>x else "="

def check_one(release,test,seed):
    moves,want,passes=game(seed)
    with tempfile.TemporaryDirectory(prefix=f"othello-v29-{seed}-") as temp:
        d=Path(temp);shutil.copyfile(release,d/"OTHELLO.COM");shutil.copyfile(test,d/"OTHTEST.COM")
        # Exercise the packed-coordinate range checks before an in-range but
        # illegal opening move. Each malformed pair must be rejected without
        # changing the board; then the oracle's legal move sequence proceeds.
        invalid = "A1a0i1a9a:"
        (d/"PLAY.TXT").write_bytes((invalid+"a1"+"".join(moves)).encode("ascii"))
        run(d,"OTHELLO.COM < PLAY.TXT > PLAY.OUT")
        output=(d/"PLAY.OUT").read_bytes().decode("ascii","replace")
        expected=marker(want)
        if not output.rstrip().endswith(expected):
            raise AssertionError(f"seed {seed}: release COM winner marker {output[-100:]!r}, expected {expected!r}")
        (d/"MOVES.DAT").write_bytes((invalid+"a1"+"".join(moves)).encode("ascii"))
        run(d,"OTHTEST.COM")
        raw=(d/"RESULT.DAT").read_bytes()
        if len(raw)!=101:raise AssertionError(f"seed {seed}: expected 101 dump bytes, got {len(raw)}")
        got=[]
        for r in range(8):
            for col in range(8):
                v=raw[(r+1)*10+col+1]
                got.append("X" if v==62 else "O" if v==60 else "." if v==61 else f"?{v:02x}")
        if got!=want:raise AssertionError(f"seed {seed}: board mismatch\\nwant={''.join(want)}\\ngot={''.join(got)}")
        if raw[100]!=passes:raise AssertionError(f"seed {seed}: pass count {raw[100]} != {passes}")
        x,o=want.count("X"),want.count("O")
        print(f"seed {seed}: PASS ({x}-{o}, {passes} passes, winner {expected})")

def check_aad_coordinate_conversion():
    # The machine code swaps input into AX, subtracts the ASCII origins, tests
    # both bytes with F8F8h, then uses AAD (base 10) for row*10+column.
    for column_char in range(256):
        for row_char in range(256):
            column = (column_char - ord("a")) & 0xff
            row = (row_char - ord("1")) & 0xff
            ax = (row << 8) | column
            actual = (ax & 0xF8F8) == 0
            expected = (ord("a") <= column_char <= ord("h") and
                        ord("1") <= row_char <= ord("8"))
            if actual != expected:
                raise AssertionError(
                    f"AAD coordinate mask mismatch: col={column_char:02x} row={row_char:02x}"
                )
            if actual:
                # AAD sets AL = old_AH * 10 + old_AL (modulo 256), AH = 0.
                aad_ax = (row << 8) | column
                aad_al = ((aad_ax >> 8) * 10 + (aad_ax & 0xff)) & 0xff
                aad_result = aad_al
                expected_offset = row * 10 + column
                if aad_result != expected_offset:
                    raise AssertionError(
                        f"AAD offset mismatch: {row},{column} -> {aad_result}, "
                        f"expected {expected_offset}"
                    )
    print("AAD coordinate conversion: PASS (65,536 byte pairs)")

def main(release,test):
    release=Path(release).resolve();test=Path(test).resolve()
    check_aad_coordinate_conversion()
    # These fixed seeds exercise CPU wins, human wins, and forced-pass cases.
    outcomes=set()
    for seed in (0,11,13,25):
        _,board,_=game(seed);outcomes.add(marker(board))
        check_one(release,test,seed)
    if outcomes!={">","<","="}:
        raise AssertionError(f"test seeds did not cover wins and draw: {outcomes}")
    print(f"Othello v29 full-game verification: PASS ({release.stat().st_size} bytes; both winners and draw; board and pass-count oracles)")

if __name__=="__main__":
    if len(sys.argv)!=3:raise SystemExit("usage: v29-oracle RELEASE.COM TEST.COM")
    main(sys.argv[1],sys.argv[2])
