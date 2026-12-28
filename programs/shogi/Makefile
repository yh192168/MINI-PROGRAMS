CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc

TERMINAL_FLAGS = -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer \
	-fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
	-ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
	-fno-unwind-tables -fno-asynchronous-unwind-tables \
	-ffunction-sections -fdata-sections \
	-DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
	-DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
	-DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
	-DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DMINI_SHOGI_STATIC_ZERO_POSITION \
	-DMINI_SHOGI_DIRECT_REPLY_APPLY -DMINI_SHOGI_REUSE_MOVE_DROP_BUFFER \
	-DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523
TERMINAL_LINK = -nostdlib -static -no-pie -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-x86_64.ld

.PHONY: all test size clean terminal-build terminal-test terminal-size terminal-size-matrix terminal-i386-build terminal-i386-test terminal-dos16-build terminal-dos16-host-build terminal-dos16-test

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

terminal-build: terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c src/shogi.h
	$(CC) $(CPPFLAGS) $(TERMINAL_FLAGS) $(TERMINAL_LINK) \
		terminal/tiny_terminal.c terminal/start.S src/position.c src/movegen.c \
		-o mini-shogi-terminal

terminal-test: terminal-build
	test -z "$(nm -u mini-shogi-terminal)"
	python3 terminal/test.py ./mini-shogi-terminal
	cp mini-shogi-terminal mini-shogi-terminal-stripped
	strip --strip-all mini-shogi-terminal-stripped
	python3 terminal/test.py ./mini-shogi-terminal-stripped

terminal-size: terminal-build
	printf "unstripped bytes: "; wc -c < mini-shogi-terminal
	cp mini-shogi-terminal mini-shogi-terminal-stripped
	strip --strip-all mini-shogi-terminal-stripped
	python3 ../othello/tiny/minimize_elf.py mini-shogi-terminal-stripped
	python3 terminal/test.py ./mini-shogi-terminal-stripped
	printf "stripped ELF bytes: "; wc -c < mini-shogi-terminal-stripped
	sha256sum mini-shogi-terminal-stripped

terminal-size-matrix:
	bash terminal/size-matrix.sh

terminal-i386-build:
	sh terminal/build-i386.sh

terminal-i386-test: terminal-i386-build
	python3 terminal/test.py ./mini-shogi-terminal-i386

terminal-dos16-build:
	sh terminal/build-dos16.sh

terminal-dos16-host-build:
	$(CC) -std=c11 -O2 -fno-builtin $(CPPFLAGS) \
		-DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
		-DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE \
		-DMINI_SHOGI_TRUST_GENERATED_MOVES -DMINI_SHOGI_SHARE_MOVE_SEARCH \
		-DMINI_SHOGI_ASSUME_MOVE_CAPACITY -DSHOGI_MAX_BOARD_MOVES=308 -DSHOGI_MAX_DROP_MOVES=523 -DSHOGI_MAX_MOVES=523 \
		terminal/host_main.c terminal/tiny_terminal.c src/position.c src/movegen.c \
		-o mini-shogi-terminal-host

terminal-dos16-test: terminal-dos16-build terminal-dos16-host-build
	python3 terminal/test-dos16.py ./mini-shogi-terminal-dos16.com ./mini-shogi-terminal-host

size:
	sh bench/measure-size.sh

clean:
	rm -f mini-shogi mini-shogi-tiny mini-shogi-terminal mini-shogi-terminal-stripped test-mini-shogi test-history test-rules mini-shogi-terminal-i386 mini-shogi-terminal-dos16.com mini-shogi-terminal-host
