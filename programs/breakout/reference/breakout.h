#ifndef MINI_BREAKOUT_H
#define MINI_BREAKOUT_H
typedef struct {
    unsigned char bricks[5][10];
    int x,y,dx,dy,paddle,lives,score,over;
} Breakout;
void breakout_init(Breakout *b);
void breakout_step(Breakout *b,int paddle_delta);
#endif
