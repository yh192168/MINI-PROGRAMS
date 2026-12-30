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
	-DMINI_SHOGI_ASSUME_MOVE_CAPACITY \
	-DSHOGI_MAX_MOVES=523
TERMINAL_LINK = -nostdlib -static -no-pie -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-x86_64.ld
TERMINAL_I386_FLAGS = $(TERMINAL_FLAGS) -march=i386 -DMINI_SHOGI_REPLY_PROMOTION_LOOP -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2 -DMINI_SHOGI_MOVE_PROMOTE_MID -DMINI_SHOGI_MAILBOX_LINEAR_INDEX -DMINI_SHOGI_GLYPH_FAST -DMINI_SHOGI_HAND_COUNTS_LT20 -fpack-struct -DMINI_SHOGI_PASS_INPUT_LENGTH -DMINI_SHOGI_LINE_N_LT_CAP_MINUS_ONE -DMINI_SHOGI_VALID_GLYPH_CODES -DMINI_SHOGI_REUSE_GLYPH_NAMES -DMINI_SHOGI_USE_GENERATED_MOVE_INPUT
TERMINAL_I386_LINK = -m32 -nostdlib -static -no-pie -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386.ld
TERMINAL_I386_OVERLAP_LINK = -m32 -nostdlib -static -no-pie -Wl,-e,_start \
	-Wl,--gc-sections -Wl,--build-id=none -Wl,-T,terminal/elf-i386-overlap-stage.ld

.PHONY: all test size clean terminal-build terminal-test terminal-size terminal-size-matrix terminal-build-i386 terminal-test-i386 terminal-size-i386 terminal-build-i386-overlap terminal-test-i386-overlap terminal-size-i386-overlap terminal-glyph-test terminal-hand-bound-test terminal-drop-parser-test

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

terminal-build: terminal/tiny_terminal.c terminal/start_compact.S src/position.c src/movegen.c src/shogi.h
	$(CC) $(CPPFLAGS) $(TERMINAL_FLAGS) $(TERMINAL_LINK) \
		terminal/tiny_terminal.c terminal/start_compact.S src/position.c src/movegen.c \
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

# Smaller 32-bit Linux ABI build. Requires GCC multilib headers/toolchain
# and an x86 Linux kernel with i386 compatibility when run on x86-64.
terminal-build-i386: terminal/tiny_terminal.c terminal/start_i386_noreturn.S src/position.c src/movegen.c src/shogi.h
	$(CC) -m32 $(CPPFLAGS) $(TERMINAL_I386_FLAGS) $(TERMINAL_I386_LINK) \
		terminal/tiny_terminal.c terminal/start_i386_noreturn.S src/position.c src/movegen.c \
		-o mini-shogi-terminal-i386

terminal-test-i386: terminal-build-i386
	test -z "$(nm -u mini-shogi-terminal-i386)"
	python3 terminal/test.py ./mini-shogi-terminal-i386
	cp mini-shogi-terminal-i386 mini-shogi-terminal-i386-stripped
	strip --strip-all mini-shogi-terminal-i386-stripped
	python3 terminal/minimize_elf32.py mini-shogi-terminal-i386-stripped
	python3 terminal/test.py ./mini-shogi-terminal-i386-stripped

terminal-size-i386: terminal-build-i386
	printf "unstripped bytes: "; wc -c < mini-shogi-terminal-i386
	cp mini-shogi-terminal-i386 mini-shogi-terminal-i386-stripped
	strip --strip-all mini-shogi-terminal-i386-stripped
	python3 terminal/minimize_elf32.py mini-shogi-terminal-i386-stripped
	python3 terminal/test.py ./mini-shogi-terminal-i386-stripped
	printf "stripped ELF32 bytes: "; wc -c < mini-shogi-terminal-i386-stripped
	sha256sum mini-shogi-terminal-i386-stripped

# Non-canonical Linux/i386 ELF variant: PHDR starts at file offset 32 and
# overlaps unused section-header fields. This is Linux-loader-specific.
terminal-build-i386-overlap: terminal/tiny_terminal.c terminal/start_i386_noreturn.S \
	terminal/elf-i386-overlap-stage.ld terminal/pack_overlapped_elf32.py \
	src/position.c src/movegen.c src/shogi.h
	@set -eu; \
	stage=mini-shogi-terminal-i386-overlap.stage; \
	raw=mini-shogi-terminal-i386-overlap.raw; \
	bin=mini-shogi-terminal-i386-overlap; \
	$(CC) -m32 $(CPPFLAGS) $(TERMINAL_I386_FLAGS) $(TERMINAL_I386_OVERLAP_LINK) \
		terminal/tiny_terminal.c terminal/start_i386_noreturn.S src/position.c src/movegen.c \
		-o $$stage; \
	test -z "$$(nm -u $$stage)"; \
	objcopy -O binary --gap-fill=0 $$stage $$raw; \
	entry=$$(nm -n $$stage | awk '$$3 == "_start" { print "0x" $$1; exit }'); \
	bss_end=$$(nm -n $$stage | awk '$$3 == "__bss_end" { print "0x" $$1; exit }'); \
	test -n "$$entry" && test -n "$$bss_end"; \
	python3 terminal/pack_overlapped_elf32.py $$raw $$entry $$bss_end $$bin

terminal-test-i386-overlap: terminal-build-i386-overlap
	python3 terminal/test.py ./mini-shogi-terminal-i386-overlap

terminal-size-i386-overlap: terminal-test-i386-overlap
	printf "overlapped ELF32 bytes: "; wc -c < mini-shogi-terminal-i386-overlap
	sha256sum mini-shogi-terminal-i386-overlap

# Test the standard-start hand-count upper bound before using the fast formatter.
terminal-hand-bound-test: terminal/hand_bound_test.c terminal/hand_bound_test.py terminal/tiny_terminal.c src/position.c src/movegen.c src/shogi.h
	$(CC) $(CPPFLAGS) -std=c11 -O2 -DMINI_SHOGI_HAND_COUNTS_LT20 \
		terminal/hand_bound_test.c src/position.c src/movegen.c \
		-o mini-shogi-hand-bound-test
	python3 terminal/hand_bound_test.py ./mini-shogi-hand-bound-test

# Verify the glyph mapping for every piece code reachable from standard-start play.
terminal-glyph-test: terminal/glyph_test.c terminal/tiny_terminal.c src/shogi.h
	$(CC) $(CPPFLAGS) -std=c11 -O2 -ffunction-sections -fdata-sections \
		-Wl,--gc-sections terminal/glyph_test.c -o mini-shogi-glyph-test
	./mini-shogi-glyph-test

# Verify terminal input parsing for all seven legal drop-piece letters.
terminal-drop-parser-test: terminal/drop_parser_test.c terminal/tiny_terminal.c src/position.c src/movegen.c src/shogi.h
	$(CC) $(CPPFLAGS) -std=c11 -O2 -ffunction-sections -fdata-sections \
		-Wl,--gc-sections terminal/drop_parser_test.c src/position.c src/movegen.c \
		-o mini-shogi-drop-parser-test
	./mini-shogi-drop-parser-test

size:
	sh bench/measure-size.sh

clean:
	rm -f mini-shogi mini-shogi-tiny mini-shogi-terminal mini-shogi-terminal-stripped \
		mini-shogi-terminal-i386 mini-shogi-terminal-i386-stripped mini-shogi-terminal-i386-overlap \
		mini-shogi-terminal-i386-overlap.stage mini-shogi-terminal-i386-overlap.raw \
		mini-shogi-hand-bound-test mini-shogi-glyph-test mini-shogi-drop-parser-test test-mini-shogi test-history test-rules
