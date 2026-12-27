#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560
#define BOARD_ADDRESS 0x9000
#define FLAGS_ADDRESS 0x5c3b
#define FLAGS2_ADDRESS 0x5c6a
#define RST16 0x0010
#define BOARD_BYTES 72
#define OUTPUT_BYTES 144

typedef struct {
    uint8_t mem[65536];
    const char *keys;
    unsigned key_index;
    uint8_t pending_key;
    unsigned delay;
    int mode_error;
} Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu,Z80EX_WORD address,int m1,void *user){
    Machine *m=(Machine*)user;
    (void)cpu;(void)m1;
    if(address==LAST_K && m->delay){
        m->delay--;
        if(!m->delay)m->mem[LAST_K]=m->pending_key;
    }
    return m->mem[address];
}
static void mem_write(Z80EX_CONTEXT *cpu,Z80EX_WORD address,Z80EX_BYTE value,void *user){
    Machine *m=(Machine*)user;
    (void)cpu;
    m->mem[address]=value;
    if(address==LAST_K && value==0 && m->keys && m->keys[m->key_index]){
        if((m->mem[FLAGS_ADDRESS]&0x08)||(m->mem[FLAGS2_ADDRESS]&0x08))
            m->mode_error=1;
        m->pending_key=(uint8_t)m->keys[m->key_index++];
        m->delay=3;
    }
}
static int load_binary(Machine *m,const char *path){
    FILE *f=fopen(path,"rb");size_t n;
    if(!f){perror(path);return 0;}
    n=fread(m->mem+LOAD_ADDRESS,1,65536-LOAD_ADDRESS,f);
    if(ferror(f)||!feof(f)||!n){fprintf(stderr,"invalid binary\n");fclose(f);return 0;}
    fclose(f);return 1;
}
static void init_board(uint8_t *b){
    static const char wback[]="RNBQKBNR",bback[]="rnbqkbnr";
    static const char wpawns[]="PPPPPPPP",bpawns[]="pppppppp";
    unsigned i;
    memset(b,'.',BOARD_BYTES);
    memcpy(b,wback,8);memcpy(b+9,wpawns,8);
    memcpy(b+54,bpawns,8);memcpy(b+63,bback,8);
    for(i=0;i<8;i++)b[8+9*i]=13;
}
int main(int argc,char **argv){
    static Machine m;
    Z80EX_CONTEXT *cpu;
    unsigned source,target,steps,total=0;
    uint8_t output[OUTPUT_BYTES],before[BOARD_BYTES],after[BOARD_BYTES];
    char keys[3];

    if(argc!=2){fprintf(stderr,"usage: %s text-loop-48.bin\n",argv[0]);return 2;}
    if(!load_binary(&m,argv[1]))return 2;
    cpu=z80ex_create(mem_read,&m,mem_write,&m,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"z80ex_create failed\n");return 2;}
    m.mem[RST16]=0xc9; /* ROM PRINT-A stub: RET */

    for(source=0;source<64;source++)for(target=0;target<64;target++){
        unsigned from=(source/8)*9+source%8;
        unsigned to=(target/8)*9+target%8;
        unsigned n=0;
        keys[0]=(char)(33+from);
        keys[1]=(char)(33+to);
        keys[2]='\0';

        init_board(m.mem+BOARD_ADDRESS);
        memcpy(before,m.mem+BOARD_ADDRESS,BOARD_BYTES);
        memcpy(after,before,BOARD_BYTES);
        after[from]='.';
        after[to]=before[from];

        m.keys=keys;m.key_index=0;m.mem[LAST_K]=0;m.mode_error=0;
        m.mem[FLAGS_ADDRESS]=0x08;   /* enter test in K mode */
        m.mem[FLAGS2_ADDRESS]=0x08;  /* enter test with Caps Lock on */
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffe);
        z80ex_set_reg(cpu,regIY,0x5c3a);
        z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
        for(steps=0;steps<5000 && n<OUTPUT_BYTES;steps++){
            if(z80ex_get_reg(cpu,regPC)==RST16){
                output[n++]=(uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
                z80ex_step(cpu);
            }else{
                z80ex_step(cpu);
            }
        }
        if(n!=OUTPUT_BYTES || m.key_index!=2){
            fprintf(stderr,"input/display incomplete for %u->%u: out=%u keys=%u steps=%u\n",
                    source,target,n,m.key_index,steps);
            z80ex_destroy(cpu);return 1;
        }
        if(m.mode_error || (m.mem[FLAGS_ADDRESS]&0x08) || (m.mem[FLAGS2_ADDRESS]&0x08)){
            fprintf(stderr,"keyboard mode flags were not cleared for %u->%u\n",source,target);
            z80ex_destroy(cpu);return 1;
        }
        if(memcmp(output,before,BOARD_BYTES)!=0 ||
           memcmp(output+BOARD_BYTES,after,BOARD_BYTES)!=0 ||
           memcmp(m.mem+BOARD_ADDRESS,after,BOARD_BYTES)!=0){
            fprintf(stderr,"wrong transition for %u->%u\n",source,target);
            z80ex_destroy(cpu);return 1;
        }
        total++;
    }
    z80ex_destroy(cpu);
    printf("PASS: %u/4096 delayed-key moves; K mode and Caps Lock forced off; 144 outputs verified\n",total);
    return 0;
}
