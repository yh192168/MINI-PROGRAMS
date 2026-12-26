CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/regex.c tests/test.c -o /tmp/mini-regex-test
	/tmp/mini-regex-test
