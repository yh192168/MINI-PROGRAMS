#ifndef MINI_PROGRAMS_LIFE_H
#define MINI_PROGRAMS_LIFE_H
#include <stdint.h>
typedef struct { uint8_t rows[8]; } LifeGrid;
/* Conway's rules on an 8x8 finite grid; cells outside the grid are dead. */
int life_step(const LifeGrid *source, LifeGrid *destination);
int life_run(const LifeGrid *source, unsigned generations, LifeGrid *destination);
#endif
