#ifndef MINI_PROGRAMS_PONG_H
#define MINI_PROGRAMS_PONG_H
typedef struct {
    int x,y,dx,dy;
    int player_y,cpu_y;
    int player_score,cpu_score;
    int ai_phase;
    int finished;
} Pong;
void pong_init(Pong *p);
void pong_step(Pong *p,int player_input);
#endif
