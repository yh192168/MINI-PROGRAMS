#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560
#define BOARD_ADDRESS 0x9000
#define RST16 0x0010
#define OUTPUTS_PER_BOARD 72

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    unsigned key_index;
} Machine;

static Z80EX_BYTE rd(Z80EX_CONTEXT *cpu,Z80EX_WORD a,int m1,void *u){
    (void)cpu;(void)m1;return ((Machine*)u)->mem[a];
}
static void wr(Z80EX_CONTEXT *cpu,Z80EX_WORD a,Z80EX_BYTE v,void *u){
    Machine *m=(Machine*)u;
    (void)cpu;
    m->mem[a]=v;
    if(a==LAST_K && v==0 && m->keys && m->keys[m->key_index]){
        m->mem[LAST_K]=(uint8_t)m->keys[m->key_index++];
    }
}
static void expected_board(const uint8_t board[64],uint8_t out[72]){
    unsigned i,p=0;
    for(i=0;i<64;i++){
        out[p++]=board[i]?board[i]:'.';
        if((i&7)==7)out[p++]=13;
    }
}
int main(int argc,char **argv){
    Machine m={{0},NULL,0};
    Z80EX_CONTEXT *cpu;
    uint8_t output[2*OUTPUTS_PER_BOARD],before[64],after[64],exp1[72],exp2[72];
    static const char white_back[]="RNBQKBNR";
    static const char black_back[]="rnbqkbnr";
    static const char white_pawns[]="PPPPPPPP";
    static const char black_pawns[]="pppppppp";
    const char keys[]="e2e4";
    unsigned n=0,steps;

    if(argc!=2){fprintf(stderr,"usage: %s text-loop.bin\n",argv[0]);return 2;}
    {
        FILE *f=fopen(argv[1],"rb");size_t len;
        if(!f){perror(argv[1]);return 2;}
        len=fread(m.mem+LOAD_ADDRESS,1,65536-LOAD_ADDRESS,f);
        if(ferror(f)||!feof(f)||!len){fprintf(stderr,"bad binary\n");return 2;}
        fclose(f);
    }
    cpu=z80ex_create(rd,&m,wr,&m,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80 init failed\n");return 2;}

    memset(m.mem+BOARD_ADDRESS,'.',64);
    memcpy(m.mem+BOARD_ADDRESS,white_back,8);
    memcpy(m.mem+BOARD_ADDRESS+8,white_pawns,8);
    memcpy(m.mem+BOARD_ADDRESS+48,black_pawns,8);
    memcpy(m.mem+BOARD_ADDRESS+56,black_back,8);
    memcpy(before,m.mem+BOARD_ADDRESS,64);
    expected_board(before,exp1);
    memcpy(after,before,64);
    after[12]='.';
    after[28]='P';
    expected_board(after,exp2);

    m.keys=keys;m.key_index=0;m.mem[LAST_K]=0;
    m.mem[RST16]=0xc9; /* ROM print-A stub: RET */
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffe);
    z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);

    for(steps=0;steps<20000 && n<sizeof(output);steps++){
        if(z80ex_get_reg(cpu,regPC)==RST16){
            output[n++]=(uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
            z80ex_step(cpu); /* execute stub RET */
            continue;
        }
        z80ex_step(cpu);
    }
    if(n!=sizeof(output) || m.key_index!=4){
        fprintf(stderr,"incomplete run: output=%u/144 keys=%u steps=%u\n",n,m.key_index,steps);
        z80ex_destroy(cpu);return 1;
    }
    if(memcmp(output,exp1,72)!=0){
        fprintf(stderr,"initial ASCII board output mismatch\n");
        z80ex_destroy(cpu);return 1;
    }
    if(memcmp(output+72,exp2,72)!=0){
        fprintf(stderr,"updated ASCII board output mismatch\n");
        z80ex_destroy(cpu);return 1;
    }
    if(memcmp(m.mem+BOARD_ADDRESS,after,64)!=0){
        fprintf(stderr,"RAM board state mismatch after e2e4\n");
        z80ex_destroy(cpu);return 1;
    }
    z80ex_destroy(cpu);
    printf("PASS: text board displayed twice; e2e4 updated the 64-byte board; 144 ROM character calls verified\n");
    return 0;
}
