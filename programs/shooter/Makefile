CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/shooter.c tests/test.c -o /tmp/mini-shooter-test
	/tmp/mini-shooter-test
