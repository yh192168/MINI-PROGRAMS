#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560
#define BOARD_ADDRESS 0x9000
#define RST16 0x0010
#define BOARD_BYTES 64
#define DISPLAY_BYTES 72
#define OUTPUT_BYTES (DISPLAY_BYTES * 2)

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    size_t key_index;
    uint8_t pending_key;
    unsigned delay;
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1, void *user) {
    Machine *m = (Machine *)user;
    (void)cpu;
    (void)m1;
    if (address == LAST_K && m->delay) {
        m->delay--;
        if (m->delay == 0)
            m->mem[LAST_K] = m->pending_key;
    }
    return m->mem[address];
}

static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user) {
    Machine *m = (Machine *)user;
    (void)cpu;
    m->mem[address] = value;
    if (address == LAST_K && value == 0 && m->keys &&
        m->keys[m->key_index] != '\0') {
        m->pending_key = (uint8_t)m->keys[m->key_index++];
        m->delay = 3;
    }
}

static int load_binary(Machine *m, const char *path) {
    FILE *f = fopen(path, "rb");
    size_t n;
    if (!f) {
        perror(path);
        return 0;
    }
    n = fread(m->mem + LOAD_ADDRESS, 1,
              sizeof(m->mem) - LOAD_ADDRESS, f);
    if (ferror(f) || !feof(f) || n == 0) {
        fprintf(stderr, "invalid or oversized binary\n");
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

static void expected_initial_board(uint8_t board[BOARD_BYTES]) {
    static const char white_start[] = "RNBQKBNRPPPPPPPP";
    unsigned i;
    memset(board, '.', BOARD_BYTES);
    memcpy(board, white_start, 16);
    for (i = 0; i < 16; ++i)
        board[48 + i] = (uint8_t)((uint8_t)white_start[i] ^ 0x20);
}

static void render_expected(const uint8_t board[BOARD_BYTES],
                            uint8_t output[DISPLAY_BYTES]) {
    unsigned i;
    for (i = 0; i < BOARD_BYTES; ++i) {
        output[i + i / 8] = board[i];
        if ((i & 7) == 7)
            output[i + i / 8 + 1] = 13;
    }
}

int main(int argc, char **argv) {
    static Machine machine;
    Z80EX_CONTEXT *cpu;
    unsigned source, target, steps, tested = 0;
    uint8_t captured[OUTPUT_BYTES];
    uint8_t before[BOARD_BYTES], after[BOARD_BYTES];
    uint8_t expected_first[DISPLAY_BYTES], expected_second[DISPLAY_BYTES];
    char keys[3];

    if (argc != 2) {
        fprintf(stderr, "usage: %s text-loop-100.bin\n", argv[0]);
        return 2;
    }
    if (!load_binary(&machine, argv[1]))
        return 2;

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                      NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "z80ex_create failed\n");
        return 2;
    }

    /* Spectrum PRINT-A entry: record A in the harness, then execute RET. */
    machine.mem[RST16] = 0xc9;

    for (source = 0; source < 64; ++source) {
        for (target = 0; target < 64; ++target) {
            unsigned output_count = 0;

            keys[0] = (char)(33 + source);
            keys[1] = (char)(33 + target);
            keys[2] = '\0';

            /* Poison RAM to prove the program creates the starting position. */
            memset(machine.mem + BOARD_ADDRESS, 0xcc, BOARD_BYTES);
            expected_initial_board(before);
            memcpy(after, before, BOARD_BYTES);
            after[source] = '.';
            after[target] = before[source];
            render_expected(before, expected_first);
            render_expected(after, expected_second);

            machine.keys = keys;
            machine.key_index = 0;
            machine.pending_key = 0;
            machine.delay = 0;
            machine.mem[LAST_K] = 0;

            z80ex_reset(cpu);
            z80ex_set_reg(cpu, regSP, 0xfffe);
            z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);

            for (steps = 0; steps < 12000 &&
                 output_count < OUTPUT_BYTES; ++steps) {
                if (z80ex_get_reg(cpu, regPC) == RST16) {
                    captured[output_count++] =
                        (uint8_t)(z80ex_get_reg(cpu, regAF) >> 8);
                    z80ex_step(cpu); /* execute the mocked PRINT-A RET */
                } else {
                    z80ex_step(cpu);
                }
            }

            if (output_count != OUTPUT_BYTES || machine.key_index != 2) {
                fprintf(stderr,
                        "incomplete %u->%u: output=%u keys=%zu steps=%u\n",
                        source, target, output_count, machine.key_index, steps);
                z80ex_destroy(cpu);
                return 1;
            }
            if (memcmp(captured, expected_first, DISPLAY_BYTES) != 0 ||
                memcmp(captured + DISPLAY_BYTES, expected_second,
                       DISPLAY_BYTES) != 0 ||
                memcmp(machine.mem + BOARD_ADDRESS, after, BOARD_BYTES) != 0) {
                fprintf(stderr, "state/output mismatch for %u->%u\n",
                        source, target);
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/4096 self-initializing board moves; "
           "589824 display bytes verified\n", tested);
    return 0;
}
