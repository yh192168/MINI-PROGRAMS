CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: all test
all:
	$(CC) $(CFLAGS) reference/ppm.c reference/main.c -o ppm-viewer
test:
	$(CC) $(CFLAGS) reference/ppm.c tests/test.c -o /tmp/mini-ppm-test
	/tmp/mini-ppm-test
