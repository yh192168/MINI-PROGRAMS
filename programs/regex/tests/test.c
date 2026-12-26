#include "../reference/regex.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(mini_regex_match("a*b","aaab"));
 assert(mini_regex_match("^a.*z$","abcz"));
 assert(mini_regex_match("c.t","cat"));
 assert(!mini_regex_match("^a$","ba"));
 assert(!mini_regex_match("^ab*$","ac"));
 puts("Regex matcher tests passed");return 0;
}
