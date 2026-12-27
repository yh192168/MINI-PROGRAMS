#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <z80ex/z80ex.h>

#define FILTER_LOAD 31488
#define SELECTOR_LOAD 31744
#define BLACK_REPLY_LOAD 31776
#define SCAN_LOAD 30000
#define PAWN_BASE 0x7600
#define SLIDER_BASE 0x7700
#define LEAPER_BASE 0x7800
#define ATTACK_BASE 0x7918
#define MOVE_BASE 0x7a00
#define KING_BASE 0x7a20
#define RETURN_ADDRESS 0x6000
#define BOARD_PAGE 0x7f00
#define PSEUDO_BUFFER 0xa000
#define LEGAL_BUFFER 0xb000
#define BOARD_BYTES 256
#define FILTER_BYTES 122
#define SCANNER_BYTES 119
#define PAWN_BYTES 77
#define SLIDER_BYTES 59
#define LEAPER_BYTES 48
#define ATTACK_BYTES 45
#define MOVE_BYTES 20
#define KING_BYTES 41
#define SELECTOR_BYTES 8
#define BLACK_REPLY_BYTES 17
#define CURATED_POSITION_COUNT 7
#define POSITION_COUNT (1u + 64u + CURATED_POSITION_COUNT)
#define CASE_COUNT (POSITION_COUNT * 2u)
#define MOVE_LIST_CAPACITY 4096
#define MAX_INSTRUCTIONS 10000000u

static const int8_t knight_vectors[8] =
    {-33,-31,-18,-14,14,18,31,33};
static const int8_t king_vectors[8] =
    {-17,-16,-15,-1,1,15,16,17};
static const int8_t rook_vectors[4] = {1,-1,16,-16};
static const int8_t bishop_vectors[4] = {15,-15,17,-17};
static const int8_t queen_vectors[8] = {1,-1,16,-16,15,-15,17,-17};
static const uint8_t piece_codes[10] =
    {0x05,0x11,0x19,0x29,0x39,0x07,0x13,0x1b,0x2b,0x3b};

typedef struct { uint8_t mem[65536]; } Machine;

static Z80EX_BYTE mem_read(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                           int m1_state, void *user_data) {
    (void)cpu; (void)m1_state;
    return ((Machine *)user_data)->mem[address];
}

static void mem_write(Z80EX_CONTEXT *cpu, Z80EX_WORD address,
                      Z80EX_BYTE value, void *user_data) {
    (void)cpu;
    ((Machine *)user_data)->mem[address] = value;
}

static int load_exact(const char *path, uint8_t *dst, size_t length) {
    FILE *f = fopen(path, "rb");
    size_t got;
    if (!f) { perror(path); return 0; }
    got = fread(dst, 1, length, f);
    if (ferror(f) || fgetc(f) != EOF || got != length) {
        fprintf(stderr, "%s: expected exactly %zu bytes\n", path, length);
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

static void empty_board(uint8_t board[BOARD_BYTES]) {
    unsigned i;
    memset(board, 0, BOARD_BYTES);
    for (i = 0; i < BOARD_BYTES; ++i)
        if (i & 0x88u) board[i] = 3;
}

static void start_position(uint8_t board[BOARD_BYTES]) {
    static const uint8_t white_back[8] =
        {0x29,0x11,0x19,0x39,0x41,0x19,0x11,0x29};
    static const uint8_t black_back[8] =
        {0x2b,0x13,0x1b,0x3b,0x43,0x1b,0x13,0x2b};
    unsigned f;
    empty_board(board);
    for (f = 0; f < 8; ++f) {
        board[f] = white_back[f];
        board[0x10u+f] = 0x05;
        board[0x60u+f] = 0x07;
        board[0x70u+f] = black_back[f];
    }
}

static uint32_t random_next(uint32_t *state) {
    *state = *state * 1664525u + 1013904223u;
    return *state;
}

static void random_position(uint8_t board[BOARD_BYTES], uint32_t *seed) {
    unsigned count, placed = 0, wk, bk;
    empty_board(board);
    wk = random_next(seed) % 128u;
    while (wk & 0x88u) wk = random_next(seed) % 128u;
    bk = random_next(seed) % 128u;
    while ((bk & 0x88u) || bk == wk) bk = random_next(seed) % 128u;
    board[wk] = 0x41;
    board[bk] = 0x43;
    count = 2u + random_next(seed) % 24u;
    while (placed < count) {
        unsigned sq = random_next(seed) % 128u;
        if ((sq & 0x88u) || board[sq]) continue;
        board[sq] = piece_codes[random_next(seed) %
            (unsigned)(sizeof(piece_codes)/sizeof(piece_codes[0]))];
        ++placed;
    }
}

static void curated_position(uint8_t board[BOARD_BYTES], unsigned which) {
    empty_board(board);
    switch (which) {
    case 0: /* White rook pinned on e-file by black rook. */
        board[0x04] = 0x41; board[0x70] = 0x43;
        board[0x74] = 0x2b; board[0x14] = 0x29;
        break;
    case 1: /* White king e1 may not step onto d1/d2 attacked by rook d8. */
        board[0x04] = 0x41; board[0x70] = 0x43;
        board[0x73] = 0x2b;
        break;
    case 2: /* White king may not capture d1 pawn protected by rook d8. */
        board[0x04] = 0x41; board[0x70] = 0x43;
        board[0x73] = 0x2b; board[0x03] = 0x07;
        break;
    case 3: /* Black rook pinned on e-file by white rook. */
        board[0x00] = 0x41; board[0x74] = 0x43;
        board[0x04] = 0x29; board[0x64] = 0x2b;
        break;
    case 4: /* Black king may not step onto d8 attacked by rook d1. */
        board[0x00] = 0x41; board[0x74] = 0x43;
        board[0x03] = 0x29;
        break;
    case 5: /* Black king in bishop check; only safe destinations survive. */
        board[0x04] = 0x41; board[0x74] = 0x43;
        board[0x41] = 0x19;
        break;
    case 6: /* Black checkmate: king a8 boxed by Qb7, protected by Kc6. */
        board[0x70] = 0x43; board[0x61] = 0x39; board[0x52] = 0x41;
        break;
    default:
        break;
    }
}
static void append_destination(uint8_t *list, size_t *length,
                               uint8_t square) {
    list[(*length)++] = square;
}

static void append_leaper(const uint8_t board[BOARD_BYTES], unsigned source,
                          uint8_t side, const int8_t vectors[8],
                          uint8_t *out, size_t *length) {
    unsigned i;
    for (i=0;i<8;++i) {
        uint8_t dst=(uint8_t)(source+vectors[i]);
        uint8_t p;
        if (dst&0x88u) continue;
        p=board[dst];
        if (!p || ((p&2u)!=side)) append_destination(out,length,dst);
    }
}

static void append_pawn(const uint8_t board[BOARD_BYTES], unsigned source,
                        uint8_t side, uint8_t *out, size_t *length) {
    int step=side==0?16:-16;
    uint8_t dst=(uint8_t)((int)source+step);
    if (!(dst&0x88u) && !board[dst]) append_destination(out,length,dst);
    dst=(uint8_t)((int)source+step-1);
    if (!(dst&0x88u) && board[dst] && ((board[dst]&2u)!=side))
        append_destination(out,length,dst);
    dst=(uint8_t)((int)source+step+1);
    if (!(dst&0x88u) && board[dst] && ((board[dst]&2u)!=side))
        append_destination(out,length,dst);
}

static void append_slider(const uint8_t board[BOARD_BYTES], unsigned source,
                          uint8_t side, const int8_t *vectors,
                          unsigned count, uint8_t *out, size_t *length) {
    unsigned d,dist;
    for(d=0;d<count;++d) {
        for(dist=1;dist<=7;++dist) {
            uint8_t dst=(uint8_t)((int)source+
                (int)vectors[d]*(int)dist);
            uint8_t p;
            if(dst&0x88u) break;
            p=board[dst];
            if(p && ((p&2u)==side)) break;
            append_destination(out,length,dst);
            if(p) break;
        }
    }
}

static size_t build_pseudo(const uint8_t board[BOARD_BYTES], uint8_t side,
                           uint8_t *out) {
    size_t n=0;
    unsigned source;
    for(source=0;source<128;++source) {
        uint8_t p;
        if(source&0x88u) continue;
        p=board[source];
        if(!p || ((p&2u)!=side)) continue;
        out[n++]=(uint8_t)source;
        if(p&0x04u) {
            append_pawn(board,source,side,out,&n);
        } else if(p&0x40u) {
            append_leaper(board,source,side,king_vectors,out,&n);
        } else if(p&0x08u) {
            if((p&0x30u)==0x10u)
                append_slider(board,source,side,bishop_vectors,4,out,&n);
            else if((p&0x30u)==0x20u)
                append_slider(board,source,side,rook_vectors,4,out,&n);
            else
                append_slider(board,source,side,queen_vectors,8,out,&n);
        } else {
            append_leaper(board,source,side,knight_vectors,out,&n);
        }
        out[n++]=0x88;
    }
    return n;
}

static int attacked(const uint8_t board[BOARD_BYTES], uint8_t target,
                    uint8_t attacker_side) {
    uint8_t pseudo[MOVE_LIST_CAPACITY];
    size_t n=build_pseudo(board,attacker_side,pseudo),i=0;
    while(i<n) {
        ++i; /* source square */
        while(i<n && pseudo[i]!=0x88u) {
            if(pseudo[i]==target) return 1;
            ++i;
        }
        ++i; /* group separator */
    }
    return 0;
}

static size_t build_legal(const uint8_t board[BOARD_BYTES], uint8_t side,
                          uint8_t *out) {
    uint8_t pseudo[MOVE_LIST_CAPACITY];
    size_t n=build_pseudo(board,side,pseudo),i=0,count=0;
    while(i<n) {
        uint8_t source=pseudo[i++];
        while(i<n && pseudo[i]!=0x88u) {
            uint8_t target=pseudo[i++];
            uint8_t temp[BOARD_BYTES],moving,captured;
            unsigned king;
            if(board[target]&0x40u) continue; /* kings are never captured */
            memcpy(temp,board,BOARD_BYTES);
            moving=temp[source];
            captured=temp[target];
            temp[source]=0;
            temp[target]=moving;
            for(king=0;king<128;++king)
                if(!(king&0x88u) && (temp[king]&0x40u) &&
                   ((temp[king]&2u)==side))
                    break;
            if(king<128 && !attacked(temp,(uint8_t)king,(uint8_t)(side^2u))) {
                out[count++]=source;
                out[count++]=target;
            }
            (void)captured;
        }
        ++i; /* $88 */
    }
    out[count]=0xff;
    return count;
}

static int run_filter(Z80EX_CONTEXT *cpu, Machine *m,
                      const uint8_t board[BOARD_BYTES], uint8_t side,
                      const uint8_t *expected, size_t expected_bytes,
                      unsigned position_id) {
    unsigned steps,i;
    Z80EX_WORD end;
    memcpy(m->mem+BOARD_PAGE,board,BOARD_BYTES);
    memset(m->mem+PSEUDO_BUFFER,0xcc,0x800);
    memset(m->mem+LEGAL_BUFFER,0xcc,0x0ffc);
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);

    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,FILTER_LOAD);
    z80ex_set_reg(cpu,regIX,(Z80EX_WORD)((unsigned)side<<8));
    for(steps=0;steps<MAX_INSTRUCTIONS;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
        z80ex_step(cpu);
    }
    if(steps==MAX_INSTRUCTIONS) {
        fprintf(stderr,"legal filter timeout: position=%u side=%u\n",position_id,side);
        return 0;
    }
    if(memcmp(m->mem+BOARD_PAGE,board,BOARD_BYTES)!=0) {
        fprintf(stderr,"board not restored: position=%u side=%u\n",position_id,side);
        return 0;
    }
    end=LEGAL_BUFFER;
    while(end<LEGAL_BUFFER+0x0ffc && m->mem[end]!=0xffu) ++end;
    if(end==LEGAL_BUFFER+0x0ffc) {
        fprintf(stderr,"legal output missing terminator: position=%u side=%u\n",position_id,side);
        return 0;
    }
    if((size_t)(end-LEGAL_BUFFER)!=expected_bytes ||
       memcmp(m->mem+LEGAL_BUFFER,expected,expected_bytes)!=0) {
        fprintf(stderr,"legal list mismatch: position=%u side=%u got=%u expected=%zu\n",
                position_id,side,(unsigned)(end-LEGAL_BUFFER),expected_bytes);
        for(i=0;i<expected_bytes && i<32;++i)
            fprintf(stderr,"%02x ",m->mem[LEGAL_BUFFER+i]);
        fprintf(stderr,"\n");
        return 0;
    }
    if(z80ex_get_reg(cpu,regSP)!=0xfffe) {
        fprintf(stderr,"stack imbalance: position=%u side=%u\n",position_id,side);
        return 0;
    }
    /* Select the first legal pair, or report Z=1 for an empty list. */
    m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
    m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
    z80ex_reset(cpu);
    z80ex_set_reg(cpu,regSP,0xfffc);
    z80ex_set_reg(cpu,regPC,SELECTOR_LOAD);
    z80ex_set_reg(cpu,regHL,LEGAL_BUFFER);
    for(steps=0;steps<50;++steps) {
        if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
        z80ex_step(cpu);
    }
    if(steps==50 || z80ex_get_reg(cpu,regSP)!=0xfffe) {
        fprintf(stderr,"selector timeout/stack imbalance: position=%u side=%u\n",
                position_id,side);
        return 0;
    }
    if(expected_bytes==0) {
        if((z80ex_get_reg(cpu,regAF)&0x40u)==0) {
            fprintf(stderr,"empty legal list not detected: position=%u side=%u\n",
                    position_id,side);
            return 0;
        }
    } else {
        if((z80ex_get_reg(cpu,regAF)&0x40u)!=0 ||
           z80ex_get_reg(cpu,regB)!=expected[0] ||
           z80ex_get_reg(cpu,regC)!=expected[1] ||
           z80ex_get_reg(cpu,regHL)!=LEGAL_BUFFER+1) {
            fprintf(stderr,"first legal move selection mismatch: position=%u side=%u\n",
                    position_id,side);
            return 0;
        }
    }
    /* Black-side integrated action: first legal move is applied to the board. */
    if(side==2) {
        uint8_t expected_board[BOARD_BYTES], moving, captured;
        Z80EX_WORD af;
        m->mem[0xfffc]=(uint8_t)(RETURN_ADDRESS&0xffu);
        m->mem[0xfffd]=(uint8_t)(RETURN_ADDRESS>>8);
        z80ex_reset(cpu);
        z80ex_set_reg(cpu,regSP,0xfffc);
        z80ex_set_reg(cpu,regPC,BLACK_REPLY_LOAD);
        for(steps=0;steps<MAX_INSTRUCTIONS;++steps) {
            if(z80ex_get_reg(cpu,regPC)==RETURN_ADDRESS) break;
            z80ex_step(cpu);
        }
        if(steps==MAX_INSTRUCTIONS || z80ex_get_reg(cpu,regSP)!=0xfffe) {
            fprintf(stderr,"black reply timeout/stack imbalance: position=%u\n",
                    position_id);
            return 0;
        }
        af=z80ex_get_reg(cpu,regAF);
        if(expected_bytes==0) {
            if((af&0x40u)==0 ||
               memcmp(m->mem+BOARD_PAGE,board,BOARD_BYTES)!=0) {
                fprintf(stderr,"no-move reply changed board: position=%u\n",
                        position_id);
                return 0;
            }
        } else {
            uint8_t source=expected[0], target=expected[1];
            moving=board[source];
            captured=board[target];
            memcpy(expected_board,board,BOARD_BYTES);
            expected_board[source]=0;
            expected_board[target]=moving;
            if((af&0x40u)!=0 ||
               ((af>>8)&0xffu)!=captured ||
               z80ex_get_reg(cpu,regB)!=source ||
               z80ex_get_reg(cpu,regC)!=target ||
               memcmp(m->mem+BOARD_PAGE,expected_board,BOARD_BYTES)!=0) {
                fprintf(stderr,"black reply did not apply first legal move: position=%u\n",
                        position_id);
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc,char **argv) {
    static Machine machine;
    uint8_t filter[FILTER_BYTES],scanner[SCANNER_BYTES],pawn[PAWN_BYTES];
    uint8_t slider[SLIDER_BYTES],leaper[LEAPER_BYTES],attack[ATTACK_BYTES];
    uint8_t move[MOVE_BYTES],king[KING_BYTES],selector[SELECTOR_BYTES];
    uint8_t black_reply[BLACK_REPLY_BYTES];
    uint8_t board[BOARD_BYTES];
    uint8_t expected[MOVE_LIST_CAPACITY];
    Z80EX_CONTEXT *cpu;
    uint32_t seed=0x88fe11a1u;
    unsigned position,side,tested=0;

    if(argc!=11) {
        fprintf(stderr,"usage: %s filter scanner pawn slider leaper attack move king selector black-reply\n",argv[0]);
        return 2;
    }
    if(!load_exact(argv[1],filter,sizeof(filter)) ||
       !load_exact(argv[2],scanner,sizeof(scanner)) ||
       !load_exact(argv[3],pawn,sizeof(pawn)) ||
       !load_exact(argv[4],slider,sizeof(slider)) ||
       !load_exact(argv[5],leaper,sizeof(leaper)) ||
       !load_exact(argv[6],attack,sizeof(attack)) ||
       !load_exact(argv[7],move,sizeof(move)) ||
       !load_exact(argv[8],king,sizeof(king)) ||
       !load_exact(argv[9],selector,sizeof(selector)) ||
       !load_exact(argv[10],black_reply,sizeof(black_reply)))
        return 2;

    memcpy(machine.mem+FILTER_LOAD,filter,sizeof(filter));
    memcpy(machine.mem+SCAN_LOAD,scanner,sizeof(scanner));
    memcpy(machine.mem+PAWN_BASE,pawn,sizeof(pawn));
    memcpy(machine.mem+SLIDER_BASE,slider,sizeof(slider));
    memcpy(machine.mem+LEAPER_BASE,leaper,sizeof(leaper));
    memcpy(machine.mem+ATTACK_BASE,attack,sizeof(attack));
    memcpy(machine.mem+MOVE_BASE,move,sizeof(move));
    memcpy(machine.mem+KING_BASE,king,sizeof(king));
    memcpy(machine.mem+SELECTOR_LOAD,selector,sizeof(selector));
    memcpy(machine.mem+BLACK_REPLY_LOAD,black_reply,sizeof(black_reply));

    cpu=z80ex_create(mem_read,&machine,mem_write,&machine,
                     NULL,NULL,NULL,NULL,NULL,NULL);
    if(!cpu) { fprintf(stderr,"Z80Ex init failed\n"); return 2; }

    for(position=0;position<POSITION_COUNT;++position) {
        if(position==0) start_position(board);
        else if(position<=64) random_position(board,&seed);
        else curated_position(board,position-65);
        for(side=0;side<=2;side+=2) {
            size_t expected_bytes=build_legal(board,(uint8_t)side,expected);
            if(!run_filter(cpu,&machine,board,(uint8_t)side,
                           expected,expected_bytes,position)) {
                z80ex_destroy(cpu);
                return 1;
            }
            ++tested;
        }
    }
    z80ex_destroy(cpu);
    printf("PASS: %u legal-filter cases (standard start + 64 seeded + 7 curated, both colours); black first-legal moves applied and no-move checkmate preserved\n",tested);
    return tested==CASE_COUNT?0:1;
}
