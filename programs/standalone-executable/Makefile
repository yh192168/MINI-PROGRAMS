NASM ?= nasm
PYTHON ?= python3
OUT ?= build/boot-sector.bin
BIOS_OUT ?= build/boot-sector-bios-tty.bin

.PHONY: all build test size clean

all: build

build: $(OUT) $(BIOS_OUT)

$(OUT): boot.asm
	mkdir -p $(dir $@)
	$(NASM) -f bin -o $@ $<

$(BIOS_OUT): boot_bios_tty.asm
	mkdir -p $(dir $@)
	$(NASM) -f bin -o $@ $<

test: $(OUT) $(BIOS_OUT)
	$(PYTHON) tests/test_boot.py $(OUT)
	$(PYTHON) tests/test_bios_tty.py $(BIOS_OUT)

size: $(OUT) $(BIOS_OUT)
	wc -c $(OUT) $(BIOS_OUT)
	sha256sum $(OUT) $(BIOS_OUT)

clean:
	rm -rf build
