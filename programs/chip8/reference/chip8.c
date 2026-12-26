#include "chip8.h"
#include <string.h>
void chip8_init(Chip8 *c){memset(c,0,sizeof *c);c->pc=0x200;}
static int valid(Chip8 *c,unsigned a){return a<4096;}
int chip8_step(Chip8 *c){
 uint16_t op,nnn;unsigned x,y,kk,n;uint8_t a,b;
 if(!c||c->halted)return 0;
 if(!valid(c,c->pc)||!valid(c,c->pc+1)){c->halted=1;return 0;}
 op=(uint16_t)((c->mem[c->pc]<<8)|c->mem[c->pc+1]);c->pc+=2;
 x=(op>>8)&15;y=(op>>4)&15;kk=op&255;nnn=op&0x0fff;n=op&15;
 a=c->v[x];b=c->v[y];
 switch(op&0xf000){
 case 0x0000:
  if(op==0x00e0){memset(c->gfx,0,sizeof c->gfx);c->draw=1;return 1;}
  if(op==0x00ee){if(!c->sp){c->halted=1;return 0;}c->pc=c->stack[--c->sp];return 1;}
  break;
 case 0x1000:c->pc=nnn;return 1;
 case 0x2000:if(c->sp>=16){c->halted=1;return 0;}c->stack[c->sp++]=c->pc;c->pc=nnn;return 1;
 case 0x3000:if(a==kk)c->pc+=2;return 1;
 case 0x4000:if(a!=kk)c->pc+=2;return 1;
 case 0x5000:if(n==0){if(a==b)c->pc+=2;return 1;}break;
 case 0x6000:c->v[x]=(uint8_t)kk;return 1;
 case 0x7000:c->v[x]=(uint8_t)(a+kk);return 1;
 case 0x8000:
  switch(n){
  case 0:c->v[x]=b;return 1;
  case 1:c->v[x]=a|b;return 1;
  case 2:c->v[x]=a&b;return 1;
  case 3:c->v[x]=a^b;return 1;
  case 4:{unsigned sum=(unsigned)a+b;c->v[15]=sum>255;c->v[x]=(uint8_t)sum;return 1;}
  case 5:c->v[15]=a>=b;c->v[x]=(uint8_t)(a-b);return 1;
  case 6:c->v[15]=a&1;c->v[x]=a>>1;return 1;
  case 7:c->v[15]=b>=a;c->v[x]=(uint8_t)(b-a);return 1;
  case 0xe:c->v[15]=(a>>7)&1;c->v[x]=(uint8_t)(a<<1);return 1;
  }
  break;
 case 0x9000:if(n==0){if(a!=b)c->pc+=2;return 1;}break;
 case 0xa000:c->i=nnn;return 1;
 case 0xd000:
  if((unsigned)c->i+n>4096){c->halted=1;return 0;}
  c->v[15]=0;
  {unsigned row,col;for(row=0;row<n;row++)for(col=0;col<8;col++)
   if(c->mem[c->i+row]&(0x80u>>col)){
    unsigned px=(unsigned)a+col,py=(unsigned)b+row;
    if(px<64&&py<32){unsigned idx=py*64+px;if(c->gfx[idx])c->v[15]=1;c->gfx[idx]^=1;}
   }}
  c->draw=1;return 1;
 case 0xf000:
  switch(kk){
  case 0x07:c->v[x]=c->delay;return 1;
  case 0x15:c->delay=a;return 1;
  case 0x18:c->sound=a;return 1;
  case 0x1e:c->i=(uint16_t)(c->i+a);return 1;
  }
 }
 c->halted=1;return 0;
}
