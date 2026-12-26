CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/maze.c tests/test.c -o /tmp/mini-maze-test
	/tmp/mini-maze-test
