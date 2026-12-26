#include "../reference/csv.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 char out[64];size_t n,u;
 const char *in="one,\"two,2\",\"say \"\"hi\"\"\"";
 assert(csv_parse_record(in,strlen(in),out,sizeof out,&n,&u));
 assert(n==3&&!strcmp(out,"one"));
 assert(!strcmp(out+4,"two,2"));
 assert(!strcmp(out+10,"say \"hi\""));
 assert(!csv_parse_record("\"bad\"x",6,out,sizeof out,&n,&u));
 puts("CSV parser tests passed");return 0;
}
