#include "shogi.h"

static Position start_position;
static Move move_buffer[SHOGI_MAX_BOARD_MOVES];

static unsigned short dos21(unsigned short ax, unsigned short bx,
                            unsigned short cx, void *dx)
{
    unsigned short flags;
    __asm__ volatile("int $0x21\n\tpushf\n\tpopw %0"
                     : "=m"(flags), "+a"(ax)
                     : "b"(bx), "c"(cx), "d"(dx)
                     : "cc", "memory");
    return (flags & 1) ? 0xffffu : ax;
}

void dos16_engine_smoke(void)
{
    static const char filename[] = "ENGINE.TXT";
    static const char pass[] = "ENGINE PASS";
    static const char fail[] = "ENGINE FAIL";
    unsigned short handle;
    const char *message = fail;
    int count, legal = 0;

    position_start(&start_position);
    count = generate_pseudo_legal(&start_position, move_buffer,
                                  SHOGI_MAX_BOARD_MOVES);
    if (count > 0 && count <= SHOGI_MAX_BOARD_MOVES) {
        for (int i = 0; i < count; ++i) {
            Position next = start_position;
            Move candidate = move_buffer[i];
            candidate.promote = 0;
            if (position_apply_legal_move(&next, candidate)) {
                legal = 1;
                break;
            }
        }
    }
    if (count > 0 && count <= SHOGI_MAX_BOARD_MOVES && legal)
        message = pass;

    handle = dos21(0x3c00u, 0, 0, (void *)filename);
    if (handle == 0xffffu) return;
    {
        unsigned short length = message == pass ? sizeof(pass) - 1
                                                : sizeof(fail) - 1;
        dos21(0x4000u, handle, length, (void *)message);
    }
    dos21(0x3e00u, handle, 0, 0);
}

void *memcpy(void *d, const void *s, size_t n)
{
    unsigned char *a = (unsigned char *)d;
    const unsigned char *b = (const unsigned char *)s;
    for (size_t i = 0; i < n; ++i) a[i] = b[i];
    return d;
}

void *memset(void *d, int v, size_t n)
{
    unsigned char *a = (unsigned char *)d;
    for (size_t i = 0; i < n; ++i) a[i] = (unsigned char)v;
    return d;
}

int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *x = (const unsigned char *)a;
    const unsigned char *y = (const unsigned char *)b;
    for (size_t i = 0; i < n; ++i)
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    return 0;
}
