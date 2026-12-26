#ifndef MINI_SNAKE_H
#define MINI_SNAKE_H
enum { SNAKE_W=20,SNAKE_H=20,SNAKE_MAX=400 };
typedef struct { unsigned char x[SNAKE_MAX],y[SNAKE_MAX];int length,dx,dy,food_x,food_y,over;unsigned rng,score; } Snake;
void snake_init(Snake *s,unsigned seed);
void snake_step(Snake *s,int dx,int dy);
#endif
