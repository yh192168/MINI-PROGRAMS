#ifndef MINI_CHIP8_H
#define MINI_CHIP8_H
#include <stdint.h>
typedef struct {
 uint8_t mem[4096],v[16],gfx[64*32];
 uint16_t i,pc,stack[16];
 uint8_t sp,delay,sound,halted,draw;
} Chip8;
void chip8_init(Chip8 *c);
int chip8_step(Chip8 *c);
#endif
