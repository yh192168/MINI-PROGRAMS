#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560

typedef struct {
    uint8_t memory[65536];
    const char *keys;
    size_t key_index;
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1_state, void *user_data) {
    Machine *m = (Machine *)user_data;
    (void)cpu;
    (void)m1_state;
    return m->memory[address];
}

static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user_data) {
    Machine *m = (Machine *)user_data;
    (void)cpu;
    m->memory[address] = value;
    if (address == LAST_K && value == 0 && m->keys &&
        m->keys[m->key_index] != '\0') {
        m->memory[LAST_K] = (uint8_t)m->keys[m->key_index++];
    }
}

static void load_binary(Machine *m, const char *path) {
    FILE *f = fopen(path, "rb");
    size_t n;
    if (!f) {
        perror(path);
        exit(2);
    }
    n = fread(m->memory + LOAD_ADDRESS, 1, sizeof(m->memory) - LOAD_ADDRESS, f);
    if (ferror(f) || !feof(f)) {
        fprintf(stderr, "binary too large or read error\n");
        fclose(f);
        exit(2);
    }
    if (n == 0) {
        fprintf(stderr, "empty binary\n");
        fclose(f);
        exit(2);
    }
    fclose(f);
}

static int run_one(Z80EX_CONTEXT *cpu, Machine *m, const char *keys,
                   unsigned expected_source, unsigned expected_target) {
    unsigned steps;
    Z80EX_WORD de;
    m->keys = keys;
    m->key_index = 0;
    m->memory[LAST_K] = 0;
    m->memory[0xfffe] = 0;
    m->memory[0xffff] = 0;
    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffe);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);

    for (steps = 0; steps < 1000; ++steps) {
        if (steps && z80ex_get_reg(cpu, regPC) == 0)
            break;
        z80ex_step(cpu);
    }
    if (steps == 1000 || m->key_index != 4) {
        fprintf(stderr, "did not finish input %s (steps=%u keys=%zu)\n",
                keys, steps, m->key_index);
        return 0;
    }
    de = z80ex_get_reg(cpu, regDE);
    if ((de >> 8) != expected_source || (de & 255) != expected_target) {
        fprintf(stderr, "%s: DE=%04x expected=%02x%02x\n",
                keys, de, expected_source, expected_target);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    Z80EX_CONTEXT *cpu;
    unsigned source, target;
    unsigned tests = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s uci-input.bin\n", argv[0]);
        return 2;
    }
    load_binary(&machine, argv[1]);
    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "z80ex_create failed\n");
        return 2;
    }

    for (source = 0; source < 64; ++source) {
        for (target = 0; target < 64; ++target) {
            char move[5];
            move[0] = (char)('a' + source % 8);
            move[1] = (char)('1' + source / 8);
            move[2] = (char)('a' + target % 8);
            move[3] = (char)('1' + target / 8);
            move[4] = '\0';
            if (!run_one(cpu, &machine, move, source, target)) {
                z80ex_destroy(cpu);
                return 1;
            }
            ++tests;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/4096 UCI coordinate pairs mapped correctly\n", tests);
    return 0;
}
