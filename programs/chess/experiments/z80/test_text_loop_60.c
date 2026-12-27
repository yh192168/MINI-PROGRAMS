#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560
#define BOARD_ADDRESS 0x9000
#define RST16 0x0010
#define ROM_PR_STRING 0x203c
#define BOARD_BYTES 128
#define DISPLAY_BYTES 128
#define PAIR_COUNT (64u * 64u)

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    unsigned key_index;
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
    if (address == LAST_K && value == 0 && m->keys &&
        m->keys[m->key_index] != '\0') {
        m->mem[LAST_K] = (uint8_t)m->keys[m->key_index++];
    }
}

static void make_board(uint8_t board[BOARD_BYTES]) {
    unsigned rank, file;
    memset(board, ' ', BOARD_BYTES);
    for (rank = 0; rank < 8; ++rank) {
        for (file = 0; file < 8; ++file)
            board[rank * 16 + file] = (uint8_t)('!' + rank * 8 + file);
        board[rank * 16 + 15] = 13;
    }
}

static void expected_move(uint8_t board[BOARD_BYTES], const char move[5]) {
    unsigned source = (unsigned)(move[1] - '1') * 16u +
                      (unsigned)(move[0] - 'a');
    unsigned target = (unsigned)(move[3] - '1') * 16u +
                      (unsigned)(move[2] - 'a');
    uint8_t piece = board[source];
    board[source] = '.';
    board[target] = piece;
}

static void install_pr_string_stub(Machine *m) {
    /* ZX Spectrum PR-STRING: LD A,B / OR C / DEC BC / RET Z /
       LD A,(DE) / INC DE / RST 16 / JR $203C.
       DEC BC preserves flags; BC is exactly the payload byte count. */
    static const uint8_t code[] = {
        0x78, 0xb1, 0x0b, 0xc8, 0x1a, 0x13, 0xd7, 0x18, 0xf7
    };
    memcpy(m->mem + ROM_PR_STRING, code, sizeof(code));
    m->mem[RST16] = 0xc9; /* test hook: host captures A, then RET */
}

int main(int argc, char **argv) {
    static Machine machine;
    Z80EX_CONTEXT *cpu;
    uint8_t initial[BOARD_BYTES], expected[BOARD_BYTES];
    uint8_t output[2 * DISPLAY_BYTES];
    unsigned source, target, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s text-loop-60.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        size_t length;
        if (!f) {
            perror(argv[1]);
            return 2;
        }
        length = fread(machine.mem + LOAD_ADDRESS, 1,
                       sizeof(machine.mem) - LOAD_ADDRESS, f);
        if (ferror(f) || !feof(f) || length != 60) {
            fprintf(stderr, "expected exactly 60 bytes, got %zu\n", length);
            fclose(f);
            return 2;
        }
        fclose(f);
    }

    install_pr_string_stub(&machine);
    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    make_board(initial);
    for (source = 0; source < 64; ++source) {
        for (target = 0; target < 64; ++target) {
            char move[5];
            unsigned output_count = 0, steps;

            move[0] = (char)('a' + source % 8);
            move[1] = (char)('1' + source / 8);
            move[2] = (char)('a' + target % 8);
            move[3] = (char)('1' + target / 8);
            move[4] = '\0';

            memcpy(machine.mem + BOARD_ADDRESS, initial, BOARD_BYTES);
            machine.keys = move;
            machine.key_index = 0;
            machine.mem[LAST_K] = 0;
            memset(output, 0, sizeof(output));

            make_board(expected);
            expected_move(expected, move);
            z80ex_reset(cpu);
            z80ex_set_reg(cpu, regSP, 0xfffe);
            z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);

            for (steps = 0; steps < 12000 &&
                 output_count < sizeof(output); ++steps) {
                if (z80ex_get_reg(cpu, regPC) == RST16) {
                    output[output_count++] =
                        (uint8_t)(z80ex_get_reg(cpu, regAF) >> 8);
                    z80ex_step(cpu); /* execute the RET test hook */
                } else {
                    z80ex_step(cpu);
                }
            }

            if (output_count != sizeof(output) || machine.key_index != 4) {
                fprintf(stderr,
                        "incomplete %s: output=%u/256 keys=%u steps=%u\n",
                        move, output_count, machine.key_index, steps);
                z80ex_destroy(cpu);
                return 1;
            }
            if (memcmp(output, initial, DISPLAY_BYTES) != 0 ||
                memcmp(output + DISPLAY_BYTES, expected,
                       DISPLAY_BYTES) != 0) {
                fprintf(stderr, "display mismatch for %s\n", move);
                z80ex_destroy(cpu);
                return 1;
            }
            if (memcmp(machine.mem + BOARD_ADDRESS, expected,
                       BOARD_BYTES) != 0) {
                fprintf(stderr, "RAM board mismatch for %s\n", move);
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/4096 coordinate pairs; both 128-byte displays and RAM verified\n",
           tested);
    return tested == PAIR_COUNT ? 0 : 1;
}
