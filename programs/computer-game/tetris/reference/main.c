#define _POSIX_C_SOURCE 200809L
#include "tetris.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <time.h>
static struct termios saved;
static int active;
static void restore(void){if(active)tcsetattr(STDIN_FILENO,TCSAFLUSH,&saved);fputs("\033[?25h\033[0m\n",stdout);}
static void draw(const Tetris*g){
    int x,y;printf("\033[HScore %d  Lines %d  Level %d\n",g->score,g->lines,g->level);
    puts("+----------------------+");
    for(y=0;y<TH;y++){putchar('|');for(x=0;x<TW;x++)putchar((g->board[y][x]||tetris_at(g,x,y))?'#':' ');puts("|");}
    puts("+----------------------+\nA/D move  W rotate  S down  Space drop  Q quit");
    fflush(stdout);
}
int main(void){
    Tetris g;struct termios raw;struct timespec delay={0,35000000L};int frame=0;
    if(!isatty(STDIN_FILENO)){fputs("Run in a terminal.\n",stderr);return 1;}
    if(tcgetattr(STDIN_FILENO,&saved))return 1;
    raw=saved;raw.c_lflag&=(tcflag_t)~(ICANON|ECHO);raw.c_cc[VMIN]=0;raw.c_cc[VTIME]=0;
    if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&raw))return 1;
    active=1;
    if(atexit(restore)){active=0;tcsetattr(STDIN_FILENO,TCSAFLUSH,&saved);return 1;}
    fputs("\033[2J\033[H\033[?25l",stdout);tetris_init(&g);
    while(!g.over){
        fd_set set;struct timeval tv={0,0};char c;
        FD_ZERO(&set);FD_SET(STDIN_FILENO,&set);
        if(select(STDIN_FILENO+1,&set,0,0,&tv)>0&&read(STDIN_FILENO,&c,1)>0){
            if(c=='q'||c=='Q')break;
            if(c=='a'||c=='A')tetris_move(&g,-1);
            if(c=='d'||c=='D')tetris_move(&g,1);
            if(c=='w'||c=='W')tetris_rotate(&g);
            if(c=='s'||c=='S')tetris_tick(&g);
            if(c==' ')tetris_drop(&g);
        }
        if(++frame>= (g.level>10?2:12-g.level)){tetris_tick(&g);frame=0;}
        draw(&g);nanosleep(&delay,0);
    }
    if(g.over)printf("\nGAME OVER — score %d, lines %d\n",g.score,g.lines);
    return 0;
}
