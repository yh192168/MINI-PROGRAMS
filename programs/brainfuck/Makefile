CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/bf.c tests/test.c -o /tmp/mini-bf-test
	/tmp/mini-bf-test
