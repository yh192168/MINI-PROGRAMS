#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define LOAD_ADDRESS 32128
#define RST16 0x0010
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define BOARD_BYTES 256
#define IMAGE_BYTES 81
#define DISPLAY_BYTES 72
#define POSITION_COUNT 17

static const uint8_t piece_codes[12]={
    0x05,0x11,0x19,0x29,0x39,0x41,
    0x07,0x13,0x1b,0x2b,0x3b,0x43
};
static const uint8_t piece_chars[12]={
    'P','N','B','R','Q','K','p','n','b','r','q','k'
};

typedef struct {
    uint8_t mem[65536];
    uint8_t output[DISPLAY_BYTES+8];
    unsigned output_count;
} Machine;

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

static void make_start(uint8_t board[BOARD_BYTES]) {
    static const uint8_t white_back[8]=
        {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
    static const uint8_t black_back[8]=
        {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};
    unsigned f;
    memset(board,0,BOARD_BYTES);
    for(f=0;f<8;++f) {
        board[f]=black_back[f];
        board[0x10u+f]=0x07;
        board[0x60u+f]=0x05;
        board[0x70u+f]=white_back[f];
    }
}

static void make_pattern(uint8_t board[BOARD_BYTES],unsigned pattern) {
    unsigned rank,file;
    memset(board,0xa5,BOARD_BYTES); /* Poison 0x88 offboard cells. */
    for(rank=0;rank<8;++rank) {
        for(file=0;file<8;++file) {
            unsigned square=rank*16u+file;
            unsigned index=(rank*13u+file*7u+pattern*5u)%13u;
            board[square]=index==12u?0:piece_codes[index];
        }
    }
}

static uint8_t board_char(uint8_t piece) {
    unsigned i;
    if(piece==0)return '.';
    for(i=0;i<12;++i)
        if(piece_codes[i]==piece)return piece_chars[i];
    return '?';
}

static void make_expected(const uint8_t board[BOARD_BYTES],
                          uint8_t output[DISPLAY_BYTES]) {
    unsigned rank,file,k=0;
    for(rank=8;rank>0;--rank) {
        for(file=0;file<8;++file)
            output[k++]=board_char(board[(rank-1u)*16u+file]);
        output[k++]=13;
    }
}

static int run_position(Z80EX_CONTEXT *cpu,Machine *m,
                        const uint8_t board[BOARD_BYTES],
                        unsigned position) {
    uint8_t expected[DISPLAY_BYTES];
    unsigned steps;
    make_expected(board,expected);
    memcpy(m->mem+BOARD_PAGE,board,BOARD_BYTES);
    m->mem[RST16]=0xc9; /* RST 16 output stub: RET. */
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    m->output_count=0;

    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,LOAD_ADDRESS);

    for(steps=0;steps<100000;++steps) {
        Z80EX_WORD pc=z80ex_get_reg(cpu,regPC);
        if(pc==RETURN_ADDRESS)break;
        if(pc==RST16) {
            if(m->output_count<sizeof(m->output))
                m->output[m->output_count++]=
                    (uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
            else {
                fprintf(stderr,"display overflow: position=%u\n",position);
                return 0;
            }
        }
        z80ex_step(cpu);
    }
    if(steps==100000 || m->output_count!=DISPLAY_BYTES) {
        fprintf(stderr,"display timeout/length: position=%u count=%u\n",
                position,m->output_count);
        return 0;
    }
    if(memcmp(m->output,expected,DISPLAY_BYTES)!=0) {
        unsigned i;
        for(i=0;i<DISPLAY_BYTES;++i) {
            if(m->output[i]!=expected[i]) {
                fprintf(stderr,
                    "display mismatch: position=%u offset=%u got=%02x expected=%02x\n",
                    position,i,m->output[i],expected[i]);
                break;
            }
        }
        return 0;
    }
    if(memcmp(m->mem+BOARD_PAGE,board,BOARD_BYTES)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffe) {
        fprintf(stderr,"display changed board or unbalanced stack: position=%u\n",
                position);
        return 0;
    }
    return 1;
}

int main(int argc,char **argv) {
    static Machine machine;
    uint8_t image[IMAGE_BYTES],board[BOARD_BYTES];
    Z80EX_CONTEXT *cpu;
    unsigned position;
    if(argc!=2) {
        fprintf(stderr,"usage: %s display-board-0x88.bin\n",argv[0]);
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
    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,
                     NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80Ex initialization failed\n");return 2;}

    make_start(board);
    if(!run_position(cpu,&machine,board,0)) {
        z80ex_destroy(cpu);return 1;
    }
    for(position=1;position<POSITION_COUNT;++position) {
        make_pattern(board,position);
        if(!run_position(cpu,&machine,board,position)) {
            z80ex_destroy(cpu);return 1;
        }
    }
    z80ex_destroy(cpu);
    printf("PASS: %u boards rendered as 8x8 ASCII with correct piece case, dots, CR rows and unchanged RAM\n",
           POSITION_COUNT);
    return 0;
}
