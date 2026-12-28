#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define LAST_K 23560
#define BOARD_ADDRESS 0x9000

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
int main(int argc,char **argv){
    Machine m={{0},NULL,0};
    Z80EX_CONTEXT *cpu;
    unsigned s,t,i,count=0;
    if(argc!=2){fprintf(stderr,"usage: %s move-loop.bin\n",argv[0]);return 2;}
    {
        FILE *f=fopen(argv[1],"rb");size_t n;
        if(!f){perror(argv[1]);return 2;}
        n=fread(m.mem+LOAD_ADDRESS,1,65536-LOAD_ADDRESS,f);
        if(ferror(f)||!feof(f)||!n){fprintf(stderr,"bad binary\n");return 2;}
        fclose(f);
    }
    cpu=z80ex_create(rd,&m,wr,&m,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80 init failed\n");return 2;}

    for(s=0;s<64;s++)for(t=0;t<64;t++){
        uint8_t before[64];
        char keys[5]={
            (char)('a'+s%8),(char)('1'+s/8),
            (char)('a'+t%8),(char)('1'+t/8),0
        };
        for(i=0;i<64;i++){
            before[i]=(uint8_t)(i+1);
            m.mem[BOARD_ADDRESS+i]=before[i];
        }
        m.keys=keys;m.key_index=0;m.mem[LAST_K]=0;
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffe);
        z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
        for(i=0;i<200;i++){
            if(i && z80ex_get_reg(cpu,regPC)==LOAD_ADDRESS)break;
            z80ex_step(cpu);
        }
        if(i==200 || m.key_index!=4){
            fprintf(stderr,"input did not complete: %u->%u steps=%u keys=%u\n",
                    s,t,i,m.key_index);
            z80ex_destroy(cpu);return 1;
        }
        for(i=0;i<64;i++){
            uint8_t expected=i==s?(s==t?before[s]:0)
                         :i==t?before[s]:before[i];
            if(m.mem[BOARD_ADDRESS+i]!=expected){
                fprintf(stderr,"wrong board: %u->%u square %u got %u expected %u\n",
                        s,t,i,m.mem[BOARD_ADDRESS+i],expected);
                z80ex_destroy(cpu);return 1;
            }
        }
        count++;
    }
    z80ex_destroy(cpu);
    printf("PASS: %u/4096 interactive coordinate-to-board transitions\n",count);
    return 0;
}
