CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test build size clean

build:
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o othello/reference/othello
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o chess/reference/chess
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o computer-game/pong/reference/pong

test:
	$(CC) $(CFLAGS) othello/reference/othello.c othello/tests/test.c -o /tmp/othello-test
	/tmp/othello-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/tests/test.c -o /tmp/chess-test
	/tmp/chess-test
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	$(CC) $(CFLAGS) othello/tiny/main.c -o /tmp/othello-tiny-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o /tmp/othello-reference-test
	python3 othello/tests/differential.py /tmp/othello-tiny-test
	python3 othello/tests/differential.py /tmp/othello-reference-test

size:
	./bench/measure-size.sh

clean:
	rm -f othello/reference/othello chess/reference/chess computer-game/pong/reference/pong
	rm -rf build/size
