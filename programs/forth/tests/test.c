#include "../reference/forth.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 int st[16],out[8];size_t d,n;
 const char *program="2 3 + DUP * .";
 assert(forth_run(program,strlen(program),st,16,&d,out,8,&n));
 assert(n==1&&out[0]==25&&d==0);
 assert(forth_run("9 2 / .",7,st,16,&d,out,8,&n)&&out[0]==4);
 assert(!forth_run("1 0 /",5,st,16,&d,out,8,&n));
 puts("Tiny Forth tests passed");return 0;
}
