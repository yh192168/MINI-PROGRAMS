#!/usr/bin/env python3
"""Independent differential test for the compact binary Othello protocol."""
import random,struct,subprocess,sys
D=[(-1,-1),(-1,0),(-1,1),(0,-1),(0,1),(1,-1),(1,0),(1,1)]
def initial():
 b=['.']*64;b[36]=b[27]='X';b[35]=b[28]='O';return b
def legal(b,s):
 o='O' if s=='X' else 'X';out=[]
 for q,x in enumerate(b):
  if x!='.':continue
  r,c=divmod(q,8)
  for dr,dc in D:
   y,z=r+dr,c+dc;seen=False
   while 0<=y<8 and 0<=z<8 and b[y*8+z]==o:seen=True;y+=dr;z+=dc
   if seen and 0<=y<8 and 0<=z<8 and b[y*8+z]==s:out.append(q);break
 return out
def play(b,s,q):
 o='O' if s=='X' else 'X';b=b[:];b[q]=s;r,c=divmod(q,8)
 for dr,dc in D:
  y,z=r+dr,c+dc;line=[]
  while 0<=y<8 and 0<=z<8 and b[y*8+z]==o:line.append(y*8+z);y+=dr;z+=dc
  if line and 0<=y<8 and 0<=z<8 and b[y*8+z]==s:
   for k in line:b[k]=s
 return b
def bits(b,s):
 x=sum(1<<i for i,c in enumerate(b) if c==s);return x
def run(exe,b,s):
 raw=struct.pack('<QQ',bits(b,s),bits(b,'O' if s=='X' else 'X'))
 p=subprocess.run([exe],input=raw,capture_output=True,check=True)
 if len(p.stdout)!=1:raise AssertionError(f'bad output length {len(p.stdout)}')
 return p.stdout[0]
def main(exe):
 count=0
 for seed in range(12):
  rng=random.Random(0x192+seed);b=initial();s='X';passes=0
  for _ in range(130):
   moves=legal(b,s);want=min(moves) if moves else (65 if not legal(b,'O' if s=='X' else 'X') else 64)
   got=run(exe,b,s)
   if got!=want:raise AssertionError(f'seed={seed} turn={s} want={want} got={got} board={"".join(b)}')
   count+=1
   if want==65:break
   if want==64:
    s='O' if s=='X' else 'X';passes+=1
    if passes>2:raise AssertionError('pass loop')
   else:
    passes=0;b=play(b,s,rng.choice(moves));s='O' if s=='X' else 'X'
  else:raise AssertionError('game did not terminate')
 print(f'Othello binary protocol differential test: PASS ({count} positions)')
if __name__=='__main__':
 if len(sys.argv)!=2:raise SystemExit('usage: test.py EXECUTABLE')
 main(sys.argv[1])
