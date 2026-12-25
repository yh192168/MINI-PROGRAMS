CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc

.PHONY: all test weak weak-test size clean

all: mini-shogi

mini-shogi: src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/shogi.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/position.c src/movegen.c src/notation.c src/history.c -o $@

# The default engine deliberately uses the first legal move: strength is not
# part of the tiny-player objective. Keep the larger search build optional.
mini-shogi-search: src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c src/shogi.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -DMINI_SHOGI_USE_SEARCH src/main.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c -o $@

weak: mini-shogi

weak-test: mini-shogi
	sh tests/weak_profile_test.sh ./mini-shogi

test: mini-shogi mini-shogi-search tests/test.c tests/history_test.c tests/rules_test.c tests/search_test.c src/position.c src/movegen.c src/notation.c src/history.c src/search.c src/shogi.h tests/protocol_test.sh tests/weak_profile_test.sh tests/search_profile_test.sh
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-mini-shogi
	./test-mini-shogi
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/history_test.c src/history.c src/position.c src/movegen.c -o test-history
	./test-history
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/rules_test.c src/position.c src/movegen.c src/notation.c src/history.c -o test-rules
	./test-rules
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/search_test.c src/search.c src/position.c src/movegen.c src/notation.c src/history.c -o test-search
	./test-search
	sh tests/protocol_test.sh ./mini-shogi
	sh tests/weak_profile_test.sh ./mini-shogi
	sh tests/search_profile_test.sh ./mini-shogi-search

size:
	sh bench/measure-size.sh

clean:
	rm -f mini-shogi mini-shogi-search mini-shogi-tiny test-mini-shogi test-history test-rules test-search

