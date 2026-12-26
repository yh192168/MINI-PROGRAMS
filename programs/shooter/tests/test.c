#include "../reference/shooter.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Shooter s;
    shooter_init(&s,123);
    shooter_step(&s,'a');assert(s.player_x==3);
    shooter_step(&s,'d');assert(s.player_x==4);
    shooter_step(&s,'f');assert(s.shot_active);
    shooter_step(&s,0);shooter_step(&s,0);shooter_step(&s,0);
    shooter_step(&s,0);shooter_step(&s,0);shooter_step(&s,0);
    shooter_step(&s,0);shooter_step(&s,0);
    assert(s.score==1);
    puts("Arcade shooter tests passed");
    return 0;
}
