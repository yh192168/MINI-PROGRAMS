#include "chess.h"
#include <stdio.h>
int main(void){
    char fen[256],uci[6];ChessPosition p;ChessMove m;
    if(!fgets(fen,sizeof(fen),stdin)||!chess_parse_fen(&p,fen))return 2;
    if(!chess_bestmove(&p,&m)){puts("0000");return 0;}
    chess_format_uci(m,uci);puts(uci);return 0;
}
