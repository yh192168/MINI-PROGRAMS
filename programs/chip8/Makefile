CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/chip8.c tests/test.c -o /tmp/mini-chip8-test
	/tmp/mini-chip8-test
