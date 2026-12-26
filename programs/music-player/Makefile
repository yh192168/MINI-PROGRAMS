CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/music.c tests/test.c -o /tmp/mini-music-test
	/tmp/mini-music-test
