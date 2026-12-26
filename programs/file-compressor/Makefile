CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/rle.c tests/test.c -o /tmp/mini-rle-test
	/tmp/mini-rle-test
