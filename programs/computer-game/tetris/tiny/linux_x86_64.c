#include "../reference/tetris.h"
typedef unsigned int u32;
typedef unsigned char u8;
struct linux_termios { u32 iflag,oflag,cflag,lflag; u8 line; u8 cc[19]; };
enum { RD=0,WR=1,IO=16,NS=35,EXIT=60,GETS=0x5401,SETS=0x5402,CANON=2,ECHO=8,VTIME=5,VMIN=6 };
static long sc(long n,long a,long b,long c){long r;__asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");return r;}
static long rd(void*p){return sc(RD,0,(long)p,1);}
static long wr(const void*p,long n){return sc(WR,1,(long)p,n);}
static long io(long r,void*p){return sc(IO,0,r,(long)p);}
__attribute__((noreturn))static void done(long n){sc(EXIT,n,0,0);__builtin_unreachable();}
static void put(const char*s,long n){while(n>0){long r=wr(s,n);if(r<=0)return;s+=r;n-=r;}}
static long txt(char*b,long n,const char*s){while(*s)b[n++]=*s++;return n;}
static long num(char*b,long n,int v){char d[10];int k=0;if(v<0){b[n++]='-';v=-v;}do{d[k++]=(char)('0'+v%10);v/=10;}while(v);while(k)b[n++]=d[--k];return n;}
static void draw(const Tetris*g){
    char b[700];long n=0;
    n=txt(b,n,"\033[HScore ");n=num(b,n,g->score);
    n=txt(b,n,"  Lines ");n=num(b,n,g->lines);
    n=txt(b,n,"  Level ");n=num(b,n,g->level);
    n=txt(b,n,"\r\n+--------------------+\r\n");
    for(int y=0;y<TH;y++){
        b[n++]='|';
#ifdef TETRIS_ROW_RENDER
        {
            unsigned overlay=tetris_overlay_row(g,y);
            for(int x=0;x<TW;x++){
#ifdef TETRIS_PACKED_BOARD
                b[n++]=((g->board[y]&(1u<<x))||(overlay&(1u<<x)))?'#':' ';
#else
                b[n++]=(g->board[y][x]||(overlay&(1u<<x)))?'#':' ';
#endif
            }
        }
#else
        for(int x=0;x<TW;x++){
#ifdef TETRIS_PACKED_BOARD
            b[n++]=((g->board[y]&(1u<<x))||tetris_at(g,x,y))?'#':' ';
#else
            b[n++]=(g->board[y][x]||tetris_at(g,x,y))?'#':' ';
#endif
        }
#endif
        b[n++]='|';b[n++]='\r';b[n++]='\n';
    }
    n=txt(b,n,"+--------------------+\r\nA/D move W rotate S down Space drop Q quit\r\n");
    if(g->over){n=txt(b,n,"GAME OVER  Score ");n=num(b,n,g->score);n=txt(b,n,"\r\n");}
    put(b,n);
}
static void delay(void){struct{long s,n;}t={0,35000000};sc(NS,(long)&t,0,0);}
static void *copy(void*d,const void*s,unsigned long n){u8*a=d;const u8*b=s;for(unsigned long i=0;i<n;i++)a[i]=b[i];return d;}
void *memcpy(void*d,const void*s,unsigned long n){return copy(d,s,n);}
void *memset(void*d,int v,unsigned long n){u8*a=d;for(unsigned long i=0;i<n;i++)a[i]=(u8)v;return d;}
__attribute__((noreturn,used))void _start(void){
    struct linux_termios old,raw;Tetris g;int frame=0;
    if(io(GETS,&old)<0)done(2);
    raw=old;raw.lflag&=~(CANON|ECHO);raw.cc[VMIN]=0;raw.cc[VTIME]=0;
    if(io(SETS,&raw)<0)done(2);
    put("\033[?25l\033[2J\033[H",13);
    tetris_init(&g);draw(&g);
    while(!g.over){
        char c;long k=rd(&c);
        if(k>0){
            if(c=='q'||c=='Q')break;
            if(c=='a'||c=='A')tetris_move(&g,-1);
            if(c=='d'||c=='D')tetris_move(&g,1);
            if(c=='w'||c=='W')tetris_rotate(&g);
            if(c=='s'||c=='S')tetris_tick(&g);
            if(c==' ')tetris_drop(&g);
        }
        if(++frame>=(g.level>10?2:12-g.level)){tetris_tick(&g);frame=0;}
        draw(&g);delay();
    }
    io(SETS,&old);put("\033[?25h\r\n",8);done(0);
}
