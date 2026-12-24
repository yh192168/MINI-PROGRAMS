#include "shogi.h"

#ifdef MINI_SHOGI_INITIALIZED_STARTPOS
/* This private profile stores the orthodox start position directly in .data.
   The kernel maps it before entry, so tiny_binary_main need not initialize
   the board with position_start() at runtime. */
static Position current_position = {
    .board = {
        MAKE_PIECE(1, LANCE), MAKE_PIECE(1, KNIGHT), MAKE_PIECE(1, SILVER),
        MAKE_PIECE(1, GOLD), MAKE_PIECE(1, KING), MAKE_PIECE(1, GOLD),
        MAKE_PIECE(1, SILVER), MAKE_PIECE(1, KNIGHT), MAKE_PIECE(1, LANCE),
        EMPTY, MAKE_PIECE(1, ROOK), EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        MAKE_PIECE(1, BISHOP), EMPTY,
        MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
        MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
        MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
        MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
        MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
        EMPTY, MAKE_PIECE(0, BISHOP), EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        MAKE_PIECE(0, ROOK), EMPTY,
        MAKE_PIECE(0, LANCE), MAKE_PIECE(0, KNIGHT), MAKE_PIECE(0, SILVER),
        MAKE_PIECE(0, GOLD), MAKE_PIECE(0, KING), MAKE_PIECE(0, GOLD),
        MAKE_PIECE(0, SILVER), MAKE_PIECE(0, KNIGHT), MAKE_PIECE(0, LANCE)
    },
    .side_to_move = 0
};
#else
static Position current_position;
#endif

static long platform_read(void *buffer, unsigned long length)
{
    long result;
#ifdef MINI_SHOGI_DOS
    uint16_t ax = 0x3f00u;
    uint16_t cx = (uint16_t)length;
    uint16_t dx = (uint16_t)(uintptr_t)buffer;
    __asm__ volatile (
        "int $0x21\n\t"
        "jnc 1f\n\t"
        "xor %%ax, %%ax\n"
        "1:"
        : "+a"(ax)
        : "b"((uint16_t)0), "c"(cx), "d"(dx)
        : "memory", "cc"
    );
    result = (unsigned int)ax;
#elif defined(MINI_SHOGI_I386_SYSCALL)
    __asm__ volatile (
        "int $0x80"
        : "=a"(result)
        : "0"(3L), "b"(0L), "c"(buffer), "d"(length)
        : "memory"
    );
#else
    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(0L), "D"(0L), "S"(buffer), "d"(length)
        : "rcx", "r11", "memory"
    );
#endif
    return result;
}

static long platform_write(const void *buffer, unsigned long length)
{
    long result;
#ifdef MINI_SHOGI_DOS
    uint16_t ax = 0x4000u;
    uint16_t cx = (uint16_t)length;
    uint16_t dx = (uint16_t)(uintptr_t)buffer;
    __asm__ volatile (
        "int $0x21\n\t"
        "jnc 1f\n\t"
        "xor %%ax, %%ax\n"
        "1:"
        : "+a"(ax)
        : "b"((uint16_t)1), "c"(cx), "d"(dx)
        : "memory", "cc"
    );
    result = (unsigned int)ax;
#elif defined(MINI_SHOGI_I386_SYSCALL)
    __asm__ volatile (
        "int $0x80"
        : "=a"(result)
        : "0"(4L), "b"(1L), "c"(buffer), "d"(length)
        : "memory"
    );
#else
    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(1L), "D"(1L), "S"(buffer), "d"(length)
        : "rcx", "r11", "memory"
    );
#endif
    return result;
}

static int read_pair(uint8_t pair[2])
{
#ifdef MINI_SHOGI_BINARY_ATOMIC_PAIR_IO
    long count = platform_read(pair, 2);
    if (count == 0)
        return 0;
    return count == 2 ? 1 : -1;
#else
    unsigned long received = 0;

    while (received < 2) {
        long count = platform_read(pair + received, 2 - received);
        if (count == 0)
            return received == 0 ? 0 : -1;
        if (count < 0)
            return -1;
        received += (unsigned long)count;
    }
    return 1;
#endif
}

static int write_pair(const uint8_t pair[2])
{
#ifdef MINI_SHOGI_BINARY_ATOMIC_PAIR_IO
    return platform_write(pair, 2) == 2;
#else
    unsigned long sent = 0;

    while (sent < 2) {
        long count = platform_write(pair + sent, 2 - sent);
        if (count <= 0)
            return 0;
        sent += (unsigned long)count;
    }
    return 1;
#endif
}

/*
 * Binary move protocol:
 *   board move: byte 0 = source square (0..80)
 *               byte 1 = destination square (0..80), bit 7 = promote
 *   drop:       byte 0 = 0x80 + (piece kind - PAWN), byte 1 = square (0..80)
 *   terminal:   FF FF
 *
 * The process starts a standard game as Black and immediately emits its first
 * move. Each following two-byte input is the opponent's move; the engine then
 * emits one reply. One process represents one game. The GUI handles clocks,
 * repetition and tournament adjudication.
 */

#ifdef MINI_SHOGI_BINARY_INPUT_PREVALIDATE
/* The binary protocol accepts external moves, while internally generated
   candidates use MINI_SHOGI_TRUST_GENERATED_MOVES to avoid regenerating the
   same candidate list during each legality test. Validate protocol input
   here before the shared move-application routine sees it. */
static int binary_input_move_is_pseudo_legal(Move move)
{
    Move generated[SHOGI_MAX_MOVES];
    int count = generate_pseudo_legal(&current_position, generated,
                                      SHOGI_MAX_MOVES);

    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;
    for (int i = 0; i < count; ++i)
        if (generated[i].from == move.from &&
            generated[i].to == move.to)
            return 1;
    return 0;
}
#endif

static int apply_opponent_move(const uint8_t pair[2])
{
    unsigned int first = pair[0];
    unsigned int second = pair[1];

    if (first & 0x80u) {
        Drop drop;
        if (first > 0x86u || second > 80u)
            return 0;
        drop.kind = (uint8_t)(first - 0x80u + PAWN);
        drop.to = (uint8_t)second;
#ifdef MINI_SHOGI_BINARY_INPUT_PREVALIDATE_DROPS
        if (!position_drop_is_pseudo_legal(&current_position,
                                           current_position.side_to_move,
                                           drop.kind, drop.to))
            return 0;
#endif
        return position_apply_drop_if_king_safe(&current_position, drop);
    }

    if (first > 80u || (second & 0x7fu) > 80u)
        return 0;

    {
        Move move;
        move.from = (uint8_t)first;
        move.to = (uint8_t)(second & 0x7fu);
        move.promote = (uint8_t)(second >> 7);
#ifdef MINI_SHOGI_BINARY_INPUT_PREVALIDATE
        if (!binary_input_move_is_pseudo_legal(move))
            return 0;
#endif
        return position_apply_legal_move(&current_position, move);
    }
}

static int choose_move(uint8_t pair[2])
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;

    count = generate_pseudo_legal(&current_position, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Move move = moves[i];

        move.promote = 0;
#ifdef MINI_SHOGI_BINARY_INPLACE
        if (position_apply_legal_move(&current_position, move)) {
            pair[0] = move.from;
            pair[1] = move.to;
            return 1;
        }
#else
        {
            Position next = current_position;
            if (position_apply_legal_move(&next, move)) {
                current_position = next;
                pair[0] = move.from;
                pair[1] = move.to;
                return 1;
            }
        }
#endif

        move.promote = 1;
#ifdef MINI_SHOGI_BINARY_INPLACE
        if (position_apply_legal_move(&current_position, move)) {
            pair[0] = move.from;
            pair[1] = (uint8_t)(move.to | 0x80u);
            return 1;
        }
#else
        {
            Position next = current_position;
            if (position_apply_legal_move(&next, move)) {
                current_position = next;
                pair[0] = move.from;
                pair[1] = (uint8_t)(move.to | 0x80u);
                return 1;
            }
        }
#endif
    }

    count = generate_pseudo_legal_drops(&current_position, drops,
                                        SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
#ifdef MINI_SHOGI_BINARY_INPLACE
        if (position_apply_drop_if_king_safe(&current_position, drops[i])) {
            pair[0] = (uint8_t)(0x80u + drops[i].kind - PAWN);
            pair[1] = drops[i].to;
            return 1;
        }
#else
        {
            Position next = current_position;
            if (position_apply_drop_if_king_safe(&next, drops[i])) {
                current_position = next;
                pair[0] = (uint8_t)(0x80u + drops[i].kind - PAWN);
                pair[1] = drops[i].to;
                return 1;
            }
        }
#endif
    }

    pair[0] = 0xff;
    pair[1] = 0xff;
    return 1;
}

int tiny_binary_main(void)
{
    /* DOS INT 21h transfers through DS:DX. A static buffer guarantees the
       protocol bytes reside in the COM program's data segment, not SS. */
    static uint8_t pair[2];

#ifndef MINI_SHOGI_INITIALIZED_STARTPOS
    position_start(&current_position);
#endif

    if (!choose_move(pair) || !write_pair(pair))
        return 1;

    for (;;) {
        int result = read_pair(pair);
        if (result == 0)
            return 0;
        if (result < 0 || !apply_opponent_move(pair))
            return 1;
        if (!choose_move(pair) || !write_pair(pair))
            return 1;
        if (pair[0] == 0xff && pair[1] == 0xff)
            return 0;
    }
}

/* Freestanding support for compiler-generated structure operations. */
void *memcpy(void *destination, const void *source, size_t length)
{
    unsigned char *out = (unsigned char *)destination;
    const unsigned char *in = (const unsigned char *)source;
    for (size_t i = 0; i < length; ++i)
        out[i] = in[i];
    return destination;
}

void *memset(void *destination, int value, size_t length)
{
    unsigned char *out = (unsigned char *)destination;
    for (size_t i = 0; i < length; ++i)
        out[i] = (unsigned char)value;
    return destination;
}

#ifdef MINI_SHOGI_DOS
int main(void)
{
    return tiny_binary_main();
}
#endif

