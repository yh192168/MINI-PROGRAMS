#ifndef MINI_TETRIS_H
#define MINI_TETRIS_H
#define TW 10
#define TH 20
#ifdef TETRIS_TINY_STATE
typedef signed char TetrisField;
#else
typedef int TetrisField;
#endif
typedef struct {
#ifdef TETRIS_PACKED_BOARD
    unsigned short board[TH];
#else
    unsigned char board[TH][TW];
#endif
    TetrisField piece, rotation, x, y;
    int score, lines, level;
    TetrisField over;
} Tetris;
void tetris_init(Tetris *g);
int tetris_at(const Tetris *g,int x,int y);
int tetris_fits(const Tetris *g,int piece,int rotation,int x,int y);
int tetris_move(Tetris *g,int dx);
int tetris_rotate(Tetris *g);
int tetris_drop(Tetris *g);
int tetris_tick(Tetris *g);
#ifdef TETRIS_ROW_RENDER
unsigned tetris_overlay_row(const Tetris *g,int y);
#endif
#endif
