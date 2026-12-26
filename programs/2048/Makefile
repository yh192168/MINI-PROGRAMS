CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/game.c tests/test.c -o /tmp/mini-2048-test
	/tmp/mini-2048-test
