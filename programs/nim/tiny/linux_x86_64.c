#include "../reference/nim.h"
typedef unsigned char u8;
static long sc(long n,long a,long b,long c){long r;__asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");return r;}
static long read_exact(u8*p,long n){long d=0;while(d<n){long r=sc(0,0,(long)(p+d),n-d);if(r<=0)return d;d+=r;}return d;}
static void write_all(const u8*p,long n){long d=0;while(d<n){long r=sc(1,1,(long)(p+d),n-d);if(r<=0)return;d+=r;}}
__attribute__((noreturn))static void finish(void){sc(60,0,0,0);__builtin_unreachable();}
__attribute__((noreturn,used))void _start(void){
    NimPosition p;NimMove m;u8 header,out[2];long n=read_exact(&header,1);
    if(n!=1||header==0||header>NIM_MAX_PILES){out[0]=255;out[1]=255;write_all(out,2);finish();}
    p.count=header;
    if(read_exact(p.piles,p.count)!=p.count){out[0]=255;out[1]=255;write_all(out,2);finish();}
    int r=nim_choose(&p,&m);
    if(r==1){out[0]=m.pile;out[1]=m.take;}
    else if(r==0){out[0]=255;out[1]=0;}
    else{out[0]=255;out[1]=255;}
    write_all(out,2);finish();
}
