#ifndef MINI_TETRIS_H
#define MINI_TETRIS_H

#include <stdint.h>

enum { TETRIS_WIDTH = 10, TETRIS_HEIGHT = 20, TETRIS_PIECES = 7 };

typedef struct {
    uint8_t board[TETRIS_HEIGHT][TETRIS_WIDTH];
    uint32_t rng;
    uint32_t score;
    uint32_t lines;
    uint8_t piece;
    uint8_t rotation;
    int8_t x;
    int8_t y;
    uint8_t game_over;
} Tetris;

void tetris_init(Tetris *game, uint32_t seed);
int tetris_can_place(const Tetris *game, int piece, int rotation, int x, int y);
int tetris_move(Tetris *game, int dx, int dy);
int tetris_rotate(Tetris *game);
int tetris_tick(Tetris *game);
int tetris_hard_drop(Tetris *game);
int tetris_clear_lines(Tetris *game);
void tetris_lock_piece(Tetris *game);

#endif
