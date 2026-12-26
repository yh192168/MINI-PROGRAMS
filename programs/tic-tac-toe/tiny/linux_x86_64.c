#include "../reference/tic_tac_toe.h"
typedef unsigned char u8;
static long sc(long n,long a,long b,long c){long r;__asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");return r;}
static long read_exact(u8*p,long n){long done=0;while(done<n){long r=sc(0,0,(long)(p+done),n-done);if(r<=0)return done;done+=r;}return done;}
static void write_all(const u8*p,long n){long done=0;while(done<n){long r=sc(1,1,(long)(p+done),n-done);if(r<=0)return;done+=r;}}
__attribute__((noreturn))static void finish(void){sc(60,0,0,0);__builtin_unreachable();}
__attribute__((noreturn,used))void _start(void){
    u8 in[5],out;TicTacToe p;long n=read_exact(in,5);
    if(n!=5){out=10;write_all(&out,1);finish();}
    p.x=(uint16_t)(in[0]|((uint16_t)in[1]<<8));
    p.o=(uint16_t)(in[2]|((uint16_t)in[3]<<8));p.turn=in[4];
    int m=ttt_first_move(&p);
    out=(u8)(m>=0?m:m==-1?9:10);write_all(&out,1);finish();
}
