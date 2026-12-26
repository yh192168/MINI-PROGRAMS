CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

.PHONY: all test clean
all: tetris

tetris: reference/tetris.c reference/main.c reference/tetris.h
	$(CC) $(CFLAGS) reference/tetris.c reference/main.c -o tetris

test: 
	$(CC) $(CFLAGS) reference/tetris.c tests/test.c -o /tmp/mini-tetris-test
	/tmp/mini-tetris-test

clean:
	rm -f tetris
