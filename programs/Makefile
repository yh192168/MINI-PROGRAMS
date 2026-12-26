CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test build size clean shogi-test shogi-build shogi-size othello-build chess-build pong-build pong-tiny-build pong-tiny-test pong-size tetris-build tetris-test tetris-tiny-build tetris-tiny-test tetris-size calculator-build standalone-build standalone-test standalone-size standalone-clean

shogi-build:
	$(MAKE) -C shogi all

shogi-test:
	$(MAKE) -C shogi test

shogi-size:
	$(MAKE) -C shogi size

othello-build:
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o othello/reference/othello

chess-build:
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o chess/reference/chess

pong-build:
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o computer-game/pong/reference/pong

PONG_TINY_COMMON = -std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
PONG_TINY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

pong-tiny-build:
	mkdir -p build
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-linux-x86_64

pong-tiny-test: pong-tiny-build
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	python3 computer-game/pong/tests/tiny_terminal_test.py build/pong-linux-x86_64
	nm -u build/pong-linux-x86_64 > /tmp/pong-tiny.undefined
	test ! -s /tmp/pong-tiny.undefined

pong-size:
	mkdir -p build/pong-size
	$(CC) $(PONG_TINY_COMMON) -Os -flto -fno-jump-tables $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-os
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-oz
	$(CC) $(PONG_TINY_COMMON) -Oz -flto -fno-jump-tables -fno-inline-small-functions $(PONG_TINY_LINK) computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o build/pong-size/pong-oz-noinline
	python3 computer-game/pong/tests/tiny_terminal_test.py build/pong-size/pong-os
	nm -u build/pong-size/pong-os > /tmp/pong-os.undefined
	test ! -s /tmp/pong-os.undefined
	python3 computer-game/pong/tests/tiny_terminal_test.py build/pong-size/pong-oz
	nm -u build/pong-size/pong-oz > /tmp/pong-oz.undefined
	test ! -s /tmp/pong-oz.undefined
	python3 computer-game/pong/tests/tiny_terminal_test.py build/pong-size/pong-oz-noinline
	nm -u build/pong-size/pong-oz-noinline > /tmp/pong-oz-noinline.undefined
	test ! -s /tmp/pong-oz-noinline.undefined
	wc -c build/pong-size/*
	sha256sum build/pong-size/*

tetris-build:
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/reference/main.c -o computer-game/tetris/reference/tetris

TETRIS_TINY_COMMON = -std=c11 -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -ffunction-sections -fdata-sections
TETRIS_TINY_LINK = -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s

tetris-tiny-build:
	mkdir -p build
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-linux-x86_64

tetris-tiny-test: tetris-test tetris-tiny-build
	python3 computer-game/tetris/tests/tiny_terminal_test.py build/tetris-linux-x86_64
	nm -u build/tetris-linux-x86_64 > /tmp/build-tetris-linux-x86_64.undefined
	test ! -s /tmp/build-tetris-linux-x86_64.undefined

tetris-size:
	mkdir -p build/tetris-size
	$(CC) $(TETRIS_TINY_COMMON) -Os -flto $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-os
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-oz
	$(CC) $(TETRIS_TINY_COMMON) -Oz -flto -fno-inline-small-functions $(TETRIS_TINY_LINK) computer-game/tetris/reference/tetris.c computer-game/tetris/tiny/linux_x86_64.c -o build/tetris-size/tetris-oz-noinline
	python3 computer-game/tetris/tests/tiny_terminal_test.py build/tetris-size/tetris-os
	nm -u build/tetris-size/tetris-os > /tmp/tetris-os.undefined
	test ! -s /tmp/tetris-os.undefined
	python3 computer-game/tetris/tests/tiny_terminal_test.py build/tetris-size/tetris-oz
	nm -u build/tetris-size/tetris-oz > /tmp/tetris-oz.undefined
	test ! -s /tmp/tetris-oz.undefined
	python3 computer-game/tetris/tests/tiny_terminal_test.py build/tetris-size/tetris-oz-noinline
	nm -u build/tetris-size/tetris-oz-noinline > /tmp/tetris-oz-noinline.undefined
	test ! -s /tmp/tetris-oz-noinline.undefined
	wc -c build/tetris-size/*
	sha256sum build/tetris-size/*

calculator-build:
	mkdir -p build
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s calculator/tiny/linux_x86_64.c -o build/calculator-linux-x86_64

build: shogi-build othello-build chess-build pong-build pong-tiny-build tetris-build tetris-tiny-build calculator-build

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
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o /tmp/pong-reference-test
	python3 computer-game/pong/tests/reference_terminal_test.py pong /tmp/pong-reference-test
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/reference/main.c -o /tmp/tetris-reference-test
	python3 computer-game/tetris/tests/reference_terminal_test.py tetris /tmp/tetris-reference-test
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	$(CC) -std=c11 -Oz -flto -fno-inline-small-functions -fno-jump-tables -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o /tmp/pong-linux-tiny-test
	python3 computer-game/pong/tests/tiny_terminal_test.py /tmp/pong-linux-tiny-test
	nm -u /tmp/pong-linux-tiny-test > /tmp/-tmp-pong-linux-tiny-test.undefined
	test ! -s /tmp/-tmp-pong-linux-tiny-test.undefined
	$(CC) $(CFLAGS) othello/tiny/main.c -o /tmp/othello-tiny-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o /tmp/othello-reference-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_x86_64.c -o /tmp/othello-linux-tiny-test
	python3 othello/tests/differential.py /tmp/othello-tiny-test
	python3 othello/tests/differential.py /tmp/othello-reference-test
	python3 othello/tests/differential.py /tmp/othello-linux-tiny-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_binary.c -o /tmp/othello-binary-tiny-test
	nm -u /tmp/othello-binary-tiny-test > /tmp/-tmp-othello-binary-tiny-test.undefined
	test ! -s /tmp/-tmp-othello-binary-tiny-test.undefined
	python3 othello/tiny/minimize_elf.py /tmp/othello-binary-tiny-test
	python3 othello/tests/binary_differential.py /tmp/othello-binary-tiny-test
	printf "Othello binary-protocol ELF bytes: "; wc -c < /tmp/othello-binary-tiny-test
	sha256sum /tmp/othello-binary-tiny-test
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
	rm -f othello/reference/othello chess/reference/chess computer-game/pong/reference/pong computer-game/tetris/reference/tetris
	rm -f build/calculator-linux-x86_64 build/pong-linux-x86_64 build/tetris-linux-x86_64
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
