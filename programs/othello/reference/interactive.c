#include "othello.h"
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

static void draw(const OthelloPosition *p) {
    puts("  a b c d e f g h");
    for (unsigned r=0;r<8;r++) {
        printf("%u ",8-r);
        for (unsigned c=0;c<8;c++) {
            unsigned s=r*8+c;
            uint64_t m=UINT64_C(1)<<s;
            putchar(p->black&m?'X':p->white&m?'O':'.');
            putchar(c==7?'\n':' ');
        }
    }
    printf("X:%u O:%u\n",othello_count(p,0),othello_count(p,1));
}

int main(void) {
    OthelloPosition p;
    char line[64];
    unsigned passes=0;
    othello_start(&p);
    puts("Othello: you are X; CPU is O. Enter a square such as d3.");
    puts("Enter q to quit.");
    while (!othello_game_over(&p)) {
        uint64_t moves=othello_legal_moves(&p,p.turn);
        draw(&p);
        if (!moves) {
            printf("%c passes.\n",p.turn?'O':'X');
            if (!othello_pass(&p)) return 2;
            if (++passes>2) return 2;
            continue;
        }
        passes=0;
        if (p.turn==1) {
            int m=othello_first_move(&p);
            if (m<0 || !othello_play(&p,(unsigned)m)) return 2;
            printf("CPU: %c%u\n",'a'+m%8,8-m/8);
            continue;
        }
        printf("Your move (X): ");
        if (!fgets(line,sizeof line,stdin)) return 0;
        if (line[0]=='q'||line[0]=='Q') return 0;
        if (line[0]<'a'||line[0]>'h'||line[1]<'1'||line[1]>'8') {
            puts("Invalid coordinate; use a1 through h8.");
            continue;
        }
        unsigned c=(unsigned)(line[0]-'a');
        unsigned r=8u-(unsigned)(line[1]-'0');
        unsigned s=r*8+c;
        if (!othello_play(&p,s)) {
            puts("Illegal move.");
            continue;
        }
    }
    draw(&p);
    unsigned x=othello_count(&p,0),o=othello_count(&p,1);
    printf("Game over. X=%u O=%u. ",x,o);
    puts(x>o?"You win.":x<o?"CPU wins.":"Draw.");
    return 0;
}
