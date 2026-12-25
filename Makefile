CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc

.PHONY: all test size clean programs-test programs-build programs-size

all: mini-shogi

mini-shogi: src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/shogi.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/position.c src/movegen.c src/notation.c src/history.c -o $@

test: mini-shogi tests/test.c tests/history_test.c tests/rules_test.c src/position.c src/movegen.c src/notation.c src/history.c src/shogi.h tests/protocol_test.sh
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-mini-shogi
	./test-mini-shogi
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/history_test.c src/history.c src/position.c src/movegen.c -o test-history
	./test-history
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/rules_test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-rules
	./test-rules
	sh tests/protocol_test.sh ./mini-shogi

size:
	sh bench/measure-size.sh

programs-test:
	$(MAKE) -C programs test

programs-build:
	$(MAKE) -C programs build

programs-size:
	$(MAKE) -C programs size

clean:
	rm -f mini-shogi mini-shogi-tiny test-mini-shogi test-history test-rules
