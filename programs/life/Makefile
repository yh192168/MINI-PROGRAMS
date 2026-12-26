CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/life.c tests/test.c -o /tmp/mini-life-test
	/tmp/mini-life-test
