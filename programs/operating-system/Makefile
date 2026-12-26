NASM ?= nasm
PYTHON ?= python3
.PHONY: all test size
all: monitor.img
monitor.img: boot/monitor.asm
	$(NASM) -f bin $< -o $@
	test "$$(wc -c < $@)" -eq 512
	test "$$(od -An -tx1 -j510 -N2 $@ | tr -d ' \n')" = "55aa"
test: monitor.img
	$(PYTHON) tests/boot_test.py monitor.img
size: monitor.img
	wc -c monitor.img
