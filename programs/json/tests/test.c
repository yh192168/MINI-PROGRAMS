#include "../reference/json.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 const char *good="{\"x\":[1,-2.5e+3,true,null,\"a\\n\"]}";
 const char *bad="{\"x\":01}";
 assert(json_valid(good,strlen(good)));
 assert(json_valid("[]",2));assert(json_valid("{}",2));
 assert(!json_valid(bad,strlen(bad)));
 assert(!json_valid("[1,]",4));assert(!json_valid("\"bad",4));
 puts("JSON validator tests passed");return 0;
}
