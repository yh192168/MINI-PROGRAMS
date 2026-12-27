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
#define BOARD_BYTES 72
#define OUTPUT_BYTES 72

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    unsigned key_index;
} Machine;

static Z80EX_BYTE rd(Z80EX_CONTEXT *cpu, Z80EX_WORD a, int m1, void *u) {
    (void)cpu; (void)m1;
    return ((Machine *)u)->mem[a];
}

static void wr(Z80EX_CONTEXT *cpu, Z80EX_WORD a, Z80EX_BYTE v, void *u) {
    Machine *m = (Machine *)u;
    (void)cpu;
    m->mem[a] = v;
    if (a == LAST_K && v == 0 && m->keys && m->keys[m->key_index]) {
        m->mem[LAST_K] = (uint8_t)m->keys[m->key_index++];
    }
}

static void make_initial_board(uint8_t board[BOARD_BYTES]) {
    static const char white_back[] = "RNBQKBNR";
    static const char black_back[] = "rnbqkbnr";
    static const char white_pawns[] = "PPPPPPPP";
    static const char black_pawns[] = "pppppppp";
    unsigned rank;
    memset(board, '.', BOARD_BYTES);
    for (rank = 0; rank < 8; ++rank)
        board[rank * 9 + 8] = 13;
    memcpy(board, white_back, 8);
    memcpy(board + 9, white_pawns, 8);
    memcpy(board + 54, black_pawns, 8);
    memcpy(board + 63, black_back, 8);
}

/* Exact ZX Spectrum ROM PR-STRING instruction sequence:
   LD A,B / OR C / DEC BC / RET Z / LD A,(DE) / INC DE / RST 16 / JR.
   DEC BC preserves flags, so OR tests zero before decrement:
   DE = first byte; BC = exact payload byte count. */
static void install_pr_string_stub(Machine *m) {
    static const uint8_t code[] = {
        0x78,       /* LD A,B */
        0xb1,       /* OR C */
        0x0b,       /* DEC BC */
        0xc8,       /* RET Z */
        0x1a,       /* LD A,(DE) */
        0x13,       /* INC DE */
        0xd7,       /* RST 16: print character in A */
        0x18, 0xf7  /* JR PR-STRING ($203C) */
    };
    memcpy(m->mem + ROM_PR_STRING, code, sizeof(code));
}

int main(int argc, char **argv) {
    Machine m = {{0}, NULL, 0};
    Z80EX_CONTEXT *cpu;
    uint8_t expected_before[BOARD_BYTES], expected_after[BOARD_BYTES];
    uint8_t output[2 * OUTPUT_BYTES];
    const char keys[] = "e2e4";
    unsigned n = 0, steps;

    if (argc != 2) {
        fprintf(stderr, "usage: %s text-loop-67.bin\n", argv[0]);
        return 2;
    }
    {
        FILE *f = fopen(argv[1], "rb");
        size_t len;
        if (!f) { perror(argv[1]); return 2; }
        len = fread(m.mem + LOAD_ADDRESS, 1, 65536 - LOAD_ADDRESS, f);
        if (ferror(f) || !feof(f) || !len) {
            fprintf(stderr, "bad binary\n");
            fclose(f);
            return 2;
        }
        fclose(f);
    }

    make_initial_board(expected_before);
    memcpy(m.mem + BOARD_ADDRESS, expected_before, BOARD_BYTES);
    memcpy(expected_after, expected_before, BOARD_BYTES);
    expected_after[13] = '.';
    expected_after[31] = 'P';

    m.keys = keys;
    m.key_index = 0;
    m.mem[LAST_K] = 0;
    m.mem[RST16] = 0xc9; /* output test hook: RET after host captures A */
    install_pr_string_stub(&m);
    cpu = z80ex_create(rd, &m, wr, &m, NULL, NULL, NULL, NULL, NULL, NULL);
    if (!cpu) {
        fprintf(stderr, "Z80 init failed\n");
        return 2;
    }
    z80ex_reset(cpu);
    z80ex_set_reg(cpu, regSP, 0xfffe);
    z80ex_set_reg(cpu, regPC, LOAD_ADDRESS);

    for (steps = 0; steps < 30000 && n < sizeof(output); ++steps) {
        if (z80ex_get_reg(cpu, regPC) == RST16) {
            output[n++] = (uint8_t)(z80ex_get_reg(cpu, regAF) >> 8);
            z80ex_step(cpu);
            continue;
        }
        z80ex_step(cpu);
    }

    if (n != sizeof(output) || m.key_index != 4) {
        fprintf(stderr, "incomplete run: output=%u/144 keys=%u steps=%u\n",
                n, m.key_index, steps);
        z80ex_destroy(cpu);
        return 1;
    }
    if (memcmp(output, expected_before, OUTPUT_BYTES) != 0) {
        fprintf(stderr, "initial PR-STRING output mismatch\n");
        z80ex_destroy(cpu);
        return 1;
    }
    if (memcmp(output + OUTPUT_BYTES, expected_after, OUTPUT_BYTES) != 0) {
        fprintf(stderr, "updated PR-STRING output mismatch\n");
        z80ex_destroy(cpu);
        return 1;
    }
    if (memcmp(m.mem + BOARD_ADDRESS, expected_after, BOARD_BYTES) != 0) {
        fprintf(stderr, "RAM board state mismatch after e2e4\n");
        z80ex_destroy(cpu);
        return 1;
    }

    z80ex_destroy(cpu);
    puts("PASS: PR-STRING stub emitted both 72-byte boards; e2e4 moved P from offset 13 to 31");
    return 0;
}
