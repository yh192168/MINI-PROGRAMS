#include "../reference/fps.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Fps g;
    fps_init(&g);
    assert(g.x==1&&g.y==1&&g.dir==0&&g.targets==3);
    fps_move(&g,1);assert(g.x==1&&g.y==1);
    fps_turn(&g,4);assert(g.dir==4);
    fps_move(&g,1);assert(g.x==2&&g.y==1);
    fps_turn(&g,-4);assert(g.dir==0);
    fps_turn(&g,8);assert(g.dir==8);
    g.x=1; /* The square directly south of (1,1) is open. */
    fps_move(&g,1);assert(g.x==1&&g.y==2);
    fps_init(&g);g.x=3;g.y=3;fps_turn(&g,4);
    fps_move(&g,-1);assert(g.x==2&&g.y==3);
    fps_init(&g);
    fps_turn(&g,4);fps_move(&g,1);
    assert(g.x==2&&g.y==1);
    assert(fps_flash(&g)==1&&g.score==1&&g.targets==2);
    assert(!fps_done(&g));
    puts("FPS core tests: PASS");
    return 0;
}
