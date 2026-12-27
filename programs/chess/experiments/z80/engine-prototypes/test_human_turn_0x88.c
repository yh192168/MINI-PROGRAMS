#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define HUMAN_LOAD 0x7cc0
#define FILTER_LOAD 0x7b00
#define SCAN_LOAD 0x7530
#define PAWN_BASE 0x7600
#define SLIDER_BASE 0x7700
#define LEAPER_BASE 0x7800
#define ATTACK_BASE 0x7918
#define MOVE_BASE 0x7a00
#define KING_BASE 0x7a20
#define INPUT_BASE 0x7c40
#define MATCHER_BASE 0x7c80
#define KEY_INPUT 0x10a8
#define RST16 0x0010
#define KEY_POINTER 0x5c10
#define KEY_BUFFER 0x5c20
#define BOARD_PAGE 0x7f00
#define RETURN_ADDRESS 0x6000

#define HUMAN_BYTES 30
#define FILTER_BYTES 122
#define SCAN_BYTES 119
#define PAWN_BYTES 77
#define SLIDER_BYTES 59
#define LEAPER_BYTES 48
#define ATTACK_BYTES 45
#define MOVE_BYTES 20
#define KING_BYTES 41
#define INPUT_BYTES 44
#define MATCHER_BYTES 22

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu,Z80EX_WORD address,
                           int m1_state,void *user_data) {
    (void)cpu; (void)m1_state;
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

static void empty_board(uint8_t board[256]) {
    unsigned i;
    memset(board,0,256);
    for(i=0;i<256;++i)
        if(i&0x88u) board[i]=3;
}

static void start_position(uint8_t board[256]) {
    static const uint8_t white_back[8]=
        {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
    static const uint8_t black_back[8]=
        {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};
    unsigned file;
    empty_board(board);
    for(file=0;file<8;++file) {
        board[file]=white_back[file];
        board[0x10u+file]=0x05;
        board[0x60u+file]=0x07;
        board[0x70u+file]=black_back[file];
    }
}

static void no_white_moves_position(uint8_t board[256]) {
    memset(board,0,256);
    board[0x74]=0x43; /* Black king only: no white legal moves. */
}

static void capture_position(uint8_t board[256]) {
    empty_board(board);
    board[0x04]=0x41; /* White king e1 */
    board[0x74]=0x43; /* Black king e8 */
    board[0x00]=0x29; /* White rook a1 */
    board[0x30]=0x07; /* Black pawn a4 */
}

static int run_case(Z80EX_CONTEXT *cpu,Machine *m,
                    const uint8_t board[256],const char move[5],
                    int should_apply,unsigned case_id) {
    static const uint8_t key_input_rom[10]={
        0x2a,0x10,0x5c, /* LD HL,(KEY_POINTER) */
        0x7e,           /* LD A,(HL) */
        0x23,           /* INC HL */
        0x22,0x10,0x5c, /* LD (KEY_POINTER),HL */
        0x37,           /* SCF */
        0xc9            /* RET */
    };
    uint8_t expected[256],source,target,moving,captured;
    unsigned steps;
    Z80EX_WORD af,bc;

    source=(uint8_t)((move[1]-'1')*16+(move[0]-'a'));
    target=(uint8_t)((move[3]-'1')*16+(move[2]-'a'));
    memcpy(m->mem+BOARD_PAGE,board,256);
    memcpy(expected,board,256);

    m->mem[RST16]=0xc9; /* ROM print stub */
    memcpy(m->mem+KEY_INPUT,key_input_rom,sizeof(key_input_rom));
    m->mem[KEY_POINTER]=(uint8_t)(KEY_BUFFER&0xffu);
    m->mem[KEY_POINTER+1]=(uint8_t)(KEY_BUFFER>>8);
    memcpy(m->mem+KEY_BUFFER,move,4);
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);

    if(should_apply) {
        moving=board[source];
        captured=board[target];
        expected[source]=0;
        expected[target]=moving;
    } else {
        captured=0;
    }

    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,HUMAN_LOAD);
    z80ex_set_reg(cpu,regIX,0);

    for(steps=0;steps<10000000u;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
        z80ex_step(cpu);
    }
    if(steps==10000000u) {
        fprintf(stderr,"human-turn timeout: case=%u move=%s\n",case_id,move);
        return 0;
    }

    af=z80ex_get_reg(cpu,regAF);
    if(((af&1u)!=0)!=should_apply || (af&0x40u)!=0 ||
       memcmp(m->mem+BOARD_PAGE,expected,256)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffe ||
       m->mem[KEY_POINTER]!=(uint8_t)((KEY_BUFFER+4)&0xffu) ||
       m->mem[KEY_POINTER+1]!=(uint8_t)((KEY_BUFFER+4)>>8)) {
        bc=z80ex_get_reg(cpu,regBC);
        fprintf(stderr,
                "human-turn mismatch: case=%u move=%s AF=%04x BC=%04x DE=%04x HL=%04x IY=%04x SP=%04x src=%02x dst=%02x keyptr=%04x\\n",
                case_id,move,af,bc,z80ex_get_reg(cpu,regDE),
                z80ex_get_reg(cpu,regHL),z80ex_get_reg(cpu,regIY),
                z80ex_get_reg(cpu,regSP),m->mem[BOARD_PAGE+source],
                m->mem[BOARD_PAGE+target],
                (unsigned)m->mem[KEY_POINTER]|
                ((unsigned)m->mem[KEY_POINTER+1]<<8));
        fprintf(stderr,"legal list:");
        for(unsigned di=0;di<96 && m->mem[0xb000+di]!=0xff;++di)
            fprintf(stderr," %02x",m->mem[0xb000+di]);
        fprintf(stderr,"\\n");
        return 0;
    }
    if(should_apply) {
        bc=z80ex_get_reg(cpu,regBC);
        if(((af>>8)&0xffu)!=captured ||
           ((bc>>8)&0xffu)!=source ||
           (bc&0xffu)!=target) {
            fprintf(stderr,"human move return mismatch: case=%u move=%s\n",
                    case_id,move);
            return 0;
        }
    }
    return 1;
}

static int run_no_white_moves(Z80EX_CONTEXT *cpu,Machine *m,
                                const uint8_t board[256]) {
    static const uint8_t key_input_rom[10]={
        0x2a,0x10,0x5c,0x7e,0x23,0x22,0x10,0x5c,0x37,0xc9
    };
    unsigned steps;
    Z80EX_WORD af;
    memcpy(m->mem+BOARD_PAGE,board,256);
    m->mem[RST16]=0xc9;
    memcpy(m->mem+KEY_INPUT,key_input_rom,sizeof(key_input_rom));
    m->mem[KEY_POINTER]=(uint8_t)(KEY_BUFFER&0xffu);
    m->mem[KEY_POINTER+1]=(uint8_t)(KEY_BUFFER>>8);
    memcpy(m->mem+KEY_BUFFER,"a1a1",4);
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,HUMAN_LOAD);
    z80ex_set_reg(cpu,regIX,0);
    for(steps=0;steps<10000000u;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS)break;
        z80ex_step(cpu);
    }
    if(steps==10000000u) {
        fprintf(stderr,"no-white-moves query timed out\\n");
        return 0;
    }
    af=z80ex_get_reg(cpu,regAF);
    if((af&0x40u)==0 || (af&1u)!=0 ||
       memcmp(m->mem+BOARD_PAGE,board,256)!=0 ||
       z80ex_get_reg(cpu,regSP)!=0xfffe ||
       m->mem[KEY_POINTER]!=(uint8_t)(KEY_BUFFER&0xffu) ||
       m->mem[KEY_POINTER+1]!=(uint8_t)(KEY_BUFFER>>8)) {
        fprintf(stderr,"no-white-moves result/board/input pointer mismatch\\n");
        return 0;
    }
    return 1;
}

static void debug_legal_filter(Z80EX_CONTEXT *cpu,Machine *m,
                               const uint8_t board[256]) {
    unsigned steps;
    memcpy(m->mem+BOARD_PAGE,board,256);
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,FILTER_LOAD);
    z80ex_set_reg(cpu,regIX,0);
    for(steps=0;steps<10000000u;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
        z80ex_step(cpu);
    }
    fprintf(stderr,"preflight legal-filter: steps=%u IY=%04x list:",
            steps,z80ex_get_reg(cpu,regIY));
    for(unsigned i=0;i<96 && m->mem[0xb000+i]!=0xff;++i)
        fprintf(stderr," %02x",m->mem[0xb000+i]);
    fprintf(stderr,"\\n");
}

int main(int argc,char **argv) {
    static Machine machine;
    uint8_t human[HUMAN_BYTES],filter[FILTER_BYTES],scanner[SCAN_BYTES];
    uint8_t pawn[PAWN_BYTES],slider[SLIDER_BYTES],leaper[LEAPER_BYTES];
    uint8_t attack[ATTACK_BYTES],move[ MOVE_BYTES ],king[KING_BYTES];
    uint8_t input[INPUT_BYTES],matcher[MATCHER_BYTES],board[256];
    Z80EX_CONTEXT *cpu;
    unsigned passed=0;

    if(argc!=12) {
        fprintf(stderr,
          "usage: %s human filter scanner pawn slider leaper attack move king input matcher\n",
          argv[0]);
        return 2;
    }
    if(!load_exact(argv[1],human,sizeof(human)) ||
       !load_exact(argv[2],filter,sizeof(filter)) ||
       !load_exact(argv[3],scanner,sizeof(scanner)) ||
       !load_exact(argv[4],pawn,sizeof(pawn)) ||
       !load_exact(argv[5],slider,sizeof(slider)) ||
       !load_exact(argv[6],leaper,sizeof(leaper)) ||
       !load_exact(argv[7],attack,sizeof(attack)) ||
       !load_exact(argv[8],move,sizeof(move)) ||
       !load_exact(argv[9],king,sizeof(king)) ||
       !load_exact(argv[10],input,sizeof(input)) ||
       !load_exact(argv[11],matcher,sizeof(matcher)))
        return 2;

    memcpy(machine.mem+HUMAN_LOAD,human,sizeof(human));
    memcpy(machine.mem+FILTER_LOAD,filter,sizeof(filter));
    memcpy(machine.mem+SCAN_LOAD,scanner,sizeof(scanner));
    memcpy(machine.mem+PAWN_BASE,pawn,sizeof(pawn));
    memcpy(machine.mem+SLIDER_BASE,slider,sizeof(slider));
    memcpy(machine.mem+LEAPER_BASE,leaper,sizeof(leaper));
    memcpy(machine.mem+ATTACK_BASE,attack,sizeof(attack));
    memcpy(machine.mem+MOVE_BASE,move,sizeof(move));
    memcpy(machine.mem+KING_BASE,king,sizeof(king));
    memcpy(machine.mem+INPUT_BASE,input,sizeof(input));
    memcpy(machine.mem+MATCHER_BASE,matcher,sizeof(matcher));

    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,
                     NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu){fprintf(stderr,"Z80Ex initialization failed\n");return 2;}

    /* Standard start: print legal moves before human-turn execution. */
    start_position(board);
    debug_legal_filter(cpu,&machine,board);
    if(!run_case(cpu,&machine,board,"e2e3",1,passed++)) goto fail;
    if(!run_case(cpu,&machine,board,"g1f3",1,passed++)) goto fail;

    /* The reduced pawn generator rejects unsupported/blocked moves. */
    if(!run_case(cpu,&machine,board,"e2e4",0,passed++)) goto fail;
    if(!run_case(cpu,&machine,board,"a1a4",0,passed++)) goto fail;
    if(!run_case(cpu,&machine,board,"e2d3",0,passed++)) goto fail;

    /* A legal rook capture must return the captured pawn byte and apply it. */
    capture_position(board);
    if(!run_case(cpu,&machine,board,"a1a4",1,passed++)) goto fail;

    no_white_moves_position(board);
    if(!run_no_white_moves(cpu,&machine,board)) goto fail;
    ++passed;

    z80ex_destroy(cpu);
    printf("PASS: %u human-turn cases (valid pawn/knight/capture, rejected inputs, and no-legal-move early exit)\n",
           passed);
    return passed==7?0:1;
fail:
    z80ex_destroy(cpu);
    return 1;
}
