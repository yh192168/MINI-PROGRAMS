CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/forth.c tests/test.c -o /tmp/mini-forth-test
	/tmp/mini-forth-test
