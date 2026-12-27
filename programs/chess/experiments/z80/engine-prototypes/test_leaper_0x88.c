#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define OUTPUT_ADDRESS 0x9500
#define BINARY_BYTES 48
#define KNIGHT_VECTOR_OFFSET 30
#define KING_VECTOR_OFFSET 39
#define CASE_COUNT (64u * 2u * 8u * 2u * 3u)

static const int8_t vector_sets[2][8] = {
    {-33, -31, -18, -14, 14, 18, 31, 33},
    {-17, -16, -15, -1, 1, 15, 16, 17}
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

static int run_case(Z80EX_CONTEXT *cpu, Machine *m, unsigned source,
                    unsigned type, unsigned direction, uint8_t side,
                    unsigned occupancy_state) {
    uint8_t expected[8];
    uint8_t friendly = (uint8_t)(side | 1u);
    uint8_t enemy = (uint8_t)((side ^ 2u) | 1u);
    uint8_t target = (uint8_t)(source + vector_sets[type][direction]);
    unsigned expected_count = 0, i, steps;
    Z80EX_WORD out_end;

    for (i = 0; i < 256; ++i)
        m->mem[BOARD_PAGE + i] = (i & 0x88u) ? enemy : 0;
    m->mem[BOARD_PAGE + source] = friendly;
    if (occupancy_state == 0)
        m->mem[BOARD_PAGE + target] = 0;
    else if (occupancy_state == 1)
        m->mem[BOARD_PAGE + target] = friendly;
    else
        m->mem[BOARD_PAGE + target] = enemy;

    for (i = 0; i < 8; ++i) {
        uint8_t square = (uint8_t)(source + vector_sets[type][i]);
        uint8_t occupant;
        if (square & 0x88u)
            continue;
        occupant = m->mem[BOARD_PAGE + square];
        if (!occupant || ((occupant & 2u) != side))
            expected[expected_count++] = square;
    }

    memset(m->mem + OUTPUT_ADDRESS, 0xcc, 16);
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
    z80ex_set_reg(cpu, regB, (Z80EX_WORD)source);
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)side << 8));
    z80ex_set_reg(cpu, regDE, OUTPUT_ADDRESS);
    z80ex_set_reg(cpu, regHL,
        (Z80EX_WORD)(LOAD_ADDRESS +
            (type == 0 ? KNIGHT_VECTOR_OFFSET : KING_VECTOR_OFFSET)));

    for (steps = 0; steps < 1500; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 1500) {
        fprintf(stderr, "timeout: src=%02x type=%u dir=%u side=%u occ=%u\n",
                source, type, direction, side, occupancy_state);
        return 0;
    }

    out_end = z80ex_get_reg(cpu, regDE);
    if (out_end < OUTPUT_ADDRESS ||
        out_end - OUTPUT_ADDRESS != expected_count) {
        fprintf(stderr,
                "count mismatch: src=%02x type=%u dir=%u side=%u occ=%u got=%u expected=%u\n",
                source, type, direction, side, occupancy_state,
                (unsigned)(out_end - OUTPUT_ADDRESS), expected_count);
        return 0;
    }
    if (memcmp(m->mem + OUTPUT_ADDRESS, expected, expected_count) != 0) {
        fprintf(stderr, "leaper list mismatch: src=%02x type=%u dir=%u side=%u occ=%u\n",
                source, type, direction, side, occupancy_state);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[BINARY_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned rank, file, type, direction, side, occupancy, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s leaper-0x88.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        size_t length;
        if (!f) {
            perror(argv[1]);
            return 2;
        }
        length = fread(image, 1, sizeof(image), f);
        if (ferror(f) || fgetc(f) != EOF || length != sizeof(image)) {
            fprintf(stderr, "expected exactly %u bytes, got %zu\n",
                    BINARY_BYTES, length);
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

    for (rank = 0; rank < 8; ++rank) {
        for (file = 0; file < 8; ++file) {
            unsigned source = rank * 16u + file;
            for (type = 0; type < 2; ++type) {
                for (direction = 0; direction < 8; ++direction) {
                    for (side = 0; side <= 2; side += 2) {
                        for (occupancy = 0; occupancy < 3; ++occupancy) {
                            if (!run_case(cpu, &machine, source, type,
                                          direction, (uint8_t)side,
                                          occupancy)) {
                                z80ex_destroy(cpu);
                                return 1;
                            }
                            ++tested;
                        }
                    }
                }
            }
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/%u shared knight/king 0x88 leaper cases (all origins, sides, directions and occupancies)\n",
           tested, CASE_COUNT);
    return tested == CASE_COUNT ? 0 : 1;
}
