#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 31808
#define KEY_INPUT 0x10a8
#define RST16 0x0010
#define POINTER_ADDRESS 0x5c10
#define INPUT_ADDRESS 0x5c20
#define RETURN_ADDRESS 0x6000
#define IMAGE_BYTES 44
#define CASE_COUNT (64u * 64u)

typedef struct {
    uint8_t mem[65536];
    uint8_t echoed[4];
    unsigned echo_count;
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1_state, void *user_data) {
    (void)cpu;
    (void)m1_state;
    return ((Machine *)user_data)->mem[address];
}

static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user_data) {
    (void)cpu;
    ((Machine *)user_data)->mem[address] = value;
}

static int run_case(Z80EX_CONTEXT *cpu, Machine *m,
                    unsigned source, unsigned target, unsigned case_id) {
    static const uint8_t key_rom[] = {
        0x2a, 0x10, 0x5c, /* LD HL,(5C10) */
        0x7e,             /* LD A,(HL) */
        0x23,             /* INC HL */
        0x22, 0x10, 0x5c, /* LD (5C10),HL */
        0x37,             /* SCF */
        0xc9              /* RET */
    };
    char keys[5];
    unsigned steps;
    Z80EX_WORD de;
    uint8_t expected_source, expected_target;

    keys[0] = (char)('a' + source % 8u);
    keys[1] = (char)('1' + source / 8u);
    keys[2] = (char)('a' + target % 8u);
    keys[3] = (char)('1' + target / 8u);
    keys[4] = '\0';
    expected_source = (uint8_t)((source / 8u) * 16u + source % 8u);
    expected_target = (uint8_t)((target / 8u) * 16u + target % 8u);

    memcpy(m->mem + KEY_INPUT, key_rom, sizeof(key_rom));
    m->mem[RST16] = 0xc9; /* RST 16 echo stub: return to the caller. */
    m->mem[POINTER_ADDRESS] = (uint8_t)(INPUT_ADDRESS & 0xffu);
    m->mem[POINTER_ADDRESS + 1] = (uint8_t)(INPUT_ADDRESS >> 8);
    memcpy(m->mem + INPUT_ADDRESS, keys, 4);
    memset(m->echoed, 0, sizeof(m->echoed));
    m->echo_count = 0;
    m->mem[0xfffc] = (uint8_t)(RETURN_ADDRESS & 0xffu);
    m->mem[0xfffd] = (uint8_t)(RETURN_ADDRESS >> 8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffc);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);

    for (steps = 0; steps < 1000; ++steps) {
        Z80EX_WORD pc = z80ex_get_reg(cpu, regPC);
        if (pc == RETURN_ADDRESS)
            break;
        if (pc == RST16 && m->echo_count < sizeof(m->echoed))
            m->echoed[m->echo_count++] =
                (uint8_t)(z80ex_get_reg(cpu, regAF) >> 8);
        z80ex_step(cpu);
    }
    if (steps == 1000) {
        fprintf(stderr, "input timeout: case=%u keys=%s\n", case_id, keys);
        return 0;
    }

    de = z80ex_get_reg(cpu, regDE);
    if ((de >> 8) != expected_source || (de & 0xffu) != expected_target ||
        m->echo_count != 4 || memcmp(m->echoed, keys, 4) != 0 ||
        m->mem[POINTER_ADDRESS] != (uint8_t)((INPUT_ADDRESS + 4) & 0xffu) ||
        m->mem[POINTER_ADDRESS + 1] != (uint8_t)((INPUT_ADDRESS + 4) >> 8) ||
        z80ex_get_reg(cpu, regSP) != 0xfffe) {
        fprintf(stderr,
                "input mismatch: case=%u keys=%s DE=%04x echo=%u pointer=%04x\n",
                case_id, keys, de, m->echo_count,
                (unsigned)m->mem[POINTER_ADDRESS] |
                ((unsigned)m->mem[POINTER_ADDRESS + 1] << 8));
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned source, target, tested = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s uci-input-0x88.bin\n", argv[0]);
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

    cpu = z80ex_create(mem_read, &machine, mem_write, &machine,
                       NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80Ex initialization failed\n");
        return 2;
    }

    for (source = 0; source < 64; ++source) {
        for (target = 0; target < 64; ++target) {
            if (!run_case(cpu, &machine, source, target, tested)) {
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u/4096 coordinate inputs converted to 0x88 and echoed via Spectrum ROM stubs\n",
           tested);
    return tested == CASE_COUNT ? 0 : 1;
}
