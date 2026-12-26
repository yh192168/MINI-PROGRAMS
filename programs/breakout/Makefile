CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/breakout.c tests/test.c -o /tmp/mini-breakout-test
	/tmp/mini-breakout-test
