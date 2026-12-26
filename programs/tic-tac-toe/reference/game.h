#ifndef TTT_GAME_H
#define TTT_GAME_H
#include <stdint.h>
int ttt_move(uint8_t board[9], unsigned cell, uint8_t player);
int ttt_result(const uint8_t board[9]);
#endif
