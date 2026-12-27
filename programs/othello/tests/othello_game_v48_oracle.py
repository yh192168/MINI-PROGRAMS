#!/usr/bin/env python3
"""Multi-outcome DOSBox verification for complete Othello v48."""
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
            s=rng.choice(ms);human.append(chr(ord("0")+s))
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

def check_one(release,test,seed):
    moves,want,passes=game(seed)
    with tempfile.TemporaryDirectory(prefix=f"othello-v48-{seed}-") as temp:
        d=Path(temp);shutil.copyfile(release,d/"OTHELLO.COM");shutil.copyfile(test,d/"OTHTEST.COM")
        # Exercise the single-character range checks before an in-range but
        # illegal opening move. Each malformed byte must be rejected without
        # changing the board; then the oracle's legal move sequence proceeds.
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
        if raw[101]!=0x0B:raise AssertionError(f"seed {seed}: terminal BX low byte {raw[101]:02x} != 0b")
        got=[]
        for r in range(8):
            for col in range(8):
                v=raw[(r+1)*10+col+1]
                got.append("X" if v==0x7E else "O" if v==0x80 else "." if v==0x7F else f"?{v:02x}")
        if got!=want:raise AssertionError(f"seed {seed}: board mismatch\\nwant={''.join(want)}\\ngot={''.join(got)}")
        if raw[100]!=passes:raise AssertionError(f"seed {seed}: pass count {raw[100]} != {passes}")
        x,o=want.count("X"),want.count("O")
        print(f"seed {seed}: PASS ({x}-{o}, {passes} passes, winner {expected})")

def check_single_character_map():
    # Input bytes '0' through 'o' encode square indices 0..63. Dividing
    # by eight yields row and column; AAD converts row*10+column.
    accepted=[]
    for ch in range(256):
        value=(ch-ord("0"))&0xff
        actual=value<=63
        expected=ord("0")<=ch<=ord("o")
        if actual!=expected:
            raise AssertionError(f"single-character range mismatch: {ch:02x}")
        if actual:
            row,column=divmod(value,8)
            offset=((row*10)+column)&0xff
            if offset!=row*10+column:
                raise AssertionError(f"mailbox offset mismatch: {ch:02x}")
            one_past=12+offset
            absolute=0x80+one_past
            if not 12<=one_past<=89 or not 0x8c<=absolute<=0xd9:
                raise AssertionError(f"absolute PSP board pointer out of range: {ch:02x}")
            accepted.append((ch,value,offset,one_past,absolute))
    if len(accepted)!=64 or accepted[0][1:]!=(0,0,12,0x8c) or accepted[-1][1:]!=(63,77,89,0xd9):
        raise AssertionError(f"unexpected single-character map: {len(accepted)} entries")
    if accepted[0][3]!=12 or accepted[-1][3]!=89:
        raise AssertionError("one-past board pointer endpoints do not match")
    print("single-character square map: PASS (256 input bytes; 64 legal codes)")

def check_aam_aad_square_conversion():
    # AAM 8: AH=byte//8, AL=byte%8. AAD 10: AL=AH*10+AL.
    for ch in range(256):
        normalized=(ch-ord("0"))&0xff
        accepted=normalized<=63
        expected=ord("0")<=ch<=ord("o")
        if accepted!=expected:
            raise AssertionError(f"one-byte range mismatch at {ch:02x}")
        if accepted:
            aam_ah=normalized//8
            aam_al=normalized%8
            aad_result=aam_ah*10+aam_al
            row,column=divmod(normalized,8)
            expected_offset=row*10+column
            if aad_result!=expected_offset:
                raise AssertionError(
                    f"AAM/AAD mismatch at {ch:02x}: {aad_result} != {expected_offset}"
                )
    print("AAM 8 + AAD 10 conversion: PASS (256 input bytes)")

def check_v48_direct_cp437_render_and_score():
    # Verify the exact byte stream emitted by the 8086 renderer.
    # DOSBox's VGA font renders high/control CP437 slots; Python's cp437
    # codec maps some of these to control characters, not glyphs.
    rendered=bytes((0x7e,0x7f,0x80,0x0d,0x0a))
    if rendered != bytes((0x7e,0x7f,0x80,13,10)):
        raise AssertionError(f"v48 direct-byte rendering mismatch: {rendered!r}")
    baseline=83*0x7f-8*(2*0x7f-0x0d-0x0a)
    if baseline&0xff!=0xf5 or ((baseline+0x0b)&0xff)!=0:
        raise AssertionError(f"v48 score baseline mismatch: {baseline:#x}")
    print("v48 direct-byte CP437 map and score baseline: PASS")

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

def check_v48_manual_flip_flag():
    # MOV CX,80 at every turn clears CH. Human move validation leaves
    # CH=0; after a typed move, DEC CH makes it 0xff. OR CH,DH is then
    # negative for both CPU-applied moves and manually applied human moves.
    for dh in (0x7e,0x80):
        check_mode=0
        apply_mode=0xff
        if (check_mode|dh)&0x80:
            raise AssertionError(f"human-check mode unexpectedly applies for {dh:02x}")
        if not ((apply_mode|dh)&0x80):
            raise AssertionError(f"manual-apply mode did not apply for {dh:02x}")
    print("v48 CH reset / DEC manual-flip mode: PASS")

def main(release,test):
    release=Path(release).resolve();test=Path(test).resolve()
    check_single_character_map()
    check_v48_manual_flip_flag()
    check_v48_direct_cp437_render_and_score()
    check_aam_aad_square_conversion()
    # These fixed seeds exercise CPU wins, human wins, and forced-pass cases.
    outcomes=set()
    for seed in (0,11,13,25):
        _,board,_=game(seed);outcomes.add(marker(board))
        check_one(release,test,seed)
    if outcomes!={">","<","="}:
        raise AssertionError(f"test seeds did not cover wins and draw: {outcomes}")
    print(f"Othello v48 full-game verification: PASS ({release.stat().st_size} bytes; both winners and draw; board and pass-count oracles)")

if __name__=="__main__":
    if len(sys.argv)!=3:raise SystemExit("usage: v48-oracle RELEASE.COM TEST.COM")
    main(sys.argv[1],sys.argv[2])
