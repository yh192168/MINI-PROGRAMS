#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 32000
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define BOARD_BYTES 256
#define IMAGE_BYTES 75
#define PATTERN_COUNT 16

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu,Z80EX_WORD address,
                           int m1_state,void *user_data) {
    (void)cpu;(void)m1_state;
    return ((Machine *)user_data)->mem[address];
}
static void mem_write(Z80EX_CONTEXT *cpu,Z80EX_WORD address,
                      Z80EX_BYTE value,void *user_data) {
    (void)cpu;
    ((Machine *)user_data)->mem[address]=value;
}

static void expected_board(uint8_t board[BOARD_BYTES]) {
    static const uint8_t black_back[8]=
        {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};
    static const uint8_t white_back[8]=
        {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
    unsigned file;
    memset(board,0,BOARD_BYTES);
    for(file=0;file<8;++file) {
        board[file]=white_back[file];
        board[0x10u+file]=0x05;
        board[0x60u+file]=0x07;
        board[0x70u+file]=black_back[file];
    }
}

int main(int argc,char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES],expected[BOARD_BYTES];
    static const uint8_t patterns[PATTERN_COUNT]={
        0x00,0xff,0xa5,0x5a,0x81,0x18,0x7f,0x80,
        0x55,0xaa,0x33,0xcc,0x96,0x69,0x0f,0xf0
    };
    Z80EX_CONTEXT *cpu;
    unsigned test,steps;

    if(argc!=2) {
        fprintf(stderr,"usage: %s init-position-0x88.bin\n",argv[0]);
        return 2;
    }
    {
        FILE *f=fopen(argv[1],"rb");
        size_t got;
        if(!f){perror(argv[1]);return 2;}
        got=fread(image,1,sizeof(image),f);
        if(ferror(f)||fgetc(f) != EOF || got != sizeof(image)) {
            fprintf(stderr,"expected exactly %u bytes, got %zu\n",
                    IMAGE_BYTES,got);
            fclose(f);return 2;
        }
        fclose(f);
    }
    memcpy(machine.mem+LOAD_ADDRESS,image,sizeof(image));
    expected_board(expected);

    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,
                     NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80Ex initialization failed\n");return 2;}

    for(test=0;test<PATTERN_COUNT;++test) {
        memset(machine.mem+BOARD_PAGE,patterns[test],BOARD_BYTES);
        machine.mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
        machine.mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffc);
        z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);

        for(steps=0;steps<5000;++steps) {
            if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS)break;
            z80ex_step(cpu);
        }
        if(steps==5000) {
            fprintf(stderr,"initializer timeout pattern=%02x\n",patterns[test]);
            z80ex_destroy(cpu);return 1;
        }
        if(memcmp(machine.mem+BOARD_PAGE,expected,BOARD_BYTES)!=0) {
            unsigned i;
            for(i=0;i<BOARD_BYTES;++i) {
                if(machine.mem[BOARD_PAGE+i]!=expected[i]) {
                    fprintf(stderr,
                        "board mismatch pattern=%02x offset=%02x got=%02x expected=%02x\n",
                        patterns[test],i,machine.mem[BOARD_PAGE+i],expected[i]);
                    break;
                }
            }
            z80ex_destroy(cpu);return 1;
        }
        if(z80ex_get_reg(cpu,regSP)!=0xfffe) {
            fprintf(stderr,"stack imbalance on pattern=%02x\n",patterns[test]);
            z80ex_destroy(cpu);return 1;
        }
    }

    z80ex_destroy(cpu);
    printf("PASS: %u poisoned-RAM patterns initialized to the exact standard 0x88 starting position\n",
           PATTERN_COUNT);
    return 0;
}
