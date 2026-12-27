#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 30000
#define BOARD_ADDRESS 0x9000

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE rd(Z80EX_CONTEXT *cpu,Z80EX_WORD a,int m1,void *u){
    (void)cpu;(void)m1;return ((Machine*)u)->mem[a];
}
static void wr(Z80EX_CONTEXT *cpu,Z80EX_WORD a,Z80EX_BYTE v,void *u){
    (void)cpu;((Machine*)u)->mem[a]=v;
}
static void load(Machine *m,const char *path){
    FILE *f=fopen(path,"rb");size_t n;
    if(!f){perror(path);exit(2);}
    n=fread(m->mem+LOAD_ADDRESS,1,65536-LOAD_ADDRESS,f);
    if(ferror(f)||!feof(f)||!n){fprintf(stderr,"bad binary\n");exit(2);}
    fclose(f);
}
int main(int argc,char **argv){
    Machine m={{0}};
    Z80EX_CONTEXT *cpu;
    unsigned s,t,i,count=0;
    if(argc!=2){fprintf(stderr,"usage: %s apply-move.bin\n",argv[0]);return 2;}
    load(&m,argv[1]);
    cpu=z80ex_create(rd,&m,wr,&m,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80 init failed\n");return 2;}
    for(s=0;s<64;s++)for(t=0;t<64;t++){
        uint8_t before[64];
        for(i=0;i<64;i++)m.mem[BOARD_ADDRESS+i]=(uint8_t)(i+1);
        for(i=0;i<64;i++)before[i]=m.mem[BOARD_ADDRESS+i];
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffe);
        z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
        z80ex_set_reg(cpu,regDE,(s<<8)|t);
        for(i=0;i<100;i++){
            if(i&&z80ex_get_reg(cpu,regPC)==0)break;
            z80ex_step(cpu);
        }
        if(i==100){fprintf(stderr,"timeout s=%u t=%u\n",s,t);return 1;}
        for(i=0;i<64;i++){
            uint8_t expected = i==s ? (s==t?before[s]:0)
                              : i==t ? before[s] : before[i];
            if(m.mem[BOARD_ADDRESS+i]!=expected){
                fprintf(stderr,"bad move %u->%u at %u: got %u expected %u\n",
                        s,t,i,m.mem[BOARD_ADDRESS+i],expected);
                z80ex_destroy(cpu);return 1;
            }
        }
        count++;
    }
    z80ex_destroy(cpu);
    printf("PASS: %u/4096 board move applications\n",count);
    return 0;
}
