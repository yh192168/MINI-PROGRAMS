CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/gomoku.c tests/test.c -o /tmp/mini-gomoku-test
	/tmp/mini-gomoku-test
