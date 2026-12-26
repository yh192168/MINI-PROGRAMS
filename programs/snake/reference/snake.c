#include "snake.h"
static unsigned rnd(unsigned *x){*x^=*x<<13;*x^=*x>>17;*x^=*x<<5;return *x;}
static void food(Snake *s){s->food_x=(int)(rnd(&s->rng)%SNAKE_W);s->food_y=(int)(rnd(&s->rng)%SNAKE_H);}
void snake_init(Snake *s,unsigned seed){s->length=3;s->x[0]=10;s->y[0]=10;s->x[1]=9;s->y[1]=10;s->x[2]=8;s->y[2]=10;s->dx=1;s->dy=0;s->over=0;s->rng=seed?seed:1;s->score=0;food(s);}
void snake_step(Snake *s,int dx,int dy){
 int nx,ny,grow,i;
 if(!s||s->over)return;
 if((dx||dy)&&!(dx==-s->dx&&dy==-s->dy)&&((dx==0)^(dy==0))){s->dx=dx;s->dy=dy;}
 nx=(int)s->x[0]+s->dx;ny=(int)s->y[0]+s->dy;
 if(nx<0||nx>=SNAKE_W||ny<0||ny>=SNAKE_H){s->over=1;return;}
 grow=nx==s->food_x&&ny==s->food_y;
 for(i=0;i<s->length-(grow?0:1);i++)if(s->x[i]==nx&&s->y[i]==ny){s->over=1;return;}
 if(grow&&s->length<SNAKE_MAX){s->length++;s->score++;food(s);}
 for(i=s->length-1;i>0;i--){s->x[i]=s->x[i-1];s->y[i]=s->y[i-1];}
 s->x[0]=(unsigned char)nx;s->y[0]=(unsigned char)ny;
}
