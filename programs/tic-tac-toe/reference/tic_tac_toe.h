#ifndef MINI_TIC_TAC_TOE_H
#define MINI_TIC_TAC_TOE_H
#include <stdint.h>
typedef struct { uint16_t x, o; uint8_t turn; } TicTacToe;
enum { TTT_ONGOING=0, TTT_X_WINS=1, TTT_O_WINS=2, TTT_DRAW=3, TTT_INVALID=4 };
void ttt_start(TicTacToe *p);
int ttt_status(const TicTacToe *p);
uint16_t ttt_legal_moves(const TicTacToe *p);
int ttt_play(TicTacToe *p, unsigned square);
int ttt_first_move(const TicTacToe *p); /* 0..8, -1 finished, -2 invalid */
#endif
