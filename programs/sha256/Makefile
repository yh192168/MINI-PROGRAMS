CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/sha256.c tests/test.c -o /tmp/mini-sha256-test
	/tmp/mini-sha256-test
