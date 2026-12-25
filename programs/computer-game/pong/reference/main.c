#define _POSIX_C_SOURCE 200809L
#include "pong.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
static struct termios oldt;
static void restore(void){tcsetattr(STDIN_FILENO,TCSANOW,&oldt);printf("\033[?25h\n");}
static int key(void){
    fd_set f;struct timeval t={0,0};FD_ZERO(&f);FD_SET(STDIN_FILENO,&f);
    if(select(STDIN_FILENO+1,&f,0,0,&t)<=0)return 0;
    int c=getchar();return c=='w'?-1:c=='s'?1:c=='q'?99:0;
}
int main(void){
    struct termios raw;Pong p;pong_init(&p);
    if(!isatty(STDIN_FILENO)||tcgetattr(STDIN_FILENO,&oldt))return 2;
    raw=oldt;raw.c_lflag&=(tcflag_t)~(ICANON|ECHO);raw.c_cc[VMIN]=0;raw.c_cc[VTIME]=0;
    tcsetattr(STDIN_FILENO,TCSANOW,&raw);atexit(restore);printf("\033[?25l");
    while(!p.finished){
        int k=key();if(k==99)break;pong_step(&p,k);
        printf("\033[H\033[2J");
        for(int y=0;y<20;y++){
            for(int x=0;x<40;x++){
                char c=' ';
                if(x==2&&y>=p.player_y&&y<p.player_y+5)c='|';
                if(x==37&&y>=p.cpu_y&&y<p.cpu_y+5)c='|';
                if(x==p.x&&y==p.y)c='o';
                putchar(c);
            }
            putchar('\n');
        }
        printf("YOU %d : %d CPU   (w/s move, q quit)\n",p.player_score,p.cpu_score);
        struct timespec delay={0,45000000L};nanosleep(&delay,NULL);
    }
    if(p.finished)printf("%s wins\n",p.player_score>p.cpu_score?"You":"CPU");
    return 0;
}
