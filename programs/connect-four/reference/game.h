#ifndef C4_GAME_H
#define C4_GAME_H
#include <stdint.h>
enum { C4_ROWS=6, C4_COLS=7 };
int c4_drop(uint8_t board[C4_ROWS][C4_COLS], unsigned col, uint8_t player);
int c4_result(const uint8_t board[C4_ROWS][C4_COLS]);
#endif
