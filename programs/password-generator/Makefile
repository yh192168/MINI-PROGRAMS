CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/password.c tests/test.c -o /tmp/mini-password-test
	/tmp/mini-password-test
