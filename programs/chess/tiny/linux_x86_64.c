#include "../reference/chess.h"

static long syscall3(long n,long a,long b,long c){
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");
    return r;
}
static long sys_read(long fd,void *buf,long n){return syscall3(0,fd,(long)buf,n);}
static long sys_write(long fd,const void *buf,long n){return syscall3(1,fd,(long)buf,n);}
__attribute__((noreturn)) static void finish(long code){syscall3(60,code,0,0);__builtin_unreachable();}
static long length(const char *s){long n=0;while(s[n])n++;return n;}

__attribute__((noreturn,used)) void _start(void){
    char fen[256],out[8];
    ChessPosition p;
    ChessMove m;
    long n=sys_read(0,fen,255);
    if(n<=0)finish(2);
    fen[n]=0;
    if(!chess_parse_fen_mutable(&p,fen))finish(2);
    long outlen;
    if(!chess_bestmove(&p,&m)){
        out[0]='0';out[1]='0';out[2]='0';out[3]='0';out[4]='\n';outlen=5;
    }else{
        chess_format_uci(m,out);
        outlen=length(out);
        out[outlen++]='\n';
    }
    sys_write(1,out,outlen);
    finish(0);
}
