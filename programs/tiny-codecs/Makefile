CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/codec.c tests/test.c -o /tmp/mini-tiny-codecs-test
	/tmp/mini-tiny-codecs-test
