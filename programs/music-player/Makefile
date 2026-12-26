CC ?= cc
NASM ?= nasm
PYTHON ?= python3
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: all test clean
all: pc-speaker.com
pc-speaker.com: dos/pc_speaker.asm
	$(NASM) -f bin $< -o $@
test:
	$(CC) $(CFLAGS) reference/music.c tests/test.c -o /tmp/mini-music-test
	/tmp/mini-music-test
	$(NASM) -f bin dos/pc_speaker.asm -o /tmp/mini-pc-speaker.com
	$(PYTHON) tests/dos_test.py /tmp/mini-pc-speaker.com
clean:
	rm -f pc-speaker.com
