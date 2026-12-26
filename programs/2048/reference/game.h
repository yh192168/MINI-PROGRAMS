#ifndef MINI_2048_H
#define MINI_2048_H
#include <stdint.h>
enum { G2048_N=4 };
typedef struct { uint32_t cell[4][4]; uint32_t score; } Game2048;
enum { G2048_LEFT, G2048_RIGHT, G2048_UP, G2048_DOWN };
int game2048_move(Game2048 *g,int dir);
#endif
