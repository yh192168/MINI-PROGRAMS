CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test build size clean shogi-test shogi-build shogi-size othello-build othello-play-build othello-play-test othello-binary-build othello-binary-test othello-binary-size othello-dos-game-build othello-dos-game-test chess-build pong-build pong-tiny-build pong-tiny-test pong-size tetris-build tetris-test tetris-tiny-build tetris-tiny-test tetris-size calculator-build ttt-build ttt-tiny-build ttt-test nim-build nim-tiny-build nim-test connect-four-build connect-four-tiny-build connect-four-test life-build life-tiny-build life-stream-build life-test maze-build maze-tiny-build maze-test typing-build typing-tiny-build typing-stream-build typing-test sudoku-build sudoku-tiny-build sudoku-mrv-build sudoku-test password-build password-tiny-build password-test file-compressor-build file-compressor-tiny-build file-compressor-test web-server-build web-server-tiny-build web-server-test standalone-build standalone-test standalone-size standalone-clean

shogi-build:
	$(MAKE) -C shogi all

shogi-test:
	$(MAKE) -C shogi test

shogi-size:
	$(MAKE) -C shogi size

othello-build:
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o othello/reference/othello

othello-play-build:
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/interactive.c -o othello/reference/othello-play

othello-play-test: othello-play-build
	python3 othello/tests/interactive_test.py ./othello/reference/othello-play

OTHELLO_BINARY_COMMON = -std=c11 -Oz -flto -fno-jump-tables -DOTHELLO_TABLE_SHIFT -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
OTHELLO_BINARY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

othello-binary-build:
	mkdir -p build
	$(CC) $(OTHELLO_BINARY_COMMON) $(OTHELLO_BINARY_LINK) othello/tiny/linux_binary.c -o build/othello-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/othello-linux-x86_64

othello-binary-test: othello-binary-build
	nm -u build/othello-linux-x86_64 > /tmp/othello-binary.undefined
	test ! -s /tmp/othello-binary.undefined
	python3 othello/tests/binary_differential.py build/othello-linux-x86_64

othello-binary-size: othello-binary-test
	printf "Othello binary-protocol ELF bytes: "; wc -c < build/othello-linux-x86_64
	sha256sum build/othello-linux-x86_64

othello-dos-game-build:
	sh othello/dos8086/build-game.sh build/othello-game-v1.com

othello-dos-game-test: othello-dos-game-build
	sh othello/dos8086/build-game-test.sh build/othello-game-test.com
	python3 othello/tests/dos8086_game_test.py build/othello-game-test.com

chess-build:
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o chess/reference/chess

pong-build:
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o computer-game/pong/reference/pong

PONG_TINY_COMMON = -std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
PONG_TINY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

pong-tiny-build:
	mkdir -p build
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE -DPONG_ROW_DRAW $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/pong-linux-x86_64

pong-tiny-test: pong-tiny-build
	$(CC) $(CFLAGS) -DPONG_TINY_STATE computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	python3 computer-game/pong/tests/tiny_terminal_test.py build/pong-linux-x86_64
	nm -u build/pong-linux-x86_64 > /tmp/pong-tiny.undefined
	test ! -s /tmp/pong-tiny.undefined

pong-size:
	mkdir -p build/pong-size
	$(CC) $(PONG_TINY_COMMON) -Os -flto -fno-jump-tables $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-os
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-oz
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-oz-noinline
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-single-io
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-packed-state
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-sse
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-tree-loop-vectorize -fno-tree-slp-vectorize -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-vectorize
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-unroll-loops -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-unroll
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-ipa-cp-clone -fno-partial-inlining -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-ipa-clone
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-ipa-sra -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-ipa-sra
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-tree-tail-merge -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-tail-merge
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-tree-dominator-opts -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-dominator
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-tree-loop-distribute-patterns -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-loop-patterns
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-gcse -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-gcse
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-early-inlining -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-early-inline
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-functions -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-inline-functions
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-ipa-cp -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-no-ipa-cp
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -flto-partition=one -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-lto-one
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE -DPONG_ROW_DRAW $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-row-draw
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -DPONG_TINY_PROFILE -DPONG_ROW_DRAW $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-row-draw-nojt
	@for candidate in build/pong-size/*; do \
		python3 othello/tiny/minimize_elf.py "$$candidate" || exit 1; \
		python3 computer-game/pong/tests/tiny_terminal_test.py "$$candidate" || exit 1; \
		nm -u "$$candidate" > /tmp/pong-size.undefined; test ! -s /tmp/pong-size.undefined || exit 1; \
	done
	wc -c build/pong-size/*
	sha256sum build/pong-size/*

tetris-build:
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/reference/main.c -o computer-game/tetris/reference/tetris

TETRIS_TINY_COMMON = -std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
TETRIS_TINY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

tetris-tiny-build:
	mkdir -p build
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-tree-dominator-opts -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/tetris-linux-x86_64

tetris-tiny-test: tetris-test tetris-tiny-build
	$(CC) $(CFLAGS) -DTETRIS_PACKED_BOARD computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-packed-test
	/tmp/tetris-packed-test
	python3 computer-game/tetris/tests/tiny_terminal_test.py build/tetris-linux-x86_64
	nm -u build/tetris-linux-x86_64 > /tmp/build-tetris-linux-x86_64.undefined
	test ! -s /tmp/build-tetris-linux-x86_64.undefined

tetris-size:
	mkdir -p build/tetris-size
	rm -f build/tetris-size/*
	$(CC) $(TETRIS_TINY_COMMON) -Os -flto $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-os
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-oz
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-oz-noinline
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE -DTETRIS_TINY_STATE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-state
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -DTETRIS_TINY_PROFILE -DTETRIS_TINY_STATE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-state-noinline
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-no-sse
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-sse
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-ipa-cp -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-ipa-cp
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-ipa-sra -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-ipa-sra
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-early-inlining -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-early-inline
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-inline-functions -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-inline-functions
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-gcse -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-gcse
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-tree-tail-merge -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-tail-merge
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-tree-dominator-opts -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-dominator
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-tree-loop-distribute-patterns -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-loop-patterns
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-ipa-cp-clone -fno-partial-inlining -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-no-ipa-clone
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -flto-partition=one -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-packed-board-lto-one
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_ROW_RENDER $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-row-render
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_ROW_RENDER $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-row-render-noinline
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_ROW_RENDER $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-row-render-no-sse
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_PACKED_FAST_FITS $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-fast-fits
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_PACKED_FAST_FITS $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-fast-fits-no-sse
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_PACKED_FAST_FITS -DTETRIS_ROW_RENDER $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-fast-fits-row-render
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-noinline
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-tree-loop-vectorize -fno-tree-slp-vectorize -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-no-vectorize
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-unroll-loops -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-no-unroll
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-ipa-cp-clone -fno-partial-inlining -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-no-ipa-clone
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-ipa-sra -DTETRIS_TINY_PROFILE $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-profile-no-ipa-sra
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_TINY_STATE computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-profile-test
	/tmp/tetris-profile-test
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-packed-test
	/tmp/tetris-packed-test
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_TINY_STATE computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-packed-state-test
	/tmp/tetris-packed-state-test
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_ROW_RENDER computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-row-render-test
	/tmp/tetris-row-render-test
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_PACKED_FAST_FITS computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-fast-fits-test
	/tmp/tetris-fast-fits-test
	$(CC) $(CFLAGS) -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD -DTETRIS_PACKED_FAST_FITS -DTETRIS_ROW_RENDER computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-fast-fits-row-test
	/tmp/tetris-fast-fits-row-test
	@for candidate in build/tetris-size/*; do \
		python3 othello/tiny/minimize_elf.py "$$candidate" || exit 1; \
		python3 computer-game/tetris/tests/tiny_terminal_test.py "$$candidate" || exit 1; \
		nm -u "$$candidate" > /tmp/tetris-size.undefined; test ! -s /tmp/tetris-size.undefined || exit 1; \
	done
	wc -c build/tetris-size/tetris-*
	sha256sum build/tetris-size/tetris-*

MINI_TINY_COMMON = -std=c11 -Oz -flto -fno-inline-small-functions -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
MINI_TINY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

ttt-build: ttt-tiny-build
ttt-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) tic-tac-toe/reference/tic_tac_toe.c tic-tac-toe/tiny/linux_x86_64.c -o build/tic-tac-toe-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/tic-tac-toe-linux-x86_64
ttt-test: ttt-tiny-build
	$(CC) $(CFLAGS) tic-tac-toe/reference/tic_tac_toe.c tic-tac-toe/tests/test.c -o /tmp/ttt-test
	/tmp/ttt-test
	python3 tic-tac-toe/tests/tiny_protocol_test.py build/tic-tac-toe-linux-x86_64
	nm -u build/tic-tac-toe-linux-x86_64 > /tmp/ttt-tiny.undefined
	test ! -s /tmp/ttt-tiny.undefined

nim-build: nim-tiny-build
nim-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) nim/reference/nim.c nim/tiny/linux_x86_64.c -o build/nim-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/nim-linux-x86_64
nim-test: nim-tiny-build
	$(CC) $(CFLAGS) nim/reference/nim.c nim/tests/test.c -o /tmp/nim-test
	/tmp/nim-test
	python3 nim/tests/tiny_protocol_test.py build/nim-linux-x86_64
	nm -u build/nim-linux-x86_64 > /tmp/nim-tiny.undefined
	test ! -s /tmp/nim-tiny.undefined

connect-four-build: connect-four-tiny-build
connect-four-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) connect-four/reference/connect_four.c connect-four/tiny/linux_x86_64.c -o build/connect-four-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/connect-four-linux-x86_64
connect-four-test: connect-four-tiny-build
	$(CC) $(CFLAGS) connect-four/reference/connect_four.c connect-four/tests/test.c -o /tmp/connect-four-test
	/tmp/connect-four-test
	python3 connect-four/tests/tiny_protocol_test.py build/connect-four-linux-x86_64
	nm -u build/connect-four-linux-x86_64 > /tmp/connect-four-tiny.undefined
	test ! -s /tmp/connect-four-tiny.undefined

life-build: life-tiny-build life-stream-build
life-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) life/reference/life.c life/experiments/single_io_main.c -o build/life-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/life-linux-x86_64
life-stream-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) life/reference/life.c life/tiny/linux_x86_64.c -o build/life-stream-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/life-stream-linux-x86_64
life-test: life-tiny-build life-stream-build
	$(CC) $(CFLAGS) life/reference/life.c life/tests/test.c -o /tmp/life-test
	/tmp/life-test
	python3 life/tests/tiny_protocol_test.py build/life-linux-x86_64
	python3 life/tests/tiny_protocol_test.py build/life-stream-linux-x86_64
	nm -u build/life-linux-x86_64 > /tmp/life-tiny.undefined
	test ! -s /tmp/life-tiny.undefined
	nm -u build/life-stream-linux-x86_64 > /tmp/life-stream.undefined
	test ! -s /tmp/life-stream.undefined

maze-build: maze-tiny-build
MAZE_TINY_COMMON = $(filter-out -fno-inline-small-functions,$(MINI_TINY_COMMON))
maze-tiny-build:
	mkdir -p build
	$(CC) $(MAZE_TINY_COMMON) $(MINI_TINY_LINK) maze/reference/maze.c maze/tiny/linux_x86_64.c -o build/maze-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/maze-linux-x86_64
maze-test: maze-tiny-build
	$(CC) $(CFLAGS) maze/reference/maze.c maze/tests/test.c -o /tmp/maze-test
	/tmp/maze-test
	python3 maze/tests/tiny_protocol_test.py build/maze-linux-x86_64
	nm -u build/maze-linux-x86_64 > /tmp/maze-tiny.undefined
	test ! -s /tmp/maze-tiny.undefined

typing-build: typing-tiny-build typing-stream-build
typing-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) typing-game/reference/typing.c typing-game/experiments/short_io_main.c -o build/typing-game-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/typing-game-linux-x86_64
typing-stream-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) typing-game/reference/typing.c typing-game/tiny/linux_x86_64.c -o build/typing-game-stream-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/typing-game-stream-linux-x86_64
typing-test: typing-tiny-build typing-stream-build
	$(CC) $(CFLAGS) typing-game/reference/typing.c typing-game/tests/test.c -o /tmp/typing-test
	/tmp/typing-test
	python3 typing-game/tests/tiny_protocol_test.py build/typing-game-linux-x86_64
	python3 typing-game/tests/tiny_protocol_test.py build/typing-game-stream-linux-x86_64
	nm -u build/typing-game-linux-x86_64 > /tmp/typing-tiny.undefined
	test ! -s /tmp/typing-tiny.undefined
	nm -u build/typing-game-stream-linux-x86_64 > /tmp/typing-stream.undefined
	test ! -s /tmp/typing-stream.undefined

sudoku-build: sudoku-tiny-build sudoku-mrv-build
sudoku-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) -DSUDOKU_FIRST_EMPTY $(MINI_TINY_LINK) sudoku/reference/sudoku.c sudoku/tiny/linux_x86_64.c -o build/sudoku-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/sudoku-linux-x86_64
sudoku-mrv-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) sudoku/reference/sudoku.c sudoku/tiny/linux_x86_64.c -o build/sudoku-mrv-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/sudoku-mrv-linux-x86_64
sudoku-test: sudoku-tiny-build sudoku-mrv-build
	$(CC) $(CFLAGS) sudoku/reference/sudoku.c sudoku/tests/test.c -o /tmp/sudoku-test
	/tmp/sudoku-test
	python3 sudoku/tests/tiny_protocol_test.py build/sudoku-linux-x86_64
	python3 sudoku/tests/tiny_protocol_test.py build/sudoku-mrv-linux-x86_64
	nm -u build/sudoku-linux-x86_64 > /tmp/sudoku-tiny.undefined
	test ! -s /tmp/sudoku-tiny.undefined
	nm -u build/sudoku-mrv-linux-x86_64 > /tmp/sudoku-mrv.undefined
	test ! -s /tmp/sudoku-mrv.undefined

password-build: password-tiny-build
password-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) password-generator/reference/password.c password-generator/tiny/linux_x86_64.c -o build/password-generator-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/password-generator-linux-x86_64
password-test: password-tiny-build
	$(CC) $(CFLAGS) password-generator/reference/password.c password-generator/tests/test.c -o /tmp/password-test
	/tmp/password-test
	python3 password-generator/tests/tiny_protocol_test.py build/password-generator-linux-x86_64
	nm -u build/password-generator-linux-x86_64 > /tmp/password-tiny.undefined
	test ! -s /tmp/password-tiny.undefined

file-compressor-build: file-compressor-tiny-build
file-compressor-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) file-compressor/reference/rle.c file-compressor/tiny/linux_x86_64.c -o build/file-compressor-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/file-compressor-linux-x86_64
file-compressor-test: file-compressor-tiny-build
	$(CC) $(CFLAGS) file-compressor/reference/rle.c file-compressor/tests/test.c -o /tmp/file-compressor-test
	/tmp/file-compressor-test
	python3 file-compressor/tests/tiny_protocol_test.py build/file-compressor-linux-x86_64
	nm -u build/file-compressor-linux-x86_64 > /tmp/file-compressor-tiny.undefined
	test ! -s /tmp/file-compressor-tiny.undefined

web-server-build: web-server-tiny-build
web-server-tiny-build:
	mkdir -p build
	$(CC) $(MINI_TINY_COMMON) $(MINI_TINY_LINK) web-server/reference/http_server.c web-server/tiny/linux_x86_64.c -o build/web-server-linux-x86_64
	python3 othello/tiny/minimize_elf.py build/web-server-linux-x86_64
web-server-test: web-server-tiny-build
	$(CC) $(CFLAGS) web-server/reference/http_server.c web-server/tests/test.c -o /tmp/web-server-test
	/tmp/web-server-test
	python3 web-server/tests/tiny_protocol_test.py build/web-server-linux-x86_64
	nm -u build/web-server-linux-x86_64 > /tmp/web-server-tiny.undefined
	test ! -s /tmp/web-server-tiny.undefined

calculator-build:
	mkdir -p build
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s calculator/tiny/linux_x86_64.c -o build/calculator-linux-x86_64

build: shogi-build othello-build othello-play-build othello-binary-build chess-build pong-build pong-tiny-build tetris-build tetris-tiny-build calculator-build ttt-tiny-build nim-tiny-build connect-four-tiny-build life-tiny-build life-stream-build maze-tiny-build typing-tiny-build typing-stream-build sudoku-tiny-build sudoku-mrv-build password-tiny-build file-compressor-tiny-build web-server-tiny-build

tetris-test:
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-test
	/tmp/tetris-test

test: shogi-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/tests/test.c -o /tmp/othello-test
	/tmp/othello-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/tests/test.c -o /tmp/chess-test
	/tmp/chess-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o /tmp/chess-reference-test
	$(CC) -std=c11 -Oz -flto -DCHESS_TINY_PROFILE -fno-jump-tables -fomit-frame-pointer -fvisibility=hidden -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s chess/reference/chess.c chess/tiny/linux_x86_64.c -o /tmp/chess-linux-tiny-test
	python3 othello/tiny/minimize_elf.py /tmp/chess-linux-tiny-test
	python3 chess/tests/tiny_protocol_test.py /tmp/chess-linux-tiny-test /tmp/chess-reference-test
	nm -u /tmp/chess-linux-tiny-test > /tmp/-tmp-chess-linux-tiny-test.undefined
	test ! -s /tmp/-tmp-chess-linux-tiny-test.undefined
	$(MAKE) tetris-tiny-test
	$(MAKE) ttt-test
	$(MAKE) nim-test
	$(MAKE) connect-four-test
	$(MAKE) life-test
	$(MAKE) maze-test
	$(MAKE) typing-test
	$(MAKE) sudoku-test
	$(MAKE) password-test
	$(MAKE) file-compressor-test
	$(MAKE) web-server-test
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o /tmp/pong-reference-test
	python3 computer-game/pong/tests/reference_terminal_test.py pong /tmp/pong-reference-test
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/reference/main.c -o /tmp/tetris-reference-test
	python3 computer-game/tetris/tests/reference_terminal_test.py tetris /tmp/tetris-reference-test
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	$(CC) -std=c11 -Oz -flto -fno-inline-small-functions -fno-jump-tables -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE -DPONG_TINY_STATE -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o /tmp/pong-linux-tiny-test
	python3 computer-game/pong/tests/tiny_terminal_test.py /tmp/pong-linux-tiny-test
	nm -u /tmp/pong-linux-tiny-test > /tmp/-tmp-pong-linux-tiny-test.undefined
	test ! -s /tmp/-tmp-pong-linux-tiny-test.undefined
	$(CC) $(CFLAGS) othello/tiny/main.c -o /tmp/othello-tiny-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o /tmp/othello-reference-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_x86_64.c -o /tmp/othello-linux-tiny-test
	python3 othello/tests/differential.py /tmp/othello-tiny-test
	python3 othello/tests/differential.py /tmp/othello-reference-test
	python3 othello/tests/differential.py /tmp/othello-linux-tiny-test
	$(MAKE) othello-binary-size
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s calculator/tiny/linux_x86_64.c -o /tmp/calculator-linux-tiny-test
	python3 calculator/tests/test.py /tmp/calculator-linux-tiny-test
	nm -u /tmp/calculator-linux-tiny-test > /tmp/-tmp-calculator-linux-tiny-test.undefined
	test ! -s /tmp/-tmp-calculator-linux-tiny-test.undefined
	printf "Calculator freestanding ELF bytes: "; wc -c < /tmp/calculator-linux-tiny-test
	sha256sum /tmp/calculator-linux-tiny-test

size: shogi-size
	sh ./bench/measure-size.sh

clean:
	$(MAKE) -C shogi clean
	rm -f othello/reference/othello othello/reference/othello-play chess/reference/chess computer-game/pong/reference/pong computer-game/tetris/reference/tetris
	rm -f build/othello-game-v1.com build/othello-game-test.com build/calculator-linux-x86_64 build/pong-linux-x86_64 build/tetris-linux-x86_64 build/tic-tac-toe-linux-x86_64 build/nim-linux-x86_64 build/connect-four-linux-x86_64 build/life-linux-x86_64 build/life-stream-linux-x86_64 build/maze-linux-x86_64 build/typing-game-linux-x86_64 build/typing-game-stream-linux-x86_64 build/sudoku-linux-x86_64 build/sudoku-mrv-linux-x86_64 build/password-generator-linux-x86_64 build/file-compressor-linux-x86_64 build/web-server-linux-x86_64
	rm -rf build/pong-size build/tetris-size
	$(MAKE) -C standalone-executable clean
	rm -rf build/size

standalone-build:
	$(MAKE) -C standalone-executable build

standalone-test:
	$(MAKE) -C standalone-executable test

standalone-size:
	$(MAKE) -C standalone-executable size

standalone-clean:
	$(MAKE) -C standalone-executable clean
