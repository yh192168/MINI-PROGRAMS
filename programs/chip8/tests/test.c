#include "../reference/chip8.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 Chip8 c;chip8_init(&c);
 {const unsigned char code[]={0x60,0x01,0x61,0x02,0x80,0x14,0xA3,0x00,0xD0,0x11,0xD0,0x11,0x12,0x00};
  for(unsigned j=0;j<sizeof code;j++)c.mem[0x200+j]=code[j];}
 c.mem[0x300]=0xF0;
 assert(chip8_step(&c)&&c.v[0]==1);
 assert(chip8_step(&c)&&c.v[1]==2);
 assert(chip8_step(&c)&&c.v[0]==3&&c.v[15]==0);
 assert(chip8_step(&c)&&c.i==0x300);
 assert(chip8_step(&c)&&c.gfx[0]&&c.gfx[1]&&c.gfx[2]&&c.gfx[3]);
 assert(chip8_step(&c)&&!c.gfx[0]&&c.v[15]==1);
 puts("CHIP-8 core tests passed");return 0;
}
