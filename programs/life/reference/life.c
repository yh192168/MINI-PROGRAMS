#include "life.h"
int life_step(const LifeGrid *source, LifeGrid *destination) {
    uint8_t next[8] = {0};
    if (!source || !destination) return -1;
    for (unsigned y = 0; y < 8; ++y) {
        for (unsigned x = 0; x < 8; ++x) {
            unsigned neighbors = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int yy = (int)y + dy;
                    int xx = (int)x + dx;
                    if ((dx || dy) && yy >= 0 && yy < 8 && xx >= 0 && xx < 8)
                        neighbors += (source->rows[yy] >> xx) & 1u;
                }
            }
            unsigned alive = (source->rows[y] >> x) & 1u;
            if ((alive && (neighbors == 2 || neighbors == 3)) ||
                (!alive && neighbors == 3))
                next[y] |= (uint8_t)(1u << x);
        }
    }
    for (unsigned y = 0; y < 8; ++y) destination->rows[y] = next[y];
    return 0;
}
int life_run(const LifeGrid *source, unsigned generations, LifeGrid *destination) {
    LifeGrid current, next;
    if (!source || !destination) return -1;
    for (unsigned y = 0; y < 8; ++y) current.rows[y] = source->rows[y];
    while (generations--) {
        if (life_step(&current, &next)) return -1;
        current = next;
    }
    for (unsigned y = 0; y < 8; ++y) destination->rows[y] = current.rows[y];
    return 0;
}
