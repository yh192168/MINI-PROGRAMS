CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test build size clean shogi-test shogi-build shogi-size standalone-build

shogi-build:
	$(MAKE) -C shogi all

shogi-test:
	$(MAKE) -C shogi test

shogi-size:
	$(MAKE) -C shogi size

standalone-build:
	mkdir -p standalone-executable/build
	nasm -f bin standalone-executable/tiny/linux_x86_64.asm -o standalone-executable/build/hello-y
	chmod +x standalone-executable/build/hello-y

build: shogi-build standalone-build
	$(CC) $(CFLAGS) computer-game/fps/reference/fps.c computer-game/fps/reference/main.c -o computer-game/fps/reference/fps
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o othello/reference/othello
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o chess/reference/chess
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/reference/main.c -o computer-game/pong/reference/pong

test: shogi-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/tests/test.c -o /tmp/othello-test
	/tmp/othello-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/tests/test.c -o /tmp/chess-test
	/tmp/chess-test
	$(CC) $(CFLAGS) chess/reference/chess.c chess/reference/main.c -o /tmp/chess-reference-test
	$(CC) -std=c11 -Os -flto -fno-jump-tables -fomit-frame-pointer -fvisibility=hidden -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s chess/reference/chess.c chess/tiny/linux_x86_64.c -o /tmp/chess-linux-tiny-test
	python3 chess/tests/tiny_protocol_test.py /tmp/chess-linux-tiny-test /tmp/chess-reference-test
	test -z "$(nm -u /tmp/chess-linux-tiny-test)"
	$(CC) $(CFLAGS) computer-game/pong/reference/pong.c computer-game/pong/tests/test.c -o /tmp/pong-test
	/tmp/pong-test
	$(CC) $(CFLAGS) computer-game/fps/reference/fps.c computer-game/fps/tests/test.c -o /tmp/fps-test
	/tmp/fps-test
	mkdir -p /tmp/mini-programs-standalone && nasm -f bin standalone-executable/tiny/linux_x86_64.asm -o /tmp/mini-programs-standalone/hello-y
	chmod +x /tmp/mini-programs-standalone/hello-y
	python3 standalone-executable/tests/verify.py /tmp/mini-programs-standalone/hello-y
	$(CC) -std=c11 -Os -flto -fno-jump-tables -fomit-frame-pointer -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s computer-game/pong/reference/pong.c computer-game/pong/tiny/linux_x86_64.c -o /tmp/pong-linux-tiny-test
	python3 computer-game/pong/tests/tiny_terminal_test.py /tmp/pong-linux-tiny-test
	test -z "$(nm -u /tmp/pong-linux-tiny-test)"
	$(CC) $(CFLAGS) othello/tiny/main.c -o /tmp/othello-tiny-test
	$(CC) $(CFLAGS) othello/reference/othello.c othello/reference/main.c -o /tmp/othello-reference-test
	$(CC) -std=c11 -Oz -flto -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,othello/tiny/elf-x86_64.ld -s othello/tiny/linux_x86_64.c -o /tmp/othello-linux-tiny-test
	python3 othello/tests/differential.py /tmp/othello-tiny-test
	python3 othello/tests/differential.py /tmp/othello-reference-test
	python3 othello/tests/differential.py /tmp/othello-linux-tiny-test

size: shogi-size
	./bench/measure-size.sh

clean:
	$(MAKE) -C shogi clean
	rm -f othello/reference/othello chess/reference/chess computer-game/pong/reference/pong computer-game/fps/reference/fps
	rm -rf standalone-executable/build /tmp/mini-programs-standalone
	rm -rf build/size
