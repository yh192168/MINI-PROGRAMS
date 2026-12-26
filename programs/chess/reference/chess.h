#ifndef MINI_PROGRAMS_CHESS_H
#define MINI_PROGRAMS_CHESS_H
#include <stddef.h>
#include <stdint.h>
typedef struct {
    int8_t board[128];
    int8_t side;
    uint8_t castle;
    int8_t ep;
#ifndef CHESS_TINY_PROFILE
    unsigned halfmove,fullmove;
#endif
} ChessPosition;
typedef struct { uint8_t from,to,promotion,flags; } ChessMove;
enum { CHESS_EP=1,CHESS_CASTLE=2 };
enum { CHESS_ONGOING=0,CHESS_CHECKMATE=1,CHESS_STALEMATE=2,CHESS_FIFTY_MOVE=3 };
void chess_start(ChessPosition *p);
int chess_parse_fen(ChessPosition *p,const char *fen);
int chess_parse_fen_mutable(ChessPosition *p,char *fen);
size_t chess_legal_moves(const ChessPosition *p,ChessMove *out,size_t cap);
int chess_make(ChessPosition *p,ChessMove m);
int chess_in_check(const ChessPosition *p,int side);
int chess_status(const ChessPosition *p);
int chess_bestmove(const ChessPosition *p,ChessMove *out);
int chess_find_uci(const ChessPosition *p,const char *uci,ChessMove *out);
void chess_format_uci(ChessMove m,char out[6]);
#endif
