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
#define OUTPUT_BYTES 128

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    size_t key_index;
    uint8_t pending_key;
    unsigned delay;
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu,Z80EX_WORD address,int m1,void *user){
    Machine *m=(Machine*)user;
    (void)cpu;(void)m1;
    if(address==LAST_K && m->delay){
        m->delay--;
        if(m->delay==0)m->mem[LAST_K]=m->pending_key;
    }
    return m->mem[address];
}
static void mem_write(Z80EX_CONTEXT *cpu,Z80EX_WORD address,Z80EX_BYTE value,void *user){
    Machine *m=(Machine*)user;
    (void)cpu;
    m->mem[address]=value;
    if(address==LAST_K && value==0 && m->keys && m->keys[m->key_index]){
        m->pending_key=(uint8_t)m->keys[m->key_index++];
        m->delay=3;
    }
}
static void initial_board(uint8_t *b){
    static const char back[]="RNBQKBNR";
    static const char pawns[]="PPPPPPPP";
    unsigned i;
    memset(b,'.',BOARD_BYTES);
    memcpy(b,back,8);
    memcpy(b+8,pawns,8);
    for(i=0;i<8;i++){
        b[48+i]=(uint8_t)(pawns[i]^0x20);
        b[56+i]=(uint8_t)(back[i]^0x20);
    }
}
int main(int argc,char **argv){
    static Machine m;
    Z80EX_CONTEXT *cpu;
    unsigned source,target,steps,total=0;
    uint8_t output[OUTPUT_BYTES],before[BOARD_BYTES],after[BOARD_BYTES];
    char keys[3];

    if(argc!=2){fprintf(stderr,"usage: %s text-loop-93.bin\n",argv[0]);return 2;}
    {
        FILE *f=fopen(argv[1],"rb");size_t len;
        if(!f){perror(argv[1]);return 2;}
        len=fread(m.mem+LOAD_ADDRESS,1,65536-LOAD_ADDRESS,f);
        if(ferror(f)||!feof(f)||!len){fprintf(stderr,"bad binary\n");return 2;}
        fclose(f);
    }
    cpu=z80ex_create(mem_read,&m,mem_write,&m,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80 init failed\n");return 2;}
    m.mem[RST16]=0xc9; /* Spectrum ROM PRINT-A stub */

    for(source=0;source<64;source++)for(target=0;target<64;target++){
        unsigned n=0;
        keys[0]=(char)(33+source);
        keys[1]=(char)(33+target);
        keys[2]='\0';

        memset(m.mem+BOARD_ADDRESS,0xcc,BOARD_BYTES); /* prove init is embedded */
        initial_board(before);
        memcpy(after,before,BOARD_BYTES);
        after[source]='.';
        after[target]=before[source];

        m.keys=keys;m.key_index=0;m.delay=0;m.mem[LAST_K]=0;
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffe);
        z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
        for(steps=0;steps<10000 && n<OUTPUT_BYTES;steps++){
            if(z80ex_get_reg(cpu,regPC)==RST16){
                output[n++]=(uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
                z80ex_step(cpu); /* ROM PRINT-A returns */
            }else{
                z80ex_step(cpu);
            }
        }
        if(n!=OUTPUT_BYTES||m.key_index!=2){
            fprintf(stderr,"incomplete %u->%u: output=%u keys=%zu steps=%u\n",
                    source,target,n,m.key_index,steps);
            z80ex_destroy(cpu);return 1;
        }
        if(memcmp(output,before,BOARD_BYTES)||memcmp(output+BOARD_BYTES,after,BOARD_BYTES)||
           memcmp(m.mem+BOARD_ADDRESS,after,BOARD_BYTES)){
            fprintf(stderr,"state/output mismatch for %u->%u\n",source,target);
            z80ex_destroy(cpu);return 1;
        }
        total++;
    }
    z80ex_destroy(cpu);
    printf("PASS: %u/4096 self-initializing 64-square transitions; 524,288 text bytes verified\n",total);
    return 0;
}
