#include "../reference/life.h"

/* Bit-sliced eight-neighbor counter: one bit in each byte is one cell. */
int life_step(const LifeGrid *source, LifeGrid *destination) {
    uint8_t rows[8];
    if (!source || !destination) return -1;
    for (unsigned y = 0; y < 8; ++y) rows[y] = source->rows[y];

    for (unsigned y = 0; y < 8; ++y) {
        uint8_t up = y ? rows[y - 1] : 0;
        uint8_t mid = rows[y];
        uint8_t down = y < 7 ? rows[y + 1] : 0;
        uint8_t ones = 0, twos = 0, fours = 0, eights = 0;
#define ADD(v) do { \
    uint8_t c1 = ones & (v); ones ^= (v); \
    uint8_t c2 = twos & c1; twos ^= c1; \
    uint8_t c3 = fours & c2; fours ^= c2; \
    eights ^= c3; \
} while (0)
        ADD((uint8_t)(up << 1));
        ADD(up);
        ADD((uint8_t)(up >> 1));
        ADD((uint8_t)(mid << 1));
        ADD((uint8_t)(mid >> 1));
        ADD((uint8_t)(down << 1));
        ADD(down);
        ADD((uint8_t)(down >> 1));
#undef ADD
        destination->rows[y] =
            (uint8_t)(twos & (ones | mid) & (uint8_t)~(fours | eights));
    }
    return 0;
}
