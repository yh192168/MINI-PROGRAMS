CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc
CPPFLAGS += -DMINI_SHOGI_USE_SEARCH

.PHONY: all test size clean

all: mini-shogi

mini-shogi: src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c src/shogi.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c -o $@

test: mini-shogi tests/test.c tests/history_test.c tests/rules_test.c tests/search_test.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c src/shogi.h tests/protocol_test.sh
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-mini-shogi
	./test-mini-shogi
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/history_test.c src/history.c src/position.c src/movegen.c -o test-history
	./test-history
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/rules_test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-rules
	./test-rules
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/search_test.c src/search.c src/position.c src/movegen.c src/notation.c src/history.c -o test-search
	./test-search
	sh tests/protocol_test.sh ./mini-shogi

size:
	sh bench/measure-size.sh

clean:
	rm -f mini-shogi mini-shogi-tiny test-mini-shogi test-history test-rules test-search

