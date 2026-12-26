CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/typing.c tests/test.c -o /tmp/mini-typing-test
	/tmp/mini-typing-test
