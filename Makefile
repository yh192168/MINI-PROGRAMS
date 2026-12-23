CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc

.PHONY: all test clean

all: mini-shogi

mini-shogi: src/main.c src/position.c src/movegen.c src/notation.c src/shogi.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/position.c src/movegen.c src/notation.c -o $@

test: mini-shogi tests/test.c src/position.c src/movegen.c src/notation.c src/shogi.h tests/protocol_test.sh
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test.c src/position.c src/movegen.c src/notation.c -o test-mini-shogi
	./test-mini-shogi
	sh tests/protocol_test.sh ./mini-shogi

clean:
	rm -f mini-shogi test-mini-shogi
