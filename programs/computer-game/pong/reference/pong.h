#ifndef MINI_PROGRAMS_PONG_H
#define MINI_PROGRAMS_PONG_H
#ifdef PONG_TINY_STATE
typedef signed char PongField;
#else
typedef int PongField;
#endif
typedef struct {
    PongField x,y,dx,dy;
    PongField player_y,cpu_y;
    PongField player_score,cpu_score;
    PongField ai_phase;
    PongField finished;
} Pong;
void pong_init(Pong *p);
void pong_step(Pong *p,int player_input);
#endif
