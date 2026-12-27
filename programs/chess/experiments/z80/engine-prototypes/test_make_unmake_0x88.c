#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define UNDO_OFFSET 12
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define BOARD_BYTES 256
#define IMAGE_BYTES 20
#define CASE_COUNT (64u * 64u)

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

static void make_test_board(uint8_t board[BOARD_BYTES]) {
    unsigned i, square = 0;
    memset(board, 0, BOARD_BYTES);
    for (i = 0; i < BOARD_BYTES; ++i) {
        if (i & 0x88u) {
            board[i] = 0xee;
        } else {
            board[i] = (uint8_t)(1u + (square * 37u) % 0x7eu);
            ++square;
        }
    }
}

static int step_to_return(Z80EX_CONTEXT *cpu, unsigned limit) {
    unsigned steps;
    for (steps = 0; steps < limit; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            return 1;
        z80ex_step(cpu);
    }
    return 0;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES], original[BOARD_BYTES], after[BOARD_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned source, target, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s make-unmake-0x88.bin\n", argv[0]);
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
    make_test_board(original);
    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    for (source = 0; source < 128; ++source) {
        if (source & 0x88u)
            continue;
        for (target = 0; target < 128; ++target) {
            uint8_t moving, captured, returned;
            Z80EX_WORD sp_value;

            if (target & 0x88u)
                continue;

            moving = original[source];
            captured = original[target];
            memcpy(machine.mem + BOARD_PAGE, original, BOARD_BYTES);
            machine.mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
            machine.mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

            z80ex_reset(cpu);
            z80ex_set_reg(cpu, regSP, 0xfffc);
            z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
            z80ex_set_reg(cpu, regB, (Z80EX_WORD)source);
            z80ex_set_reg(cpu, regC, (Z80EX_WORD)target);

            if (!step_to_return(cpu, 100)) {
                fprintf(stderr, "apply timeout: %02x -> %02x\n", source, target);
                z80ex_destroy(cpu);
                return 1;
            }
            returned = (uint8_t)(z80ex_get_reg(cpu, regAF) >> 8);
            if (returned != captured) {
                fprintf(stderr,
                        "capture mismatch: %02x -> %02x got=%02x expected=%02x\n",
                        source, target, returned, captured);
                z80ex_destroy(cpu);
                return 1;
            }

            memcpy(after, original, BOARD_BYTES);
            if (source != target) {
                after[source] = 0;
                after[target] = moving;
            }
            if (memcmp(machine.mem + BOARD_PAGE, after, BOARD_BYTES) != 0) {
                fprintf(stderr, "applied RAM mismatch: %02x -> %02x\n",
                        source, target);
                z80ex_destroy(cpu);
                return 1;
            }

            sp_value = z80ex_get_reg(cpu, regSP);
            if (sp_value != 0xfffe) {
                fprintf(stderr, "stack imbalance after apply: %04x -> %02x\n",
                        source, target);
                z80ex_destroy(cpu);
                return 1;
            }

            z80ex_reset(cpu);
            z80ex_set_reg(cpu, regSP, 0xfffc);
            z80ex_set_reg(cpu, regPC, LOAD_ADDRESS + UNDO_OFFSET);
            z80ex_set_reg(cpu, regB, (Z80EX_WORD)source);
            z80ex_set_reg(cpu, regC, (Z80EX_WORD)target);
            z80ex_set_reg(cpu, regAF, (Z80EX_WORD)((unsigned)captured << 8));

            if (!step_to_return(cpu, 100)) {
                fprintf(stderr, "undo timeout: %02x -> %02x\n", source, target);
                z80ex_destroy(cpu);
                return 1;
            }
            if (memcmp(machine.mem + BOARD_PAGE, original, BOARD_BYTES) != 0) {
                fprintf(stderr, "undo did not restore board: %02x -> %02x\n",
                        source, target);
                z80ex_destroy(cpu);
                return 1;
            }
            sp_value = z80ex_get_reg(cpu, regSP);
            if (sp_value != 0xfffe) {
                fprintf(stderr, "stack imbalance after undo: %04x -> %02x\n",
                        source, target);
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/%u 0x88 source/target pairs; capture byte returned and make/unmake restored the complete board and stack\n",
           tested, CASE_COUNT);
    return tested == CASE_COUNT ? 0 : 1;
}
