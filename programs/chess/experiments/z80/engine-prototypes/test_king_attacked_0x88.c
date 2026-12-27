#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define ATTACK_LOAD 31000
#define SCAN_LOAD 30000
#define PAWN_BASE 0x7600
#define SLIDER_BASE 0x7700
#define LEAPER_BASE 0x7800
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define BOARD_BYTES 256
#define MOVE_BUFFER 0x9a00
#define ATTACK_SCRATCH 0xbfff
#define ATTACK_BYTES 45
#define SCANNER_BYTES 119
#define PAWN_BYTES 77
#define SLIDER_BYTES 59
#define LEAPER_BYTES 48
#define POSITION_COUNT 33
#define CHECK_CASES (POSITION_COUNT * 64u * 2u)

static const int8_t knight_vectors[8] = {
    -33, -31, -18, -14, 14, 18, 31, 33
};
static const int8_t king_vectors[8] = {
    -17, -16, -15, -1, 1, 15, 16, 17
};
static const int8_t rook_vectors[4] = {1, -1, 16, -16};
static const int8_t bishop_vectors[4] = {15, -15, 17, -17};
static const int8_t queen_vectors[8] = {1, -1, 16, -16, 15, -15, 17, -17};
static const uint8_t piece_codes[12] = {
    0x05, 0x11, 0x19, 0x29, 0x39, 0x41,
    0x07, 0x13, 0x1b, 0x2b, 0x3b, 0x43
};

typedef struct {
    uint8_t mem[65536];
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1_state, void *user_data) {
    Machine *m = (Machine *)user_data;
    (void)cpu;
    (void)m1_state;
    return m->mem[address];
}

static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user_data) {
    Machine *m = (Machine *)user_data;
    (void)cpu;
    m->mem[address] = value;
}

static int load_exact(const char *path, uint8_t *dst, size_t expected) {
    FILE *f = fopen(path, "rb");
    size_t got;
    if (!f) {
        perror(path);
        return 0;
    }
    got = fread(dst, 1, expected, f);
    if (got != expected || fgetc(f) != EOF || ferror(f)) {
        fprintf(stderr, "%s: expected exactly %zu bytes\n", path, expected);
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

static void make_empty_board(uint8_t board[BOARD_BYTES]) {
    unsigned i;
    memset(board, 0, BOARD_BYTES);
    for (i = 0; i < BOARD_BYTES; ++i)
        if (i & 0x88u)
            board[i] = 3; /* poison every invalid square */
}

static void make_start_position(uint8_t board[BOARD_BYTES]) {
    static const uint8_t white_back[8] = {
        0x29, 0x11, 0x19, 0x39, 0x41, 0x19, 0x11, 0x29
    };
    static const uint8_t black_back[8] = {
        0x2b, 0x13, 0x1b, 0x3b, 0x43, 0x1b, 0x13, 0x2b
    };
    unsigned file;
    make_empty_board(board);
    for (file = 0; file < 8; ++file) {
        board[file] = white_back[file];
        board[0x10u + file] = 0x05;
        board[0x60u + file] = 0x07;
        board[0x70u + file] = black_back[file];
    }
}

static uint32_t random_next(uint32_t *state) {
    *state = *state * 1664525u + 1013904223u;
    return *state;
}

static void make_random_position(uint8_t board[BOARD_BYTES], uint32_t *seed) {
    unsigned count, placed = 0;
    make_empty_board(board);
    count = 2u + random_next(seed) % 30u;
    while (placed < count) {
        unsigned square = random_next(seed) % 128u;
        uint8_t piece;
        if (square & 0x88u)
            continue;
        if (board[square] != 0)
            continue;
        piece = piece_codes[random_next(seed) % 12u];
        board[square] = piece;
        ++placed;
    }
}

static int is_attacked_reference(const uint8_t board[BOARD_BYTES],
                                 uint8_t target, uint8_t attacker_side) {
    unsigned source;
    for (source = 0; source < 128; ++source) {
        uint8_t piece;
        if (source & 0x88u)
            continue;
        piece = board[source];
        if (!piece || ((piece & 2u) != attacker_side))
            continue;

        if (piece & 0x04u) {
            int forward = attacker_side == 0 ? 16 : -16;
            uint8_t left = (uint8_t)((int)source + forward - 1);
            uint8_t right = (uint8_t)((int)source + forward + 1);
            if (!(left & 0x88u) && left == target)
                return 1;
            if (!(right & 0x88u) && right == target)
                return 1;
        } else if (piece & 0x40u) {
            unsigned i;
            for (i = 0; i < 8; ++i) {
                uint8_t dest = (uint8_t)(source + king_vectors[i]);
                if (!(dest & 0x88u) && dest == target)
                    return 1;
            }
        } else if (piece & 0x08u) {
            const int8_t *vectors;
            unsigned count, i;
            if ((piece & 0x30u) == 0x10u) {
                vectors = bishop_vectors;
                count = 4;
            } else if ((piece & 0x30u) == 0x20u) {
                vectors = rook_vectors;
                count = 4;
            } else {
                vectors = queen_vectors;
                count = 8;
            }
            for (i = 0; i < count; ++i) {
                unsigned distance;
                for (distance = 1; distance <= 7; ++distance) {
                    uint8_t dest = (uint8_t)((int)source +
                        (int)vectors[i] * (int)distance);
                    if (dest & 0x88u)
                        break;
                    if (dest == target)
                        return 1;
                    if (board[dest])
                        break;
                }
            }
        } else {
            unsigned i;
            for (i = 0; i < 8; ++i) {
                uint8_t dest = (uint8_t)(source + knight_vectors[i]);
                if (!(dest & 0x88u) && dest == target)
                    return 1;
            }
        }
    }
    return 0;
}

static int run_case(Z80EX_CONTEXT *cpu, Machine *machine,
                    const uint8_t board[BOARD_BYTES], uint8_t target,
                    uint8_t attacker_side, unsigned position_id) {
    unsigned steps;
    uint8_t query_board[BOARD_BYTES];
    int expected;
    Z80EX_WORD a;

    memcpy(query_board, board, BOARD_BYTES);
    /* Model the queried square as the enemy king, so pawn diagonals are
       represented as captures just as they are in an actual check test. */
    query_board[target] = attacker_side == 0 ? 0x43 : 0x41;
    expected = is_attacked_reference(query_board, target, attacker_side);
    memcpy(machine->mem + BOARD_PAGE, query_board, BOARD_BYTES);
    memset(machine->mem + MOVE_BUFFER, 0xcc, 2048);
    machine->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    machine->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, ATTACK_LOAD);
    z80ex_set_reg(cpu, regAF, (Z80EX_WORD)((unsigned)target << 8));
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)attacker_side << 8));

    for (steps = 0; steps < 300000; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 300000) {
        fprintf(stderr, "attack detector timeout: position=%u target=%02x side=%u\n",
                position_id, target, attacker_side);
        return 0;
    }

    a = z80ex_get_reg(cpu, regAF);
    if (((a >> 8) & 0xffu) != (unsigned)expected) {
        fprintf(stderr,
                "attack mismatch: position=%u target=%02x side=%u got=%u expected=%d steps=%u\n",
                position_id, target, attacker_side, (unsigned)(a >> 8),
                expected, steps);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t attack[ATTACK_BYTES], scanner[SCANNER_BYTES];
    uint8_t pawn[PAWN_BYTES], slider[SLIDER_BYTES], leaper[LEAPER_BYTES];
    Z80EX_CONTEXT *cpu;
    uint8_t board[BOARD_BYTES];
    uint32_t seed = 0x8800c0deu;
    unsigned position, rank, file, side, tested = 0;

    if (argc != 6) {
        fprintf(stderr,
                "usage: %s attack.bin scanner.bin pawn.bin slider.bin leaper.bin\n",
                argv[0]);
        return 2;
    }
    if (!load_exact(argv[1], attack, sizeof(attack)) ||
        !load_exact(argv[2], scanner, sizeof(scanner)) ||
        !load_exact(argv[3], pawn, sizeof(pawn)) ||
        !load_exact(argv[4], slider, sizeof(slider)) ||
        !load_exact(argv[5], leaper, sizeof(leaper)))
        return 2;

    memcpy(machine.mem + ATTACK_LOAD, attack, sizeof(attack));
    memcpy(machine.mem + SCAN_LOAD, scanner, sizeof(scanner));
    memcpy(machine.mem + PAWN_BASE, pawn, sizeof(pawn));
    memcpy(machine.mem + SLIDER_BASE, slider, sizeof(slider));
    memcpy(machine.mem + LEAPER_BASE, leaper, sizeof(leaper));

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    for (position = 0; position < POSITION_COUNT; ++position) {
        if (position == 0)
            make_start_position(board);
        else
            make_random_position(board, &seed);

        for (rank = 0; rank < 8; ++rank) {
            for (file = 0; file < 8; ++file) {
                uint8_t target = (uint8_t)(rank * 16u + file);
                for (side = 0; side <= 2; side += 2) {
                    if (!run_case(cpu, &machine, board, target,
                                  (uint8_t)side, position)) {
                        z80ex_destroy(cpu);
                        return 1;
                    }
                    ++tested;
                }
            }
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u king-square attack queries (standard opening + 32 seeded positions, both attacker colours)\n",
           tested);
    return tested == CHECK_CASES ? 0 : 1;
}
