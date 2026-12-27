#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define WHITE_ENTRY LOAD_ADDRESS
#define BLACK_ENTRY (LOAD_ADDRESS + 5)
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define OUTPUT_ADDRESS 0x9400
#define BINARY_BYTES 0 /* updated from the assembled image size */
#define CASE_COUNT (64u * 2u * 3u * 3u)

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
                    unsigned source, uint8_t side,
                    unsigned special_kind, unsigned special_state) {
    uint8_t expected[3];
    unsigned expected_count = 0;
    int forward = side == 0 ? 16 : -16;
    int adjust = special_kind == 0 ? 0 : (special_kind == 1 ? -1 : 1);
    uint8_t special = (uint8_t)((int)source + forward + adjust);
    uint8_t friendly = (uint8_t)(side | 1u);
    uint8_t enemy = (uint8_t)((side ^ 2u) | 1u);
    Z80EX_WORD out_end;

    (void)image;
    for (unsigned i = 0; i < 256; ++i)
        m->mem[BOARD_PAGE + i] = (i & 0x88u) ? enemy : 0;
    m->mem[BOARD_PAGE + source] = friendly;
    if (special_state == 0)
        m->mem[BOARD_PAGE + special] = 0;
    else if (special_state == 1)
        m->mem[BOARD_PAGE + special] = friendly;
    else
        m->mem[BOARD_PAGE + special] = enemy;

    {
        uint8_t target = (uint8_t)((int)source + forward);
        if (!(target & 0x88u) && m->mem[BOARD_PAGE + target] == 0)
            expected[expected_count++] = target;
    }
    {
        uint8_t target = (uint8_t)((int)source + forward - 1);
        if (!(target & 0x88u) && m->mem[BOARD_PAGE + target] &&
            ((m->mem[BOARD_PAGE + target] & 2u) != side))
            expected[expected_count++] = target;
    }
    {
        uint8_t target = (uint8_t)((int)source + forward + 1);
        if (!(target & 0x88u) && m->mem[BOARD_PAGE + target] &&
            ((m->mem[BOARD_PAGE + target] & 2u) != side))
            expected[expected_count++] = target;
    }

    memset(m->mem + OUTPUT_ADDRESS, 0xcc, 16);
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, side == 0 ? WHITE_ENTRY : BLACK_ENTRY);
    z80ex_set_reg(cpu, regB, (Z80EX_WORD)source);
    z80ex_set_reg(cpu, regIX, (Z80EX_WORD)((unsigned)side << 8));
    z80ex_set_reg(cpu, regDE, OUTPUT_ADDRESS);

    {
        unsigned steps;
        for (steps = 0; steps < 1500; ++steps) {
            if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
                break;
            z80ex_step(cpu);
        }
        if (steps == 1500) {
            fprintf(stderr, "timeout: source=%02x side=%u kind=%u state=%u\n",
                    source, side, special_kind, special_state);
            return 0;
        }
    }

    out_end = z80ex_get_reg(cpu, regDE);
    if (out_end < OUTPUT_ADDRESS ||
        out_end - OUTPUT_ADDRESS != expected_count) {
        fprintf(stderr,
                "count mismatch: src=%02x side=%u kind=%u state=%u got=%u expected=%u\n",
                source, side, special_kind, special_state,
                (unsigned)(out_end - OUTPUT_ADDRESS), expected_count);
        return 0;
    }
    if (memcmp(m->mem + OUTPUT_ADDRESS, expected, expected_count) != 0) {
        fprintf(stderr,
                "pawn destinations mismatch: src=%02x side=%u kind=%u state=%u\n",
                source, side, special_kind, special_state);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t *image;
    Z80EX_CONTEXT *cpu;
    unsigned rank, file, side, kind, state, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s pawn-moves-0x88.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        long length;
        if (!f) {
            perror(argv[1]);
            return 2;
        }
        if (fseek(f, 0, SEEK_END) != 0 || (length = ftell(f)) < 0 ||
            fseek(f, 0, SEEK_SET) != 0 || length > 65536 - LOAD_ADDRESS) {
            fprintf(stderr, "cannot size input image\n");
            fclose(f);
            return 2;
        }
        image = (uint8_t *)malloc((size_t)length);
        if (!image) {
            fprintf(stderr, "out of memory\n");
            fclose(f);
            return 2;
        }
        if (fread(image, 1, (size_t)length, f) != (size_t)length ||
            fgetc(f) != EOF) {
            fprintf(stderr, "failed to read image\n");
            free(image);
            fclose(f);
            return 2;
        }
        fclose(f);
        memcpy(machine.mem + LOAD_ADDRESS, image, (size_t)length);
    }

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        free(image);
        return 2;
    }

    for (rank = 0; rank < 8; ++rank) {
        for (file = 0; file < 8; ++file) {
            unsigned source = rank * 16u + file;
            for (side = 0; side <= 2; side += 2) {
                for (kind = 0; kind < 3; ++kind) {
                    for (state = 0; state < 3; ++state) {
                        if (!run_case(cpu, &machine, image, source,
                                      (uint8_t)side, kind, state)) {
                            z80ex_destroy(cpu);
                            free(image);
                            return 1;
                        }
                        ++tested;
                    }
                }
            }
        }
    }

    z80ex_destroy(cpu);
    free(image);
    printf("PASS: %u/%u 0x88 pawn cases (white/black direction, forward-empty, enemy diagonals, friendly blockers and edges)\n",
           tested, CASE_COUNT);
    return tested == CASE_COUNT ? 0 : 1;
}
