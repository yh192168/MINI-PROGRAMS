CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
.PHONY: test
test:
	$(CC) $(CFLAGS) reference/ocr.c tests/test.c -o /tmp/mini-ocr-test
	/tmp/mini-ocr-test
