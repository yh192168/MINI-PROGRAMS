#include "../reference/snake.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 Snake s;snake_init(&s,123);
 snake_step(&s,0,1);assert(s.x[0]==10&&s.y[0]==11);
 snake_step(&s,0,-1);assert(s.dy==1);
 s.food_x=10;s.food_y=12;snake_step(&s,0,1);
 assert(s.score==1&&s.length==4);
 s.x[0]=0;s.y[0]=0;s.dx=-1;s.dy=0;snake_step(&s,0,0);assert(s.over);
 puts("Snake tests passed");return 0;
}
