#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define GAME_LOAD 0x7e00
#define GAME_TURN (GAME_LOAD+6)
#define HUMAN_LOAD 0x7cc0
#define DISPLAY_LOAD 0x7d80
#define INIT_LOAD 0x7d00
#define FILTER_LOAD 0x7b00
#define SCAN_LOAD 0x7530
#define PAWN_BASE 0x7600
#define SLIDER_BASE 0x7700
#define LEAPER_BASE 0x7800
#define ATTACK_BASE 0x7918
#define MOVE_BASE 0x7a00
#define KING_BASE 0x7a20
#define BLACK_REPLY_LOAD 0x7c20
#define INPUT_BASE 0x7c40
#define MATCHER_BASE 0x7c80
#define KEY_INPUT 0x10a8
#define RST16 0x0010
#define KEY_POINTER 0x5c10
#define KEY_BUFFER 0x5c20
#define BOARD_PAGE 0x7f00
#define RETURN_ADDRESS 0x6000

#define GAME_BYTES 34
#define INIT_BYTES 75
#define HUMAN_BYTES 30
#define DISPLAY_BYTES 81
#define FILTER_BYTES 122
#define SCAN_BYTES 119
#define PAWN_BYTES 77
#define SLIDER_BYTES 59
#define LEAPER_BYTES 48
#define ATTACK_BYTES 45
#define MOVE_BYTES 20
#define KING_BYTES 41
#define BLACK_REPLY_BYTES 17
#define INPUT_BYTES 44
#define MATCHER_BYTES 22

#define OUTPUT_BYTES 81

typedef struct {
    uint8_t mem[65536];
    uint8_t output[256];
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

static int load_exact(const char *path,uint8_t *dst,size_t length) {
    FILE *f=fopen(path,"rb");
    size_t got;
    if(!f){perror(path);return 0;}
    got=fread(dst,1,length,f);
    if(got!=length || ferror(f) || fgetc(f)!=EOF) {
        fprintf(stderr,"%s: expected exactly %zu bytes\n",path,length);
        fclose(f);return 0;
    }
    fclose(f);return 1;
}

static void make_mate_in_one(uint8_t board[256]) {
    memset(board,0,256);
    board[0x70]=0x43; /* Black king a8. */
    board[0x51]=0x39; /* White queen b6. */
    board[0x52]=0x41; /* White king c6. */
}

static void make_expected_board(uint8_t board[256]) {
    make_mate_in_one(board);
    board[0x51]=0;
    board[0x61]=0x39; /* Qb7# */
}

static int run_startup(Z80EX_CONTEXT *cpu,Machine *m) {
    static const uint8_t expected_output[72]={
        'r','n','b','q','k','b','n','r',13,
        'p','p','p','p','p','p','p','p',13,
        '.','.','.','.','.','.','.','.',13,
        '.','.','.','.','.','.','.','.',13,
        '.','.','.','.','.','.','.','.',13,
        '.','.','.','.','.','.','.','.',13,
        'P','P','P','P','P','P','P','P',13,
        'R','N','B','Q','K','B','N','R',13
    };
    uint8_t expected_board[256]={0};
    unsigned steps,file;
    static const uint8_t white_back[8]=
        {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
    static const uint8_t black_back[8]=
        {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};

    for(file=0;file<8;++file) {
        expected_board[file]=white_back[file];
        expected_board[0x10u+file]=0x05;
        expected_board[0x60u+file]=0x07;
        expected_board[0x70u+file]=black_back[file];
    }

    memset(m->mem+BOARD_PAGE,0xa5,256);
    m->mem[RST16]=0xc9;
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    m->output_count=0;
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,GAME_LOAD);

    for(steps=0;steps<1000000u;++steps) {
        Z80EX_WORD pc=z80ex_get_reg(cpu,regPC);
        if(pc==GAME_TURN) break;
        if(pc==RST16) {
            if(m->output_count>=sizeof(m->output)) {
                fprintf(stderr,"startup display overflow\\n");
                return 0;
            }
            m->output[m->output_count++]=
                (uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
        }
        z80ex_step(cpu);
    }
    if(steps==1000000u) {
        fprintf(stderr,"game startup timed out\\n");
        return 0;
    }
    if(m->output_count!=sizeof(expected_output) ||
       memcmp(m->output,expected_output,sizeof(expected_output))!=0 ||
       memcmp(m->mem+BOARD_PAGE,expected_board,256)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffc) {
        fprintf(stderr,"game startup board/display/stack mismatch: output=%u SP=%04x\\n",
                m->output_count,z80ex_get_reg(cpu,regSP));
        return 0;
    }
    return 1;
}

static int run_black_mate_reply(Z80EX_CONTEXT *cpu,Machine *m) {
    uint8_t board[256];
    unsigned steps;
    Z80EX_WORD af;
    make_expected_board(board); /* Qb7# board. */
    memcpy(m->mem+BOARD_PAGE,board,256);
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,BLACK_REPLY_LOAD);
    for(steps=0;steps<5000000u;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
        z80ex_step(cpu);
    }
    af=z80ex_get_reg(cpu,regAF);
    if(steps==5000000u ||
       (af&0x40u)==0 ||
       memcmp(m->mem+BOARD_PAGE,board,256)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffe) {
        fprintf(stderr,
          "black-mate-reply mismatch steps=%u PC=%04x AF=%04x BC=%04x DE=%04x HL=%04x IX=%04x IY=%04x SP=%04x\\n",
          steps,z80ex_get_reg(cpu,regPC),af,z80ex_get_reg(cpu,regBC),
          z80ex_get_reg(cpu,regDE),z80ex_get_reg(cpu,regHL),
          z80ex_get_reg(cpu,regIX),z80ex_get_reg(cpu,regIY),
          z80ex_get_reg(cpu,regSP));
        return 0;
    }
    return 1;
}

static int run_mate_sequence(Z80EX_CONTEXT *cpu,Machine *m) {
    static const uint8_t key_input_rom[10]={
        0x2a,0x10,0x5c,0x7e,0x23,0x22,0x10,0x5c,0x37,0xc9
    };
    uint8_t board[256],expected[256],expected_output[OUTPUT_BYTES];
    unsigned steps,k=0;
    Z80EX_WORD af;

    make_mate_in_one(board);
    make_expected_board(expected);
    memcpy(m->mem+BOARD_PAGE,board,256);

    m->mem[RST16]=0xc9; /* ROM print stub; harness captures A at RST 16. */
    memcpy(m->mem+KEY_INPUT,key_input_rom,sizeof(key_input_rom));
    m->mem[KEY_POINTER]=(uint8_t)(KEY_BUFFER&0xffu);
    m->mem[KEY_POINTER+1]=(uint8_t)(KEY_BUFFER>>8);
    memcpy(m->mem+KEY_BUFFER,"a1a1b6b7",8);

    /* First 4 characters are echoed for the rejected move; then the board
       after Qb7# is shown rank 8 to rank 1, followed by the terminal '#'. */
    memcpy(expected_output+k,"a1a1b6b7",8); k+=8;
    memcpy(expected_output+k,"k.......",8); k+=8; expected_output[k++]=13;
    memcpy(expected_output+k,".Q......",8); k+=8; expected_output[k++]=13;
    memcpy(expected_output+k,"..K.....",8); k+=8; expected_output[k++]=13;
    for(unsigned rank=0;rank<5;++rank) {
        memcpy(expected_output+k,"........",8); k+=8;
        expected_output[k++]=13;
    }
    expected_output[k++]='#';
    if(k!=OUTPUT_BYTES) {
        fprintf(stderr,"internal expected output length error: %u\n",k);
        return 0;
    }

    m->output_count=0;
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,GAME_TURN);

    for(steps=0;steps<50000000u;++steps) {
        Z80EX_WORD pc=z80ex_get_reg(cpu,regPC);
        if(pc==RETURN_ADDRESS) break;
        if(pc==RST16) {
            if(m->output_count>=sizeof(m->output)) {
                fprintf(stderr,"game output overflow\n");
                return 0;
            }
            m->output[m->output_count++]=
                (uint8_t)(z80ex_get_reg(cpu,regAF)>>8);
        }
        z80ex_step(cpu);
    }
    if(steps==50000000u) {
        fprintf(stderr,
          "game-loop timed out PC=%04x AF=%04x BC=%04x DE=%04x HL=%04x IX=%04x IY=%04x SP=%04x KEY=%04x OUT=%u\\n",
          z80ex_get_reg(cpu,regPC),z80ex_get_reg(cpu,regAF),
          z80ex_get_reg(cpu,regBC),z80ex_get_reg(cpu,regDE),
          z80ex_get_reg(cpu,regHL),z80ex_get_reg(cpu,regIX),
          z80ex_get_reg(cpu,regIY),z80ex_get_reg(cpu,regSP),
          (unsigned)m->mem[KEY_POINTER]|
          ((unsigned)m->mem[KEY_POINTER+1]<<8),m->output_count);
        fprintf(stderr,"OUTPUT:");
        for(unsigned oi=0;oi<m->output_count;++oi)
            fprintf(stderr," %02x",m->output[oi]);
        fprintf(stderr,"\\nKEYBUF:");
        for(unsigned ki=0;ki<12;++ki)
            fprintf(stderr," %02x",m->mem[KEY_BUFFER+ki]);
        fprintf(stderr,"\\nBOARD:");
        for(unsigned bi=0;bi<128;++bi)
            if((bi&0x88u)==0) fprintf(stderr," %02x",m->mem[BOARD_PAGE+bi]);
        fprintf(stderr,"\\n");
        return 0;
    }
    af=z80ex_get_reg(cpu,regAF);
    if(m->output_count!=OUTPUT_BYTES ||
       memcmp(m->output,expected_output,OUTPUT_BYTES)!=0 ||
       memcmp(m->mem+BOARD_PAGE,expected,256)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffe ||
       m->mem[KEY_POINTER]!=(uint8_t)((KEY_BUFFER+8)&0xffu) ||
       m->mem[KEY_POINTER+1]!=(uint8_t)((KEY_BUFFER+8)>>8)) {
        fprintf(stderr,
          "game-loop result mismatch: output=%u/%u SP=%04x AF=%04x keyptr=%04x\n",
          m->output_count,OUTPUT_BYTES,z80ex_get_reg(cpu,regSP),af,
          (unsigned)m->mem[KEY_POINTER]|
          ((unsigned)m->mem[KEY_POINTER+1]<<8));
        return 0;
    }
    return 1;
}

int main(int argc,char **argv) {
    static Machine machine;
    uint8_t game[GAME_BYTES],init[INIT_BYTES],human[HUMAN_BYTES],display[DISPLAY_BYTES];
    uint8_t filter[FILTER_BYTES],scanner[SCAN_BYTES],pawn[PAWN_BYTES];
    uint8_t slider[SLIDER_BYTES],leaper[LEAPER_BYTES],attack[ATTACK_BYTES];
    uint8_t move[MOVE_BYTES],king[KING_BYTES],black_reply[BLACK_REPLY_BYTES];
    uint8_t input[INPUT_BYTES],matcher[MATCHER_BYTES];
    Z80EX_CONTEXT *cpu;

    if(argc!=16) {
        fprintf(stderr,
          "usage: %s game human display filter scanner pawn slider leaper attack move king black-reply input matcher\n",
          argv[0]);
        return 2;
    }
    if(!load_exact(argv[1],game,sizeof(game)) ||
       !load_exact(argv[2],init,sizeof(init)) ||
       !load_exact(argv[3],human,sizeof(human)) ||
       !load_exact(argv[4],display,sizeof(display)) ||
       !load_exact(argv[5],filter,sizeof(filter)) ||
       !load_exact(argv[6],scanner,sizeof(scanner)) ||
       !load_exact(argv[7],pawn,sizeof(pawn)) ||
       !load_exact(argv[8],slider,sizeof(slider)) ||
       !load_exact(argv[9],leaper,sizeof(leaper)) ||
       !load_exact(argv[10],attack,sizeof(attack)) ||
       !load_exact(argv[11],move,sizeof(move)) ||
       !load_exact(argv[12],king,sizeof(king)) ||
       !load_exact(argv[13],black_reply,sizeof(black_reply)) ||
       !load_exact(argv[14],input,sizeof(input)) ||
       !load_exact(argv[15],matcher,sizeof(matcher)))
        return 2;

    memcpy(machine.mem+GAME_LOAD,game,sizeof(game));
    memcpy(machine.mem+INIT_LOAD,init,sizeof(init));
    memcpy(machine.mem+HUMAN_LOAD,human,sizeof(human));
    memcpy(machine.mem+DISPLAY_LOAD,display,sizeof(display));
    memcpy(machine.mem+FILTER_LOAD,filter,sizeof(filter));
    memcpy(machine.mem+SCAN_LOAD,scanner,sizeof(scanner));
    memcpy(machine.mem+PAWN_BASE,pawn,sizeof(pawn));
    memcpy(machine.mem+SLIDER_BASE,slider,sizeof(slider));
    memcpy(machine.mem+LEAPER_BASE,leaper,sizeof(leaper));
    memcpy(machine.mem+ATTACK_BASE,attack,sizeof(attack));
    memcpy(machine.mem+MOVE_BASE,move,sizeof(move));
    memcpy(machine.mem+KING_BASE,king,sizeof(king));
    memcpy(machine.mem+BLACK_REPLY_LOAD,black_reply,sizeof(black_reply));
    memcpy(machine.mem+INPUT_BASE,input,sizeof(input));
    memcpy(machine.mem+MATCHER_BASE,matcher,sizeof(matcher));

    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,
                     NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80Ex initialization failed\n");return 2;}
    if(!run_startup(cpu,&machine)) {
        z80ex_destroy(cpu);return 1;
    }
    if(!run_black_mate_reply(cpu,&machine)) {
        z80ex_destroy(cpu);return 1;
    }
    if(!run_mate_sequence(cpu,&machine)) {
        z80ex_destroy(cpu);return 1;
    }
    z80ex_destroy(cpu);
    puts("PASS: invalid move re-prompt, legal Qb7#, board display, black no-move termination");
    return 0;
}
