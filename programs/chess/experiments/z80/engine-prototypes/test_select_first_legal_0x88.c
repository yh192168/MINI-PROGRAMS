#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 31744
#define RETURN_ADDRESS 0x6000
#define LIST_ADDRESS 0x9000
#define IMAGE_BYTES 8
#define CASE_COUNT (64u * 64u + 1u)

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1_state, void *user_data) {
    (void)cpu; (void)m1_state;
    return ((Machine *)user_data)->mem[address];
}
static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user_data) {
    (void)cpu;
    ((Machine *)user_data)->mem[address] = value;
}

static int run_case(Z80EX_CONTEXT *cpu, Machine *m,
                    uint8_t source, uint8_t target, unsigned id) {
    unsigned steps;
    Z80EX_WORD af, hl;
    m->mem[LIST_ADDRESS] = source;
    m->mem[LIST_ADDRESS + 1] = target;
    m->mem[LIST_ADDRESS + 2] = 0xff;
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
    z80ex_set_reg(cpu, regHL, LIST_ADDRESS);

    for (steps = 0; steps < 50; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    if (steps == 50) {
        fprintf(stderr, "selector timeout: case=%u\n", id);
        return 0;
    }

    af = z80ex_get_reg(cpu, regAF);
    hl = z80ex_get_reg(cpu, regHL);
    if (((af >> 8) & 0xffu) == 0xffu ||
        ((af & 0x40u) != 0) ||
        z80ex_get_reg(cpu, regB) != source ||
        z80ex_get_reg(cpu, regC) != target ||
        hl != LIST_ADDRESS + 1 ||
        z80ex_get_reg(cpu, regSP) != 0xfffe) {
        fprintf(stderr, "selector mismatch: case=%u\n", id);
        return 0;
    }
    return 1;
}

static int run_empty(Z80EX_CONTEXT *cpu, Machine *m) {
    unsigned steps;
    Z80EX_WORD af;
    m->mem[LIST_ADDRESS] = 0xff;
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);
    z80ex_set_reg(cpu, regHL, LIST_ADDRESS);
    for (steps = 0; steps < 50; ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RETURN_ADDRESS)
            break;
        z80ex_step(cpu);
    }
    af = z80ex_get_reg(cpu, regAF);
    return steps < 50 && (af & 0x40u) != 0 &&
           z80ex_get_reg(cpu, regHL) == LIST_ADDRESS &&
           z80ex_get_reg(cpu, regSP) == 0xfffe;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned source, target, tested = 0;
    if (argc != 2) {
        fprintf(stderr, "usage: %s select-first-legal-0x88.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        size_t got;
        if (!f) { perror(argv[1]); return 2; }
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
    if (!cpu) { fprintf(stderr, "Z80Ex init failed\n"); return 2; }

    for (source = 0; source < 64; ++source) {
        for (target = 0; target < 64; ++target) {
            uint8_t s = (uint8_t)((source / 8u) * 16u + source % 8u);
            uint8_t t = (uint8_t)((target / 8u) * 16u + target % 8u);
            if (!run_case(cpu, &machine, s, t, tested++)) {
                z80ex_destroy(cpu);
                return 1;
            }
        }
    }
    if (!run_empty(cpu, &machine)) {
        fprintf(stderr, "empty-list detection failed\n");
        z80ex_destroy(cpu);
        return 1;
    }
    ++tested;
    z80ex_destroy(cpu);
    printf("PASS: %u/%u first-move selections, including empty list and flags/HL/stack\n",
           tested, CASE_COUNT);
    return tested == CASE_COUNT ? 0 : 1;
}
