#ifndef MINI_TETRIS_H
#define MINI_TETRIS_H
#define TW 10
#define TH 20
typedef struct {
    unsigned char board[TH][TW];
    int piece, rotation, x, y, score, lines, level, over;
} Tetris;
void tetris_init(Tetris *g);
int tetris_at(const Tetris *g,int x,int y);
int tetris_fits(const Tetris *g,int piece,int rotation,int x,int y);
int tetris_move(Tetris *g,int dx);
int tetris_rotate(Tetris *g);
int tetris_drop(Tetris *g);
int tetris_tick(Tetris *g);
#endif
