#!/usr/bin/env python3
"""Protocol oracle for the compact normal-play Nim solver."""
import random,subprocess,sys
def oracle(piles):
    if not piles:return (255,255)
    x=0
    for n in piles:x^=n
    if x:
        for i,n in enumerate(piles):
            target=n^x
            if target<n:return (i,n-target)
        raise AssertionError("xor winning move not found")
    for i,n in enumerate(piles):
        if n:return (i,1)
    return (255,0)
def run(exe,piles):
    data=bytes([len(piles),*piles])
    r=subprocess.run([exe],input=data,stdout=subprocess.PIPE,check=True)
    if len(r.stdout)!=2:raise AssertionError(f"bad output {r.stdout!r}")
    return tuple(r.stdout)
def main(exe):
    rng=random.Random(0x192);cases=[[1],[3,4,5],[1,2,3],[0,0,0],[255,255],[1,0,255]]
    for _ in range(500):cases.append([rng.randrange(256) for _ in range(rng.randrange(1,33))])
    for i,piles in enumerate(cases):
        want=oracle(piles);got=run(exe,piles)
        if got!=want:raise AssertionError(f"case {i}: {piles!r}, expected={want}, got={got}")
    for malformed in (b"",b"\0",b"\x21"):
        r=subprocess.run([exe],input=malformed,stdout=subprocess.PIPE,check=True)
        if r.stdout!=b"\xff\xff":raise AssertionError(f"invalid input accepted: {r.stdout!r}")
    print(f"Nim tiny protocol: PASS ({len(cases)} valid and 3 invalid inputs)")
if __name__=="__main__":
    if len(sys.argv)!=2:raise SystemExit("usage: tiny_protocol_test.py EXECUTABLE")
    main(sys.argv[1])
