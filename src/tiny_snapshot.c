#include "shogi.h"

#ifdef MINI_SHOGI_PACKED_SNAPSHOT
#define SNAPSHOT_BYTES 60
#else
#define SNAPSHOT_BYTES 96
#endif

_Static_assert(sizeof(Position) == 96,
               "internal Position layout must be exactly 96 bytes");

static long linux_read(void *buffer, unsigned long length)
{
    long result;
#ifdef MINI_SHOGI_I386_SYSCALL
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

static long linux_write(const void *buffer, unsigned long length)
{
    long result;
#ifdef MINI_SHOGI_I386_SYSCALL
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

static int read_exact(uint8_t *buffer, unsigned long length)
{
    unsigned long received = 0;

    while (received < length) {
        long count = linux_read(buffer + received, length - received);
        if (count == 0)
            return received == 0 ? 0 : -1;
        if (count < 0)
            return -1;
        received += (unsigned long)count;
    }
    return 1;
}

static int write_exact(const uint8_t *buffer, unsigned long length)
{
    unsigned long sent = 0;

    while (sent < length) {
        long count = linux_write(buffer + sent, length - sent);
        if (count <= 0)
            return 0;
        sent += (unsigned long)count;
    }
    return 1;
}

static int base_piece_kind(int kind)
{
    switch (kind) {
    case PRO_PAWN: return PAWN;
    case PRO_LANCE: return LANCE;
    case PRO_KNIGHT: return KNIGHT;
    case PRO_SILVER: return SILVER;
    case HORSE: return BISHOP;
    case DRAGON: return ROOK;
    default: return kind;
    }
}

/*
 * A snapshot is exactly 96 bytes:
 *   0..80  : board squares in the engine's 0..80 order
 *   81..87 : Black's hand counts, PAWN through ROOK
 *   88..94 : White's hand counts, PAWN through ROOK
 *   95     : side to move (0 = Black, 1 = White)
 *
 * A request is answered with exactly two bytes:
 *   board move: source (0..80), destination (0..80); bit 7 of byte 2
 *               means promotion
 *   drop:       0x80 + piece kind - PAWN, destination (0..80)
 *   no legal move: FF FF
 *   invalid snapshot: FE FF
 *
 * The process is stateless across requests. The caller sends the complete
 * position for each turn and owns the game history, clock, repetition,
 * resignation and tournament adjudication.
 */

static int decode_snapshot(Position *position, const uint8_t input[SNAPSHOT_BYTES])
{
#ifdef MINI_SHOGI_PACKED_SNAPSHOT
    /* 476-bit little-endian layout: 81 x 5-bit pieces, 14 x 5-bit hand
       counts, and one side-to-move bit. Total: 60 bytes. */
    uint32_t bits = 0;
    unsigned int available = 0;
    unsigned int offset = 0;

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        while (available < 5) {
            bits |= (uint32_t)input[offset++] << available;
            available += 8;
        }
        position->board[square] = (uint8_t)(bits & 31u);
        bits >>= 5;
        available -= 5;
    }
    for (int side = 0; side < 2; ++side) {
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind) {
            while (available < 5) {
                bits |= (uint32_t)input[offset++] << available;
                available += 8;
            }
            position->hand[side][kind] = (uint8_t)(bits & 31u);
            bits >>= 5;
            available -= 5;
        }
    }
    while (available < 1) {
        bits |= (uint32_t)input[offset++] << available;
        available += 8;
    }
    position->side_to_move = (uint8_t)(bits & 1u);
#else
#ifdef MINI_SHOGI_TRUST_VALID_SNAPSHOT
    /* Caller guarantees a valid 96-byte Position snapshot. */
    uint8_t *destination = (uint8_t *)position;
#ifdef MINI_SHOGI_TRUSTED_COPY_REP
#ifdef MINI_SHOGI_I386_SYSCALL
    uint32_t *destination_words = (uint32_t *)destination;
    const uint32_t *source_words = (const uint32_t *)input;
    unsigned long words = sizeof(*position) / sizeof(uint32_t);
    __asm__ volatile (
        "rep movsl"
        : "+D"(destination_words), "+S"(source_words), "+c"(words)
        :
        : "memory"
    );
#else
    const uint8_t *source = input;
    unsigned long words = sizeof(*position) / 8u;
    __asm__ volatile (
        "rep movsq"
        : "+D"(destination), "+S"(source), "+c"(words)
        :
        : "memory"
    );
#endif
#else
    for (int i = 0; i < SNAPSHOT_BYTES; ++i)
        destination[i] = input[i];
#endif
#else
    for (int square = 0; square < SHOGI_SQUARES; ++square)
        position->board[square] = input[square];
    for (int side = 0; side < 2; ++side)
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
            position->hand[side][kind] =
                input[81 + side * SHOGI_HAND_TYPES + kind];
    position->side_to_move = input[95];
#endif
#endif

#ifdef MINI_SHOGI_TRUST_VALID_SNAPSHOT
    return 1;
#else
    static const uint8_t material[SHOGI_HAND_TYPES] = {
        18, 4, 4, 4, 4, 2, 2
    };
    unsigned int counts[SHOGI_HAND_TYPES] = {0};
    unsigned int kings[2] = {0, 0};

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = position->board[square];
        int kind;
        int side;

        if (piece == EMPTY)
            continue;
        if ((piece & 0xe0u) != 0)
            return 0;

        kind = PIECE_KIND(piece);
        if (kind < PAWN || kind > DRAGON)
            return 0;

        side = PIECE_SIDE(piece) ? 1 : 0;
        kind = base_piece_kind(kind);
        if (kind == KING) {
            ++kings[side];
        } else {
            if (kind < PAWN || kind > ROOK)
                return 0;
            ++counts[kind - PAWN];
        }
    }

    for (int side = 0; side < 2; ++side) {
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
            counts[kind] += position->hand[side][kind];
    }

    if (position->side_to_move > 1 || kings[0] != 1 || kings[1] != 1)
        return 0;

    for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
        if (counts[kind] != material[kind])
            return 0;

    /* The side not to move cannot legally be left in check. */
    if (position_in_check(position, 1 - position->side_to_move) != 0)
        return 0;

    return 1;
#endif
}

static int choose_move(Position *position, uint8_t output[2])
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;

    count = generate_pseudo_legal(position, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Move move = moves[i];

        move.promote = 0;
        if (position_apply_legal_move(position, move)) {
            output[0] = move.from;
            output[1] = move.to;
            return 1;
        }

        move.promote = 1;
        if (position_apply_legal_move(position, move)) {
            output[0] = move.from;
            output[1] = (uint8_t)(move.to | 0x80u);
            return 1;
        }
    }

    count = generate_pseudo_legal_drops(position, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        if (position_apply_drop_if_king_safe(position, drops[i])) {
            output[0] = (uint8_t)(0x80u + drops[i].kind - PAWN);
            output[1] = drops[i].to;
            return 1;
        }
    }

    output[0] = 0xff;
    output[1] = 0xff;
    return 1;
}

int tiny_snapshot_main(void)
{
    uint8_t input[SNAPSHOT_BYTES];
    uint8_t output[2];
    Position position;

    for (;;) {
        int result = read_exact(input, sizeof(input));
        if (result == 0)
            return 0;
        if (result < 0)
            return 1;

        if (!decode_snapshot(&position, input)) {
            output[0] = 0xfe;
            output[1] = 0xff;
        } else if (!choose_move(&position, output)) {
            output[0] = 0xff;
            output[1] = 0xff;
        }

        if (!write_exact(output, sizeof(output)))
            return 1;
    }
}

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
