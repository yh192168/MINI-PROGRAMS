#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define SCAN_LOAD 30000
#define PAWN_BASE 0x7600
#define SLIDER_BASE 0x7700
#define LEAPER_BASE 0x7800
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define OUTPUT_ADDRESS 0x9800
#define OUTPUT_CAPACITY 4096
#define SCANNER_BYTES 119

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

static int load_file(const char *path, uint8_t *dst, size_t max_length,
                     size_t exact_length, size_t *actual_length) {
    FILE *f = fopen(path, "rb");
    long length;
    if (!f) {
        perror(path);
        return 0;
    }
    if (fseek(f, 0, SEEK_END) != 0 || (length = ftell(f)) < 0 ||
        fseek(f, 0, SEEK_SET) != 0 || (size_t)length > max_length ||
        (exact_length && (size_t)length != exact_length)) {
        fprintf(stderr, "bad size for %s\n", path);
        fclose(f);
        return 0;
    }
    if (fread(dst, 1, (size_t)length, f) != (size_t)length ||
        fgetc(f) != EOF) {
        fprintf(stderr, "failed to read %s\n", path);
        fclose(f);
        return 0;
    }
    fclose(f);
    *actual_length = (size_t)length;
    return 1;
}

static void set_piece(uint8_t board[256], unsigned square, uint8_t piece) {
    board[square] = piece;
}

static void make_empty_board(uint8_t board[256]) {
    unsigned i;
    memset(board, 0, 256);
    for (i = 0; i < 256; ++i) {
        if (i & 0x88u)
            board[i] = 3; /* opposing piece poisons every invalid square */
    }
}

static void make_start_position(uint8_t board[256]) {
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

static void make_random_position(uint8_t board[256], uint32_t *seed) {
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

static void append_leaper(uint8_t board[256], unsigned source,
                          uint8_t side, const int8_t vectors[8],
                          uint8_t *out, size_t *length) {
    unsigned i;
    for (i = 0; i < 8; ++i) {
        uint8_t target = (uint8_t)(source + vectors[i]);
        uint8_t occupant;
        if (target & 0x88u)
            continue;
        occupant = board[target];
        if (!occupant || ((occupant & 2u) != side))
            out[(*length)++] = target;
    }
}

static void append_pawn(uint8_t board[256], unsigned source, uint8_t side,
                        uint8_t *out, size_t *length) {
    int step = side == 0 ? 16 : -16;
    uint8_t target = (uint8_t)((int)source + step);
    if (!(target & 0x88u) && board[target] == 0)
        out[(*length)++] = target;

    target = (uint8_t)((int)source + step - 1);
    if (!(target & 0x88u) && board[target] &&
        ((board[target] & 2u) != side))
        out[(*length)++] = target;

    target = (uint8_t)((int)source + step + 1);
    if (!(target & 0x88u) && board[target] &&
        ((board[target] & 2u) != side))
        out[(*length)++] = target;
}

static void append_slider(uint8_t board[256], unsigned source,
                          uint8_t side, const int8_t *vectors,
                          unsigned vector_count, uint8_t *out,
                          size_t *length) {
    unsigned direction;
    for (direction = 0; direction < vector_count; ++direction) {
        unsigned distance;
        for (distance = 1; distance <= 7; ++distance) {
            uint8_t target = (uint8_t)((int)source +
                (int)vectors[direction] * (int)distance);
            uint8_t occupant;
            if (target & 0x88u)
                break;
            occupant = board[target];
            if (occupant && ((occupant & 2u) == side))
                break;
            out[(*length)++] = target;
            if (occupant)
                break;
        }
    }
}

static size_t build_reference(const uint8_t board[256], uint8_t side,
                              uint8_t *out) {
    size_t length = 0;
    unsigned source;
    for (source = 0; source < 128; ++source) {
        uint8_t piece;
        if (source & 0x88u)
            continue;
        piece = board[source];
        if (!piece || ((piece & 2u) != side))
            continue;

        out[length++] = (uint8_t)source;
        if (piece & 0x04u) {
            append_pawn((uint8_t *)board, source, side, out, &length);
        } else if (piece & 0x40u) {
            append_leaper((uint8_t *)board, source, side,
                          king_vectors, out, &length);
        } else if (piece & 0x08u) {
            if ((piece & 0x30u) == 0x10u)
                append_slider((uint8_t *)board, source, side,
                              bishop_vectors, 4, out, &length);
            else if ((piece & 0x30u) == 0x20u)
                append_slider((uint8_t *)board, source, side,
                              rook_vectors, 4, out, &length);
            else
                append_slider((uint8_t *)board, source, side,
                              queen_vectors, 8, out, &length);
        } else {
            append_leaper((uint8_t *)board, source, side,
                          knight_vectors, out, &length);
        }
        out[length++] = 0x88; /* source-group separator, never an on-board square */
    }
    return length;
}

static int run_position(Z80EX_CONTEXT *cpu, Machine *m,
                        const uint8_t board[256], uint8_t side,
                        unsigned position_id) {
    uint8_t expected[OUTPUT_CAPACITY];
    size_t expected_length = build_reference(board, side, expected);
    Z80EX_WORD out_end;
    unsigned steps, i;

    for (i = 0; i < 256; ++i)
        m->mem[BOARD_PAGE + i] = board[i];
    memset(m->mem + OUTPUT_ADDRESS, 0xcc, OUTPUT_CAPACITY);
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, SCAN_LOAD);
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)side << 8));
    z80ex_set_reg(cpu, regDE, OUTPUT_ADDRESS);

    for (steps = 0; steps < 200000; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 200000) {
        fprintf(stderr, "scan timeout: position=%u side=%u\n",
                position_id, side);
        return 0;
    }

    out_end = z80ex_get_reg(cpu, regDE);
    if (out_end < OUTPUT_ADDRESS ||
        out_end - OUTPUT_ADDRESS != expected_length) {
        fprintf(stderr,
                "scan length mismatch: position=%u side=%u got=%u expected=%zu\n",
                position_id, side,
                (unsigned)(out_end - OUTPUT_ADDRESS), expected_length);
        return 0;
    }
    if (memcmp(m->mem + OUTPUT_ADDRESS, expected, expected_length) != 0) {
        fprintf(stderr, "scan move-list mismatch: position=%u side=%u\n",
                position_id, side);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t scanner[SCANNER_BYTES];
    uint8_t pawn[77], slider[59], leaper[48];
    size_t scanner_length, module_length;
    Z80EX_CONTEXT *cpu;
    uint8_t board[256];
    uint32_t seed = 0x8800c0deu;
    unsigned position, tested = 0;

    if (argc != 5) {
        fprintf(stderr,
                "usage: %s scanner.bin pawn.bin slider.bin leaper.bin\n",
                argv[0]);
        return 2;
    }
    if (!load_file(argv[1], scanner, sizeof(scanner), SCANNER_BYTES, &scanner_length) ||
        !load_file(argv[2], pawn, sizeof(pawn), sizeof(pawn), &module_length) ||
        !load_file(argv[3], slider, sizeof(slider), sizeof(slider), &module_length) ||
        !load_file(argv[4], leaper, sizeof(leaper), sizeof(leaper), &module_length)) {
        return 2;
    }

    memcpy(machine.mem + SCAN_LOAD, scanner, scanner_length);
    memcpy(machine.mem + PAWN_BASE, pawn, sizeof(pawn));
    memcpy(machine.mem + SLIDER_BASE, slider, sizeof(slider));
    memcpy(machine.mem + LEAPER_BASE, leaper, sizeof(leaper));

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    make_start_position(board);
    for (unsigned side = 0; side <= 2; side += 2) {
        if (!run_position(cpu, &machine, board, (uint8_t)side, 0)) {
            z80ex_destroy(cpu);
            return 1;
        }
        ++tested;
    }

    for (position = 1; position <= 128; ++position) {
        make_random_position(board, &seed);
        for (unsigned side = 0; side <= 2; side += 2) {
            if (!run_position(cpu, &machine, board, (uint8_t)side, position)) {
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u integrated 0x88 board scans; standard start + 128 seeded positions, both sides, ordered grouped destination lists\n",
           tested);
    return 0;
}
