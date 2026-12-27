#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 31872
#define RETURN_ADDRESS 0x6000
#define LIST_ADDRESS 0x9000
#define IMAGE_BYTES 22
#define MATCH_CASES (64u * 64u)
#define TOTAL_CASES (MATCH_CASES + (MATCH_CASES - 1u) + 1u)

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu,Z80EX_WORD address,
                           int m1_state,void *user_data){
    (void)cpu;(void)m1_state;
    return ((Machine*)user_data)->mem[address];
}
static void mem_write(Z80EX_CONTEXT *cpu,Z80EX_WORD address,
                      Z80EX_BYTE value,void *user_data){
    (void)cpu;((Machine*)user_data)->mem[address]=value;
}

static int run_case(Z80EX_CONTEXT *cpu,Machine *m,
                    uint8_t list_source,uint8_t list_target,
                    uint8_t query_source,uint8_t query_target,
                    int expected,unsigned id){
    unsigned steps;
    Z80EX_WORD af,hl;
    m->mem[LIST_ADDRESS]=list_source;
    m->mem[LIST_ADDRESS+1]=list_target;
    m->mem[LIST_ADDRESS+2]=0xff;
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
    z80ex_set_reg(cpu,regHL,LIST_ADDRESS);
    z80ex_set_reg(cpu,regDE,(Z80EX_WORD)((unsigned)query_source<<8)|query_target);
    for(steps=0;steps<100;++steps){
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS)break;
        z80ex_step(cpu);
    }
    if(steps==100){
        fprintf(stderr,"matcher timeout: case=%u\n",id);return 0;
    }
    af=z80ex_get_reg(cpu,regAF);
    hl=z80ex_get_reg(cpu,regHL);
    if(((af&1u)!=0)!=expected || hl!=(expected?LIST_ADDRESS+1:LIST_ADDRESS+2) ||
       z80ex_get_reg(cpu,regSP)!=0xfffe){
        fprintf(stderr,"matcher mismatch: case=%u expected=%d carry=%u HL=%04x\n",
                id,expected,(unsigned)(af&1u),hl);return 0;
    }
    return 1;
}

static int run_empty(Z80EX_CONTEXT *cpu,Machine *m){
    unsigned steps;
    Z80EX_WORD af;
    m->mem[LIST_ADDRESS]=0xff;
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);
    z80ex_set_reg(cpu,regHL,LIST_ADDRESS);
    z80ex_set_reg(cpu,regDE,0);
    for(steps=0;steps<100;++steps){
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS)break;
        z80ex_step(cpu);
    }
    af=z80ex_get_reg(cpu,regAF);
    return steps<100 && (af&1u)==0 &&
           z80ex_get_reg(cpu,regHL)==LIST_ADDRESS &&
           z80ex_get_reg(cpu,regSP)==0xfffe;
}

int main(int argc,char **argv){
    static Machine machine;
    uint8_t image[IMAGE_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned source,target,tested=0;
    if(argc!=2){
        fprintf(stderr,"usage: %s match-legal-pair-0x88.bin\n",argv[0]);return 2;
    }
    {
        FILE *f=fopen(argv[1],"rb");size_t got;
        if(!f){perror(argv[1]);return 2;}
        got=fread(image,1,sizeof(image),f);
        if(ferror(f)||fgetc(f) != EOF || got != sizeof(image)){
            fprintf(stderr,"expected exactly %u bytes, got %zu\n",IMAGE_BYTES,got);
            fclose(f);return 2;
        }
        fclose(f);
    }
    memcpy(machine.mem+LOAD_ADDRESS,image,sizeof(image));
    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80Ex initialization failed\n");return 2;}

    for(source=0;source<64;++source){
        for(target=0;target<64;++target){
            uint8_t s=(uint8_t)((source/8u)*16u+source%8u);
            uint8_t t=(uint8_t)((target/8u)*16u+target%8u);
            if(!run_case(cpu,&machine,s,t,s,t,1,tested++)){
                z80ex_destroy(cpu);return 1;
            }
        }
    }
    for(source=0;source<64;++source){
        for(target=0;target<64;++target){
            uint8_t s=(uint8_t)((source/8u)*16u+source%8u);
            uint8_t t=(uint8_t)((target/8u)*16u+target%8u);
            if(s==0 && t==0)continue;
            if(!run_case(cpu,&machine,0,0,s,t,0,tested++)){
                z80ex_destroy(cpu);return 1;
            }
        }
    }
    if(!run_empty(cpu,&machine)){
        fprintf(stderr,"empty list case failed\n");z80ex_destroy(cpu);return 1;
    }
    ++tested;
    z80ex_destroy(cpu);
    printf("PASS: %u/%u exact move-list matches, misses, and empty-list termination\n",
           tested,TOTAL_CASES);
    return tested==TOTAL_CASES?0:1;
}
