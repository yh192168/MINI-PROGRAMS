#include "../reference/connect_four.h"
typedef unsigned char u8;
static long sc(long n,long a,long b,long c){long r;__asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");return r;}
static long read_exact(u8*p,long n){long d=0;while(d<n){long r=sc(0,0,(long)(p+d),n-d);if(r<=0)return d;d+=r;}return d;}
static void write_all(const u8*p,long n){long d=0;while(d<n){long r=sc(1,1,(long)(p+d),n-d);if(r<=0)return;d+=r;}}
__attribute__((noreturn))static void finish(void){sc(60,0,0,0);__builtin_unreachable();}
__attribute__((noreturn,used))void _start(void){
    u8 in[17],out;ConnectFourPosition p;
    if(read_exact(in,17)!=17){out=8;write_all(&out,1);finish();}
    p.x=0;p.o=0;
    for(unsigned i=0;i<8;i++){p.x|=(uint64_t)in[i]<<(8*i);p.o|=(uint64_t)in[8+i]<<(8*i);}
    p.turn=in[16];
    int m=cf_first_column(&p);
    out=(u8)(m>=0?m:m==-1?7:8);write_all(&out,1);finish();
}
