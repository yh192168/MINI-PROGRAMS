CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/base64.c tests/test.c -o /tmp/mini-base64-test
	/tmp/mini-base64-test
