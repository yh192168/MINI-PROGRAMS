CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test build size clean shogi-test shogi-build shogi-size tetris-build tetris-test standalone-build standalone-test standalone-size standalone-clean all-new-projects-build all-new-projects-test all-new-projects-realmode-test

shogi-build:
	$(MAKE) -C shogi all

shogi-test:
	$(MAKE) -C shogi test

shogi-size:
	$(MAKE) -C shogi size

tetris-build:
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/reference/main.c -o computer-game/tetris/reference/tetris

tetris-test:
	$(CC) $(CFLAGS) computer-game/tetris/reference/tetris.c computer-game/tetris/tests/test.c -o /tmp/tetris-test
	/tmp/tetris-test

build: shogi-build
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o othello/reference/othello
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o chess/reference/chess
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o computer-game/pong/reference/pong
	$(MAKE) tetris-build

test: shogi-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/tests/test.c -o /tmp/othello-test
	/tmp/othello-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/tests/test.c -o /tmp/chess-test
	/tmp/chess-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o /tmp/chess-reference-test
	$(CC) -std=c11 -Oz -flto -fno-jump-tables -fomit-frame-pointer -fvisibility=hidden -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s chess/reference/chess.c chess/tiny/linux_x86_64.c -o /tmp/chess-linux-tiny-test
	python3 chess/tests/tiny_protocol_test.py /tmp/chess-linux-tiny-test /tmp/chess-reference-test
	test -z "$(nm -u /tmp/chess-linux-tiny-test)"
	$(MAKE) tetris-test
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	$(CC) -std=c11 -Os -flto -fno-jump-tables -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o /tmp/pong-linux-tiny-test
	python3 computer-game/pong/tests/tiny_terminal_test.py /tmp/pong-linux-tiny-test
	test -z "$(nm -u /tmp/pong-linux-tiny-test)"
	$(CC) $(CFLAGS) othello/tiny/main.c -o /tmp/othello-tiny-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o /tmp/othello-reference-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_x86_64.c -o /tmp/othello-linux-tiny-test
	python3 othello/tests/differential.py /tmp/othello-tiny-test
	python3 othello/tests/differential.py /tmp/othello-reference-test
	python3 othello/tests/differential.py /tmp/othello-linux-tiny-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_binary.c -o /tmp/othello-binary-tiny-test
	test -z "$(nm -u /tmp/othello-binary-tiny-test)"
	python3 othello/tiny/minimize_elf.py /tmp/othello-binary-tiny-test
	python3 othello/tests/binary_differential.py /tmp/othello-binary-tiny-test
	printf "Othello binary-protocol ELF bytes: "; wc -c < /tmp/othello-binary-tiny-test
	sha256sum /tmp/othello-binary-tiny-test


	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s calculator/tiny/linux_x86_64.c -o /tmp/calculator-linux-tiny-test
	python3 calculator/tests/test.py /tmp/calculator-linux-tiny-test
	test -z "$(nm -u /tmp/calculator-linux-tiny-test)"
	printf "Calculator freestanding ELF bytes: "; wc -c < /tmp/calculator-linux-tiny-test
	sha256sum /tmp/calculator-linux-tiny-test

size: shogi-size
	./bench/measure-size.sh

clean:
	$(MAKE) -C shogi clean
	rm -f othello/reference/othello chess/reference/chess computer-game/pong/reference/pong computer-game/tetris/reference/tetris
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

# Initial reference implementations for the newly activated projects.
all-new-projects-build:
	$(MAKE) tetris-build
	$(MAKE) -C image-viewer all
	$(MAKE) -C web-server all
	$(MAKE) -C music-player all
	$(MAKE) -C operating-system all

all-new-projects-test:
	$(MAKE) -C gomoku test
	$(MAKE) -C checkers test
	$(MAKE) -C snake test
	$(MAKE) -C breakout test
	$(MAKE) -C 2048 test
	$(MAKE) -C minesweeper test
	$(MAKE) -C brainfuck test
	$(MAKE) -C forth test
	$(MAKE) -C csv test
	$(MAKE) -C json test
	$(MAKE) -C base64 test
	$(MAKE) -C crc32 test
	$(MAKE) -C sha256 test
	$(MAKE) -C chip8 test
	$(MAKE) -C regex test
	$(MAKE) -C tiny-codecs test
	$(MAKE) tetris-test
	$(MAKE) -C tic-tac-toe test
	$(MAKE) -C connect-four test
	$(MAKE) -C nim test
	$(MAKE) -C life test
	$(MAKE) -C maze-generator test
	$(MAKE) -C sudoku test
	$(MAKE) -C typing-game test
	$(MAKE) -C shooter test
	$(MAKE) -C file-compressor test
	$(MAKE) -C ocr test
	$(MAKE) -C password-generator test
	$(MAKE) -C chat-ai test
	$(MAKE) -C image-viewer test
	$(MAKE) -C web-server test

# Requires NASM and Python 3 with the Unicorn emulator installed.
all-new-projects-realmode-test:
	$(MAKE) -C music-player test
	$(MAKE) -C operating-system test
