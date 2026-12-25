#ifndef MINI_PROGRAMS_OTHELLO_H
#define MINI_PROGRAMS_OTHELLO_H
#include <stdint.h>
typedef struct { uint64_t black, white; uint8_t turn; } OthelloPosition;
void othello_start(OthelloPosition *p);
uint64_t othello_legal_moves(const OthelloPosition *p, uint8_t side);
int othello_play(OthelloPosition *p, unsigned square);
int othello_pass(OthelloPosition *p);
int othello_game_over(const OthelloPosition *p);
int othello_first_move(const OthelloPosition *p);
unsigned othello_count(const OthelloPosition *p, uint8_t side);
#endif
