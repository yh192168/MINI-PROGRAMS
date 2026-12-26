#ifndef MINI_NIM_H
#define MINI_NIM_H
#include <stdint.h>
#define NIM_MAX_PILES 32
typedef struct { uint8_t count; uint8_t piles[NIM_MAX_PILES]; } NimPosition;
typedef struct { uint8_t pile; uint8_t take; } NimMove;
/* Returns 1 when a move exists, 0 for terminal, -1 for invalid input. */
int nim_choose(const NimPosition *p,NimMove *move);
int nim_apply(NimPosition *p,NimMove move);
#endif
