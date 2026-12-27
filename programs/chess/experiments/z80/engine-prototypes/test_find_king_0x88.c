#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define BOARD_BYTES 256
#define IMAGE_BYTES 41
#define EXPECTED_CASES (64u * 2u + 2u + 2u + 64u * 2u)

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

static void make_empty_board(uint8_t board[BOARD_BYTES]) {
    unsigned i;
    memset(board, 0, BOARD_BYTES);
    for (i = 0; i < BOARD_BYTES; ++i)
        if (i & 0x88u)
            board[i] = 0xee;
}

static uint32_t random_next(uint32_t *state) {
    *state = *state * 1664525u + 1013904223u;
    return *state;
}

static int run_case(Z80EX_CONTEXT *cpu, Machine *m,
                    const uint8_t board[BOARD_BYTES], uint8_t side,
                    uint8_t expected, unsigned case_id) {
    unsigned steps;
    Z80EX_WORD af;

    memcpy(m->mem + BOARD_PAGE, board, BOARD_BYTES);
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)side << 8));

    for (steps = 0; steps < 1000; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 1000) {
        fprintf(stderr, "find-king timeout: case=%u side=%u\n", case_id, side);
        return 0;
    }

    af = z80ex_get_reg(cpu, regAF);
    if (((af >> 8) & 0xffu) != expected) {
        fprintf(stderr,
                "find-king mismatch: case=%u side=%u got=%02x expected=%02x\n",
                case_id, side, (unsigned)(af >> 8), expected);
        return 0;
    }
    return z80ex_get_reg(cpu, regSP) == 0xfffe;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES], board[BOARD_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned square, side, cases = 0;
    uint32_t seed = 0x88a11ce5u;

    if (argc != 2) {
        fprintf(stderr, "usage: %s find-king-0x88.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        size_t got;
        if (!f) {
            perror(argv[1]);
            return 2;
        }
        got = fread(image, 1, sizeof(image), f);
        if (ferror(f) || fgetc(f) != EOF || got != sizeof(image)) {
            fprintf(stderr, "expected exactly %u bytes, got %zu\n",
                    IMAGE_BYTES, got);
            fclose(f);
            return 2;
        }
        fclose(f);
    }
    memcpy(machine.mem + LOAD_ADDRESS, image, sizeof(image));

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    /* Every valid square, each colour, with an opposite-colour king present. */
    for (square = 0; square < 128; ++square) {
        if (square & 0x88u)
            continue;
        for (side = 0; side <= 2; side += 2) {
            unsigned other = side == 0 ? 0x77u : 0x00u;
            if (other == square)
                other ^= 0x77u;
            make_empty_board(board);
            board[square] = (uint8_t)(side | 0x41u);
            board[other] = (uint8_t)((side ^ 2u) | 0x41u);
            if (!run_case(cpu, &machine, board, (uint8_t)side,
                          (uint8_t)square, cases)) {
                z80ex_destroy(cpu);
                return 1;
            }
            ++cases;
        }
    }

    /* Both colours absent in turn: the routine must return the 0x88 sentinel. */
    for (side = 0; side <= 2; side += 2) {
        make_empty_board(board);
        board[side == 0 ? 0x70 : 0x00] = (uint8_t)((side ^ 2u) | 0x41u);
        if (!run_case(cpu, &machine, board, (uint8_t)side, 0x80, cases)) {
            z80ex_destroy(cpu);
            return 1;
        }
        ++cases;
    }

    /* Standard initial position: white king e1=04, black king e8=74. */
    make_empty_board(board);
    {
        static const uint8_t white_back[8] =
            {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
        static const uint8_t black_back[8] =
            {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};
        unsigned file;
        for (file = 0; file < 8; ++file) {
            board[file] = white_back[file];
            board[0x70u+file] = black_back[file];
        }
    }
    if (!run_case(cpu, &machine, board, 0, 0x04, cases++ ) ||
        !run_case(cpu, &machine, board, 2, 0x74, cases++)) {
        z80ex_destroy(cpu);
        return 1;
    }

    /* Seeded boards with exactly one king for each colour plus other pieces. */
    for (square = 0; square < 64; ++square) {
        unsigned white_king, black_king, placed = 0;
        make_empty_board(board);
        white_king = random_next(&seed) % 128u;
        while (white_king & 0x88u)
            white_king = random_next(&seed) % 128u;
        black_king = random_next(&seed) % 128u;
        while ((black_king & 0x88u) || black_king == white_king)
            black_king = random_next(&seed) % 128u;
        board[white_king] = 0x41;
        board[black_king] = 0x43;
        while (placed < 16) {
            unsigned sq = random_next(&seed) % 128u;
            static const uint8_t pieces[] =
                {0x05,0x11,0x19,0x29,0x39,0x07,0x13,0x1b,0x2b,0x3b};
            if ((sq & 0x88u) || board[sq])
                continue;
            board[sq] = pieces[random_next(&seed) %
                (unsigned)(sizeof(pieces)/sizeof(pieces[0]))];
            ++placed;
        }
        if (!run_case(cpu, &machine, board, 0, (uint8_t)white_king, cases++ ) ||
            !run_case(cpu, &machine, board, 2, (uint8_t)black_king, cases++)) {
            z80ex_destroy(cpu);
            return 1;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u king-location cases (all 64 squares, missing kings, opening, seeded boards)\n",
           cases);
    return cases == EXPECTED_CASES ? 0 : 1;
}
