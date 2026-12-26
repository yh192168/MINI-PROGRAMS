#include "../reference/chat.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    assert(!strcmp(chat_reply("HELLO there"),"Hello."));
    assert(!strcmp(chat_reply("what is your name?"),"I am MINI."));
    assert(!strcmp(chat_reply("help"),"Try: hello, name, help."));
    assert(!strcmp(chat_reply("unknown"),"I do not know yet."));
    puts("Tiny chatbot tests passed");
    return 0;
}
