CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/crc32.c tests/test.c -o /tmp/mini-crc32-test
	/tmp/mini-crc32-test
