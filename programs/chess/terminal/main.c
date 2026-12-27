#include "../reference/chess.h"

static long call3(long n,long a,long b,long c){
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");
    return r;
}
static void out(const char*s){
    long n=0;
    while(s[n])n++;
    call3(1,1,(long)s,n);
}
static long input(char*s,long cap){
    long n=0;
    char c;
    while(n<cap-1){
        long r=call3(0,0,(long)&c,1);
        if(r<=0){s[n]=0;return r<0?-1:n;}
        if(c=='\n')break;
        if(c!='\r')s[n++]=c;
    }
    s[n]=0;
    return n;
}
static char piece(int p){
    static const char glyph[]=".PNBRQK";
    char c=glyph[p<0?-p:p];
    return p<0?(char)(c+32):c;
}
static void board(const ChessPosition*p){
    char row[24];
    out("\n  a b c d e f g h\n");
    for(int r=7;r>=0;r--){
        int n=0;
        row[n++]=(char)('1'+r);
        row[n++]=' ';
        for(int f=0;f<8;f++){
            row[n++]=piece(p->board[r*16+f]);
            row[n++]=' ';
        }
        row[n++]='\n';
        row[n]=0;
        out(row);
    }
    out("\n");
}
__attribute__((noreturn,used)) void _start(void){
    ChessPosition p;
    ChessMove m;
    char cmd[8],uci[6];
    chess_start(&p);
    out("CHESS / human: White / computer: Black\n");
    out("Enter UCI move (e2e4, e7e8q); q quits.\n");
    board(&p);
    for(;;){
        int status=chess_status(&p);
        if(status==CHESS_CHECKMATE){
            out(p.side==1?"Checkmate. Black wins.\n":"Checkmate. White wins.\n");
            break;
        }
        if(status==CHESS_STALEMATE){
            out("Stalemate.\n");
            break;
        }
        if(p.side==1){
            out("white> ");
            long n=input(cmd,sizeof(cmd));
            if(n<=0)break;
            if(cmd[0]=='q'&&!cmd[1]){out("Quit.\n");break;}
            if(!chess_find_uci(&p,cmd,&m)){
                out("Illegal move. Use a legal coordinate move.\n");
                continue;
            }
            chess_make(&p,m);
            out("you: ");
            out(cmd);
            out("\n");
        }else{
            if(!chess_bestmove(&p,&m)){
                out("No legal move.\n");
                break;
            }
            chess_format_uci(m,uci);
            out("computer: ");
            out(uci);
            out("\n");
            chess_make(&p,m);
        }
        board(&p);
    }
    call3(60,0,0,0);
    __builtin_unreachable();
}
