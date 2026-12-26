#include "shooter.h"
static unsigned rnd(unsigned *x) { *x^=*x<<13;*x^=*x>>17;*x^=*x<<5;return *x; }
void shooter_init(Shooter *s,unsigned seed) {
    s->player_x=4;s->shot_x=0;s->shot_y=0;s->target_x=4;s->target_y=0;
    s->score=0;s->ticks=0;s->rng=seed?seed:1;s->shot_active=0;s->game_over=0;
}
void shooter_step(Shooter *s,char a) {
    if(!s||s->game_over) return;
    if(a=='a'&&s->player_x>0) --s->player_x;
    if(a=='d'&&s->player_x<9) ++s->player_x;
    if(a=='f'&&!s->shot_active) { s->shot_active=1;s->shot_x=s->player_x;s->shot_y=8; }
    if(s->shot_active) {
        if(s->shot_y>0) --s->shot_y;
        else {
            if(s->shot_x==s->target_x&&s->target_y==0) {
                ++s->score;s->target_x=(int)(rnd(&s->rng)%10);s->target_y=0;
            }
            s->shot_active=0;
        }
    }
    ++s->ticks;
    if(s->ticks%16==0) {
        ++s->target_y;
        if(s->target_y>=9) s->game_over=1;
    }
}
