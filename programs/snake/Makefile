CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/snake.c tests/test.c -o /tmp/mini-snake-test
	/tmp/mini-snake-test
