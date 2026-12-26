#include "../reference/password.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    unsigned char r[]={0,61,62,123,124,185,186,247,248,255,1,2};
    char out[7];
    assert(password_generate(r,sizeof r,out,6));
    assert(strlen(out)==6);
    assert(out[0]=='A'&&out[1]=='9'&&out[2]=='a'&&out[3]=='9');
    assert(!password_generate(r,2,out,6));
    puts("Password generator tests passed");
    return 0;
}
