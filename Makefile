.DEFAULT_GOAL := all
.PHONY: all shogi shogi-test shogi-size shogi-clean test size clean programs-test programs-build programs-size standalone-build standalone-test standalone-size packages

all: shogi

shogi:
	$(MAKE) -C programs/shogi all

test shogi-test:
	$(MAKE) -C programs/shogi test

size shogi-size:
	$(MAKE) -C programs/shogi size

programs-test:
	$(MAKE) -C programs test

programs-build:
	$(MAKE) -C programs build

programs-size:
	$(MAKE) -C programs size

clean shogi-clean:
	$(MAKE) -C programs/shogi clean
	$(MAKE) -C programs clean

standalone-build:
	$(MAKE) -C programs standalone-build

standalone-test:
	$(MAKE) -C programs standalone-test

standalone-size:
	$(MAKE) -C programs standalone-size

packages:
	bash packages/build.sh
