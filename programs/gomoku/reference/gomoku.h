#ifndef MINI_GOMOKU_H
#define MINI_GOMOKU_H
#include <stdint.h>
enum { GOMOKU_SIZE=15 };
int gomoku_move(uint8_t board[15][15],unsigned x,unsigned y,uint8_t player);
int gomoku_result(const uint8_t board[15][15]);
#endif
