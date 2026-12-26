#include "../reference/life.h"

int life_step(const LifeGrid *source, LifeGrid *destination) {
    union { uint64_t bits; uint8_t rows[8]; } input, output;
    uint64_t one = 0, two = 0, four = 0, eight = 0;
    if (!source || !destination) return -1;
    for (unsigned i = 0; i < 8; ++i) input.rows[i] = source->rows[i];

#define ADD(v) do { \
    uint64_t c1 = one & (v); one ^= (v); \
    uint64_t c2 = two & c1; two ^= c1; \
    uint64_t c3 = four & c2; four ^= c2; \
    eight ^= c3; \
} while (0)
    ADD((input.bits << 1) & UINT64_C(0xfefefefefefefefe));
    ADD((input.bits >> 1) & UINT64_C(0x7f7f7f7f7f7f7f7f));
    ADD(input.bits << 8);
    ADD(input.bits >> 8);
    ADD((input.bits << 9) & UINT64_C(0xfefefefefefefefe));
    ADD((input.bits << 7) & UINT64_C(0x7f7f7f7f7f7f7f7f));
    ADD((input.bits >> 7) & UINT64_C(0xfefefefefefefefe));
    ADD((input.bits >> 9) & UINT64_C(0x7f7f7f7f7f7f7f7f));
#undef ADD

    output.bits = two & (one | input.bits) & ~(four | eight);
    for (unsigned i = 0; i < 8; ++i) destination->rows[i] = output.rows[i];
    return 0;
}
