#!/usr/bin/env python3
"""Random-reachable-position differential test for Connect Four's compact selector."""
import random,struct,subprocess,sys
def won(b):
    for c in range(7):
        for r in range(6):
            v=b[c][r]
            if v==0:continue
            for dc,dr in ((1,0),(0,1),(1,1),(1,-1)):
                if all(0<=c+k*dc<7 and 0<=r+k*dr<6 and b[c+k*dc][r+k*dr]==v for k in range(4)):
                    return v
    return 0
def encode(b):
    x=o=0
    for c in range(7):
        for r in range(6):
            bit=1<<(c*7+r)
            if b[c][r]==1:x|=bit
            elif b[c][r]==2:o|=bit
    return x,o
def legal(b):
    return [c for c in range(7) if b[c][5]==0]
def run(exe,x,o,turn):
    data=struct.pack("<QQB",x,o,turn)
    r=subprocess.run([exe],input=data,stdout=subprocess.PIPE,check=True)
    if len(r.stdout)!=1:raise AssertionError(f"bad output: {r.stdout!r}")
    return r.stdout[0]
def main(exe):
    rng=random.Random(0x192);cases=0
    for game in range(250):
        b=[[0]*6 for _ in range(7)];turn=0
        for _ in range(43):
            x,o=encode(b);moves=legal(b);win=won(b)
            want=(moves[0] if moves else 7) if not win else 7
            got=run(exe,x,o,turn)
            if got!=want:raise AssertionError(f"game={game} turn={turn} expected={want} got={got}")
            cases+=1
            if not moves or win:break
            c=rng.choice(moves);r=next(i for i,v in enumerate(b[c]) if v==0)
            b[c][r]=1 if turn==0 else 2;turn^=1
            if won(b): # also check the terminal state on the next loop
                continue
    for bad in (b"",b"\0"*16):
        r=subprocess.run([exe],input=bad,stdout=subprocess.PIPE,check=True)
        if r.stdout!=b"\x08":raise AssertionError(f"short input not rejected: {r.stdout!r}")
    print(f"Connect Four tiny protocol: PASS ({cases} reachable positions, 2 malformed inputs)")
if __name__=="__main__":
    if len(sys.argv)!=2:raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
