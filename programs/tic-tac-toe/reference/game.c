#include "game.h"
int ttt_result(const uint8_t b[9]) {
    static const uint8_t line[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},{0,3,6},
        {1,4,7},{2,5,8},{0,4,8},{2,4,6}
    };
    unsigned i, n = 0;
    for (i=0;i<8;i++)
        if (b[line[i][0]] && b[line[i][0]] == b[line[i][1]] && b[line[i][1]] == b[line[i][2]])
            return b[line[i][0]];
    for (i=0;i<9;i++) n += b[i] != 0;
    return n == 9 ? 3 : 0;
}
int ttt_move(uint8_t b[9], unsigned cell, uint8_t player) {
    if (!b || cell >= 9 || player < 1 || player > 2 || b[cell] || ttt_result(b)) return 0;
    b[cell] = player;
    return 1;
}
