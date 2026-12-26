CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/nim.c tests/test.c -o /tmp/mini-nim-test
	/tmp/mini-nim-test
