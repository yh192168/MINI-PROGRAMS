CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/sudoku.c tests/test.c -o /tmp/mini-sudoku-test
	/tmp/mini-sudoku-test
