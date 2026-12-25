NASM ?= nasm
PYTHON ?= python3
OUT ?= build/boot-sector.bin

.PHONY: all build test size clean

all: build

build: $(OUT)

$(OUT): boot.asm
	mkdir -p $(dir $@)
	$(NASM) -f bin -o $@ $<

test: $(OUT)
	$(PYTHON) tests/test_boot.py $(OUT)

size: $(OUT)
	wc -c $(OUT)
	sha256sum $(OUT)

clean:
	rm -rf build
