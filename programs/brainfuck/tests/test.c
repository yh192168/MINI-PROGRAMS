#include "../reference/bf.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 unsigned char tape[32],out[8];size_t n=0;
 const char *code="++++++++[>++++++++<-]>+.";
 assert(bf_run(code,24,tape,sizeof tape,NULL,0,out,sizeof out,&n,10000));
 assert(n==1&&out[0]=='A');
 assert(!bf_run("]",1,tape,sizeof tape,NULL,0,out,sizeof out,&n,100));
 assert(!bf_run("<",1,tape,sizeof tape,NULL,0,out,sizeof out,&n,100));
 puts("Brainfuck interpreter tests passed");return 0;
}
