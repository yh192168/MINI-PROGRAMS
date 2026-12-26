CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/mines.c tests/test.c -o /tmp/mini-mines-test
	/tmp/mini-mines-test
