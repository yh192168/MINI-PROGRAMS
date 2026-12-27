CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Isrc

TERMINAL_FLAGS = -std=c11 -Oz -flto -fno-jump-tables -fno-tree-dominator-opts -fno-tree-tail-merge -fomit-frame-pointer \
	-fno-ident -fvisibility=hidden -Wall -Wextra -Wpedantic \
	-ffreestanding -fno-builtin -fno-pie -fno-stack-protector \
	-fno-unwind-tables -fno-asynchronous-unwind-tables \
	-ffunction-sections -fdata-sections \
	-DMINI_SHOGI_MAILBOX -DMINI_SHOGI_MAILBOX_SHARED_DIRS \
	-DMINI_SHOGI_NO_MOVE_NUMBER -DMINI_SHOGI_PACKED_MOVE -DMINI_SHOGI_ZERO_INIT_POSITION \
	-DMINI_SHOGI_TRUST_GENERATED_MOVES \
	-DMINI_SHOGI_FIRST_LEGAL_ACTION \
	-DSHOGI_MAX_MOVES=523
TERMINAL_LINK = -nostdlib -static -no-pie -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-x86_64.ld
TERMINAL32_FLAGS = $(TERMINAL_FLAGS) -m32 -march=i386
TERMINAL32_LINK = -m32 -nostdlib -static -no-pie -Wl,-m,elf_i386 -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld

.PHONY: all test size clean terminal-build terminal-test terminal-size terminal-size-matrix terminal32-build terminal32-test terminal32-size terminal32-size-matrix mailbox10-differential-test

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

terminal32-build: terminal/tiny_terminal.c terminal/start32.S terminal/elf-i386.ld src/position.c src/movegen.c src/shogi.h
	$(CC) $(CPPFLAGS) $(TERMINAL32_FLAGS) $(TERMINAL32_LINK) \
		terminal/tiny_terminal.c terminal/start32.S src/position.c src/movegen.c \
		-o mini-shogi-terminal32

terminal32-test: terminal32-build
	test -z "$(nm -u mini-shogi-terminal32)"
	python3 terminal/test.py ./mini-shogi-terminal32
	cp mini-shogi-terminal32 mini-shogi-terminal32-stripped
	strip --strip-all mini-shogi-terminal32-stripped
	python3 terminal/test.py ./mini-shogi-terminal32-stripped

terminal32-size: terminal32-build
	cp mini-shogi-terminal32 mini-shogi-terminal32-stripped
	strip --strip-all mini-shogi-terminal32-stripped
	python3 terminal/minimize_elf32.py mini-shogi-terminal32-stripped
	python3 terminal/test.py ./mini-shogi-terminal32-stripped
	printf "stripped ELF32 bytes: "; wc -c < mini-shogi-terminal32-stripped
	sha256sum mini-shogi-terminal32-stripped

terminal32-size-matrix:
	bash terminal/size-matrix32.sh

terminal-size-matrix:
	bash terminal/size-matrix.sh

mailbox10-differential-test:
	CC="$(CC)" sh tests/mailbox10_differential.sh

size:
	sh bench/measure-size.sh

clean:
	rm -f mini-shogi mini-shogi-tiny mini-shogi-terminal mini-shogi-terminal-stripped mini-shogi-terminal32 mini-shogi-terminal32-stripped test-mini-shogi test-history test-rules
	rm -rf build/terminal-matrix build/terminal32-matrix
