#include "../reference/pong.h"

typedef unsigned int u32;
typedef unsigned char u8;
struct linux_termios {
    u32 iflag,oflag,cflag,lflag;
    u8 line;
    u8 cc[19];
};

enum { SYS_READ=0,SYS_WRITE=1,SYS_IOCTL=16,SYS_NANOSLEEP=35,SYS_EXIT=60 };
enum { TCGETS=0x5401,TCSETS=0x5402,ICANON=0x0002,ECHO=0x0008,VTIME=5,VMIN=6 };

static long syscall3(long n,long a,long b,long c){
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");
    return r;
}
#define sys_read(fd,p,n) syscall3(SYS_READ,fd,(long)(p),n)
#define sys_write(fd,p,n) syscall3(SYS_WRITE,fd,(long)(p),n)
#define sys_ioctl(fd,request,p) syscall3(SYS_IOCTL,fd,request,(long)(p))
__attribute__((noreturn)) static void finish(long n){syscall3(SYS_EXIT,n,0,0);__builtin_unreachable();}
static void write_all(const char *p,long n){
#ifdef PONG_SINGLE_WRITE
    (void)sys_write(1,p,n);
#else
    while(n>0){long r=sys_write(1,p,n);if(r<=0)return;p+=r;n-=r;}
#endif
}
static long append_text(char *b,long n,const char *s){while(*s)b[n++]=*s++;return n;}
static long append_number(char *b,long n,int v){
#ifdef PONG_COMPACT_SCORE
    b[n++]=(char)('0'+v);
#else
    if(v>=10)b[n++]=(char)('0'+v/10);
    b[n++]=(char)('0'+v%10);
#endif
    return n;
}
static void draw(const Pong *p){
    char out[900];long n=0;
    n=append_text(out,n,"\033[H");
#ifdef PONG_ROW_DRAW
    for(int y=0;y<20;y++){
        long row=n;
        for(int x=0;x<40;x++)out[n++]=(x==20&&!(y&1))?':':' ';
        if(y>=p->player_y&&y<p->player_y+5)out[row+2]='|';
        if(y>=p->cpu_y&&y<p->cpu_y+5)out[row+37]='|';
        if(y==p->y)out[row+p->x]='o';
        out[n++]='\r';out[n++]='\n';
    }
#else
    for(int y=0;y<20;y++){
        for(int x=0;x<40;x++){
            char c=' ';
            if(x==2&&y>=p->player_y&&y<p->player_y+5)c='|';
            if(x==37&&y>=p->cpu_y&&y<p->cpu_y+5)c='|';
            if(x==20&&!(y&1))c=':';
            if(x==p->x&&y==p->y)c='o';
            out[n++]=c;
        }
        out[n++]='\r';out[n++]='\n';
    }
#endif
    n=append_text(out,n,"YOU ");
    n=append_number(out,n,p->player_score);
    n=append_text(out,n," : ");
    n=append_number(out,n,p->cpu_score);
    n=append_text(out,n," CPU    w/s move, q quit\r\n");
    if(p->finished)n=append_text(out,n,p->player_score>p->cpu_score?"YOU WIN\r\n":"CPU WINS\r\n");
    write_all(out,n);
}
static int key(void){
    char c;long n=sys_read(0,&c,1);
    if(n<=0)return 0;
    return c=='w'?-1:c=='s'?1:c=='q'?99:0;
}
static void delay(void){
    struct { long sec,nsec; } t={0,45000000};
    syscall3(SYS_NANOSLEEP,(long)&t,0,0);
}
__attribute__((noreturn,used)) void _start(void){
    struct linux_termios old,raw;
    Pong p;
    if(sys_ioctl(0,TCGETS,&old)<0)finish(2);
    raw=old;raw.lflag&=~(ICANON|ECHO);raw.cc[VMIN]=0;raw.cc[VTIME]=0;
    if(sys_ioctl(0,TCSETS,&raw)<0)finish(2);
    write_all("\033[?25l\033[2J\033[H",13);
    pong_init(&p);draw(&p);
    while(!p.finished){
        int k=key();
        if(k==99)break;
        pong_step(&p,k);
        draw(&p);
        delay();
    }
    sys_ioctl(0,TCSETS,&old);
    write_all("\033[?25h\r\n",8);
    finish(0);
}
