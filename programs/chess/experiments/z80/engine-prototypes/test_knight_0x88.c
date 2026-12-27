#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define OUTPUT_ADDRESS 0x9200
#define BINARY_BYTES 42
#define CASE_COUNT (64u * 8u * 2u * 3u)

static const int8_t knight_offsets[8] = {
    -33, -31, -18, -14, 14, 18, 31, 33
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

static int run_case(Z80EX_CONTEXT *cpu, Machine *m, const uint8_t *image,
                    unsigned source, uint8_t side, unsigned special_index,
                    unsigned special_state) {
    static const uint8_t occupancy[3] = {0, 1, 3};
    uint8_t expected[8];
    unsigned expected_count = 0, vector_index, steps;
    uint8_t enemy_piece = (uint8_t)((side ^ 2u) | 1u);
    uint8_t friendly_piece = (uint8_t)(side | 1u);
    Z80EX_WORD out_end;

    (void)image;
    for (unsigned i = 0; i < 256; ++i) {
        m->mem[BOARD_PAGE + i] = (i & 0x88u) ? enemy_piece : 0;
    }
    m->mem[BOARD_PAGE + source] = friendly_piece;

    {
        uint8_t target = (uint8_t)(source + knight_offsets[special_index]);
        if (special_state == 0)
            m->mem[BOARD_PAGE + target] = 0;
        else if (special_state == 1)
            m->mem[BOARD_PAGE + target] = friendly_piece;
        else
            m->mem[BOARD_PAGE + target] = enemy_piece;
    }

    for (vector_index = 0; vector_index < 8; ++vector_index) {
        uint8_t target = (uint8_t)(source + knight_offsets[vector_index]);
        uint8_t occupant;
        if (target & 0x88u)
            continue;
        occupant = m->mem[BOARD_PAGE + target];
        if (!occupant || ((occupant & 2u) != side))
            expected[expected_count++] = target;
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

    for (steps = 0; steps < 2000; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 2000) {
        fprintf(stderr, "timeout: source=%02x side=%u special=%u/%u\n",
                source, side, special_index, special_state);
        return 0;
    }

    out_end = z80ex_get_reg(cpu, regDE);
    if (out_end < OUTPUT_ADDRESS ||
        out_end - OUTPUT_ADDRESS != expected_count) {
        fprintf(stderr,
                "count mismatch: source=%02x side=%u special=%u/%u got=%u expected=%u\n",
                source, side, special_index, special_state,
                (unsigned)(out_end - OUTPUT_ADDRESS), expected_count);
        return 0;
    }
    if (memcmp(m->mem + OUTPUT_ADDRESS, expected, expected_count) != 0) {
        fprintf(stderr,
                "move list mismatch: source=%02x side=%u special=%u/%u\n",
                source, side, special_index, special_state);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[BINARY_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned rank, file, vector_index, state, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s knight-0x88.bin\n", argv[0]);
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
        if (ferror(f) || !feof(f) || length != sizeof(image)) {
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
            for (vector_index = 0; vector_index < 8; ++vector_index) {
                for (state = 0; state < 3; ++state) {
                    for (unsigned side = 0; side <= 2; side += 2) {
                        if (!run_case(cpu, &machine, image, source,
                                      (uint8_t)side, vector_index, state)) {
                            z80ex_destroy(cpu);
                            return 1;
                        }
                        ++tested;
                    }
                }
            }
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/3072 0x88 knight-generator cases (board edges, empty, friendly, enemy destinations)\n",
           tested);
    return tested == CASE_COUNT ? 0 : 1;
}
