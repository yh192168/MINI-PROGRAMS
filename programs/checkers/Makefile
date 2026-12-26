CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/checkers.c tests/test.c -o /tmp/mini-checkers-test
	/tmp/mini-checkers-test
