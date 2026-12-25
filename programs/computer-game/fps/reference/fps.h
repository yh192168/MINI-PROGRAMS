#ifndef MINI_FPS_H
#define MINI_FPS_H
#define FPS_W 8
#define FPS_H 8
#define FPS_TARGETS 3
typedef struct {
    int x,y,dir,score,targets;
    unsigned char active[FPS_TARGETS];
} Fps;
void fps_init(Fps *g);
void fps_turn(Fps *g,int amount);
void fps_move(Fps *g,int amount);
int fps_flash(Fps *g);
int fps_target_at(const Fps *g,int x,int y);
int fps_done(const Fps *g);
int fps_wall(int x,int y);
#endif
