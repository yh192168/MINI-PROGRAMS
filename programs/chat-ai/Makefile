CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/chat.c tests/test.c -o /tmp/mini-chat-test
	/tmp/mini-chat-test
