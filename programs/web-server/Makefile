CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: all test
all:
	$(CC) $(CFLAGS) reference/server.c -o server
test:
	$(CC) $(CFLAGS) reference/server.c -o /tmp/mini-http-server
	python3 tests/test.py /tmp/mini-http-server
