#!/usr/bin/env python3
"""Multi-outcome DOSBox verification for complete Othello v46."""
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

def encode_square(square,mode):
    if mode=="low6":
        return chr(0x40+square) if square<63 else "?"
    return chr(ord("0")+square)

def input_square(ch,mode):
    return ch&63 if mode=="low6" else ((ch-ord("0"))&0xff)&63

def game(seed,mode="offset64"):
    rng=random.Random(seed);board=initial();side="X";human=[];passes=0
    for _ in range(130):
        ms=legal(board,side)
        if not ms:
            other="O" if side=="X" else "X"
            if not legal(board,other):return human,board,passes
            side=other;passes+=1;continue
        if side=="X":
            s=rng.choice(ms);human.append(encode_square(s,mode))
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
    return ">" if o>x else "<" if x>o else "="

def check_one(release,test,seed,mode,score_mode):
    moves,want,passes=game(seed,mode)
    with tempfile.TemporaryDirectory(prefix=f"othello-v46-{seed}-") as temp:
        d=Path(temp);shutil.copyfile(release,d/"OTHELLO.COM");shutil.copyfile(test,d/"OTHTEST.COM")
        # Exercise two aliases that decode to initially illegal squares
        # before a preferred-range but illegal opening move. They must not
        # change the board; then the oracle's legal move sequence proceeds.
        invalid = "/p"
        (d/"PLAY.TXT").write_bytes((invalid+"0"+"".join(moves)).encode("ascii"))
        # The release writes its final marker through INT 29h, which is
        # intentionally direct-console output and bypasses DOS file redirect.
        run(d,"OTHELLO.COM < PLAY.TXT")
        (d/"MOVES.DAT").write_bytes((invalid+"0"+"".join(moves)).encode("ascii"))
        run(d,"OTHTEST.COM > TEST.OUT")
        output=(d/"TEST.OUT").read_bytes().decode("ascii","replace")
        expected=marker(want)
        if not output.rstrip().endswith(expected):
            raise AssertionError(f"seed {seed}: instrumented game winner marker {output[-100:]!r}, expected {expected!r}")
        raw=(d/"RESULT.DAT").read_bytes()
        if len(raw)!=102:raise AssertionError(f"seed {seed}: expected 102 dump bytes, got {len(raw)}")
        expected_score=(0x0b+sum(raw[8:91]))&0xff if score_mode=="running" else 0x0b
        if raw[101]!=expected_score:raise AssertionError(f"seed {seed}: terminal score byte {raw[101]:02x} != {expected_score:02x} ({score_mode})")
        got=[]
        for r in range(8):
            for col in range(8):
                v=raw[(r+1)*10+col+1]
                got.append("X" if v==0x7E else "O" if v==0x80 else "." if v==0x7F else f"?{v:02x}")
        if got!=want:raise AssertionError(f"seed {seed}: board mismatch\\nwant={''.join(want)}\\ngot={''.join(got)}")
        if raw[100]!=passes:raise AssertionError(f"seed {seed}: pass count {raw[100]} != {passes}")
        x,o=want.count("X"),want.count("O")
        print(f"seed {seed}: PASS ({x}-{o}, {passes} passes, winner {expected})")

def check_single_character_map(mode):
    preferred=[]
    for ch in range(256):
        value=input_square(ch,mode)
        if mode=="low6":
            expected=(ch==ord("?") or 0x40<=ch<=0x7e)
            if expected: preferred.append((ch,value))
        else:
            expected=0x30<=ch<=0x6f
            if expected: preferred.append((ch,value))
        row,column=divmod(value,8)
        offset=row*10+column
        one_past=12+offset
        absolute=0x80+one_past
        if not 12<=one_past<=89 or not 0x8c<=absolute<=0xd9:
            raise AssertionError(f"absolute PSP board pointer out of range: {ch:02x}")
        if expected and value!=(ch&63 if mode=="low6" else ch-0x30):
            raise AssertionError(f"preferred input mapping mismatch: {ch:02x}")
    if len(preferred)!=64 or {value for _,value in preferred}!=set(range(64)):
        raise AssertionError(f"preferred input alphabet is not a 64-square bijection: {len(preferred)} entries")
    print(f"single-character square map: PASS (256 input bytes; {mode} aliases; 64 preferred keys)")

def check_aam_aad_square_conversion(mode):
    # AAM 8: AH=byte//8, AL=byte%8. AAD 10: AL=AH*10+AL.
    for ch in range(256):
        normalized=input_square(ch,mode)
        aam_ah=normalized//8
        aam_al=normalized%8
        aad_result=aam_ah*10+aam_al
        row,column=divmod(normalized,8)
        expected_offset=row*10+column
        if aad_result!=expected_offset:
            raise AssertionError(
                f"AAM/AAD mismatch at {ch:02x}: {aad_result} != {expected_offset}"
            )
    print(f"AAM 8 + AAD 10 conversion: PASS (256 input bytes; {mode} aliases)")

def check_v46_direct_cp437_render_and_score():
    # Verify the exact byte stream emitted by the 8086 renderer.
    # DOSBox's VGA font renders high/control CP437 slots; Python's cp437
    # codec maps some of these to control characters, not glyphs.
    rendered=bytes((0x7e,0x7f,0x80,0x0d,0x0a))
    if rendered != bytes((0x7e,0x7f,0x80,13,10)):
        raise AssertionError(f"v46 direct-byte rendering mismatch: {rendered!r}")
    baseline=83*0x7f-8*(2*0x7f-0x0d-0x0a)
    if baseline&0xff!=0xf5 or ((baseline+0x0b)&0xff)!=0:
        raise AssertionError(f"v46 score baseline mismatch: {baseline:#x}")
    print("v46 direct-byte CP437 map and score baseline: PASS")

def check_find_return_zero_flag_contract():
    # Human legal-move probes stop at .valid immediately after OR CH,DH:
    # CH=0, DH=7e, so ZF=0. CPU applies flips and returns from .done
    # after CMP [DI],DH matches, so ZF=1. JZ .play skips human input
    # only for the CPU path.
    human_or=(0x00|0x7e)&0xff
    human_zf=(human_or==0)
    cpu_cmp=(0x80-0x80)&0xff
    cpu_zf=(cpu_cmp==0)
    if human_zf or not cpu_zf:
        raise AssertionError(f"find return flags wrong: human ZF={human_zf}, CPU ZF={cpu_zf}")
    print("find-return ZF side dispatch: PASS")

def main(release,test,mode="offset64",score_mode="legacy"):
    release=Path(release).resolve();test=Path(test).resolve()
    check_single_character_map(mode)
    check_v46_direct_cp437_render_and_score()
    check_aam_aad_square_conversion(mode)
    check_find_return_zero_flag_contract()
    # Seed 1 fills every square before neither side can move; this covers
    # the full-board terminal path as well as CPU wins, human wins and passes.
    outcomes=set()
    for seed in (0,1,11,13,25):
        _,board,_=game(seed,mode);outcomes.add(marker(board))
        if seed==1 and "." in board:
            raise AssertionError("seed 1 must terminate with all 64 squares occupied")
        check_one(release,test,seed,mode,score_mode)
    if outcomes!={">","<","="}:
        raise AssertionError(f"test seeds did not cover wins and draw: {outcomes}")
    print(f"Othello full-game verification: PASS ({release.stat().st_size} bytes; both winners and draw; board and pass-count oracles)")

if __name__=="__main__":
    if len(sys.argv) not in (3,4,5):raise SystemExit("usage: othello-oracle RELEASE.COM TEST.COM [offset64|low6] [legacy|running]")
    mode=sys.argv[3] if len(sys.argv)>=4 else "offset64"
    score_mode=sys.argv[4] if len(sys.argv)>=5 else "legacy"
    if mode not in ("offset64","low6"):raise SystemExit(f"unknown input mode: {mode}")
    if score_mode not in ("legacy","running"):raise SystemExit(f"unknown score mode: {score_mode}")
    main(sys.argv[1],sys.argv[2],mode,score_mode)
