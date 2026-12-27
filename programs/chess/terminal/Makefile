CC ?= cc
PYTHON ?= python3
NM ?= nm
SHA256 ?= sha256sum
BUILD := build
BIN := $(BUILD)/chess-terminal
COMMON := -std=c11 -Oz -flto -DCHESS_TINY_PROFILE -fno-jump-tables -fomit-frame-pointer -fvisibility=hidden -ffreestanding -fno-builtin -fno-ident -fno-stack-protector -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections
LINK := -nostdlib -static -no-pie -Wl,-e,_start -Wl,--gc-sections -Wl,--build-id=none -Wl,-T,../../othello/tiny/elf-x86_64.ld -s

.PHONY: all build test size clean

all: build

build: $(BIN)

$(BIN): main.c ../reference/chess.c ../reference/chess.h ../../othello/tiny/elf-x86_64.ld ../../othello/tiny/minimize_elf.py
	mkdir -p $(BUILD)
	$(CC) $(COMMON) ../reference/chess.c main.c $(LINK) -o $@
	$(PYTHON) ../../othello/tiny/minimize_elf.py $@

test: $(BIN)
	$(PYTHON) test.py $(BIN)
	test -z "$$($(NM) -u $(BIN))"

size: test
	printf "Complete freestanding terminal chess ELF: "
	wc -c < $(BIN)
	$(SHA256) $(BIN)

clean:
	rm -rf $(BUILD)
