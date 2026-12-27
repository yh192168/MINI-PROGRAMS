#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define OUTPUT_ADDRESS 0x9300
#define BINARY_BYTES 59
#define CASE_COUNT (64u * 16u * 7u * 2u * 3u)

static const int8_t vector_sets[3][8] = {
    { 1, -1, 16, -16, 0, 0, 0, 0 },
    { 15, -15, 17, -17, 0, 0, 0, 0 },
    { 1, -1, 16, -16, 15, -15, 17, -17 }
};
static const unsigned direction_counts[3] = {4, 4, 8};
static const unsigned vector_table_offsets[3] = {40, 45, 50};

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
                    unsigned type, unsigned special_direction,
                    unsigned special_distance, uint8_t side,
                    unsigned special_state) {
    uint8_t expected[64];
    unsigned expected_count = 0, direction;
    uint8_t enemy_piece = (uint8_t)((side ^ 2u) | 1u);
    uint8_t friendly_piece = (uint8_t)(side | 1u);
    Z80EX_WORD out_end;
    int special_target = (int)source +
        (int)vector_sets[type][special_direction] * (int)special_distance;
    uint8_t special_square = (uint8_t)special_target;

    for (unsigned i = 0; i < 256; ++i)
        m->mem[BOARD_PAGE + i] = (i & 0x88u) ? enemy_piece : 0;
    m->mem[BOARD_PAGE + source] = friendly_piece;

    if (special_state == 0)
        m->mem[BOARD_PAGE + special_square] = 0;
    else if (special_state == 1)
        m->mem[BOARD_PAGE + special_square] = friendly_piece;
    else
        m->mem[BOARD_PAGE + special_square] = enemy_piece;

    /* Independent geometric oracle: walk each signed ray until offboard or
       the first blocker. Friendly pieces block without capture; enemies are
       included once and then terminate the ray. */
    for (direction = 0; direction < direction_counts[type]; ++direction) {
        unsigned distance;
        for (distance = 1; distance <= 7; ++distance) {
            int square = (int)source +
                (int)vector_sets[type][direction] * (int)distance;
            uint8_t target = (uint8_t)square;
            uint8_t occupant;
            if (target & 0x88u)
                break;
            occupant = m->mem[BOARD_PAGE + target];
            if (occupant && ((occupant & 2u) == side))
                break;
            expected[expected_count++] = target;
            if (occupant)
                break;
        }
    }

    memset(m->mem + OUTPUT_ADDRESS, 0xcc, 64);
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
    z80ex_set_reg(cpu, regB, (Z80EX_WORD)source);
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)side << 8));
    z80ex_set_reg(cpu, regDE, OUTPUT_ADDRESS);
    z80ex_set_reg(cpu, regHL,
                  (Z80EX_WORD)(LOAD_ADDRESS + vector_table_offsets[type]));

    {
        unsigned steps;
        for (steps = 0; steps < 2000; ++steps) {
            if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
                break;
            z80ex_step(cpu);
        }
        if (steps == 2000) {
            fprintf(stderr,
                    "timeout: src=%02x type=%u dir=%u dist=%u side=%u state=%u\n",
                    source, type, special_direction, special_distance,
                    side, special_state);
            return 0;
        }
    }

    out_end = z80ex_get_reg(cpu, regDE);
    if (out_end < OUTPUT_ADDRESS ||
        out_end - OUTPUT_ADDRESS != expected_count) {
        fprintf(stderr,
                "count mismatch: src=%02x type=%u dir=%u dist=%u side=%u state=%u got=%u expected=%u\n",
                source, type, special_direction, special_distance, side,
                special_state, (unsigned)(out_end - OUTPUT_ADDRESS),
                expected_count);
        return 0;
    }
    if (memcmp(m->mem + OUTPUT_ADDRESS, expected, expected_count) != 0) {
        fprintf(stderr,
                "ray list mismatch: src=%02x type=%u dir=%u dist=%u side=%u state=%u\n",
                source, type, special_direction, special_distance, side,
                special_state);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[BINARY_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned rank, file, type, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s slider-rays-0x88.bin\n", argv[0]);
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
            for (type = 0; type < 3; ++type) {
                unsigned direction, distance, side, state;
                for (direction = 0; direction < direction_counts[type]; ++direction) {
                    for (distance = 1; distance <= 7; ++distance) {
                        for (side = 0; side <= 2; side += 2) {
                            for (state = 0; state < 3; ++state) {
                                if (!run_case(cpu, &machine, source, type,
                                              direction, distance,
                                              (uint8_t)side, state)) {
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
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/%u 0x88 rook/bishop/queen ray cases (edge, blocker distance, side, empty/friendly/enemy)\n",
           tested, CASE_COUNT);
    return tested == CASE_COUNT ? 0 : 1;
}
