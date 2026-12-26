#ifndef MINI_SHOOTER_H
#define MINI_SHOOTER_H
typedef struct {
    int player_x, shot_x, shot_y, target_x, target_y;
    unsigned score, ticks, rng;
    int shot_active, game_over;
} Shooter;
void shooter_init(Shooter *s, unsigned seed);
void shooter_step(Shooter *s, char action);
#endif
