.DEFAULT_GOAL := all
.PHONY: all shogi shogi-test shogi-size shogi-clean shogi-terminal shogi-terminal-test shogi-terminal-size shogi-terminal-matrix shogi-terminal-i386-build shogi-terminal-i386-test shogi-terminal-i386-size shogi-terminal-i386-matrix test size clean programs-test programs-build programs-size standalone-build standalone-test standalone-size packages

all: shogi

shogi:
	$(MAKE) -C programs/shogi all

test shogi-test:
	$(MAKE) -C programs/shogi test

size shogi-size:
	$(MAKE) -C programs/shogi size

shogi-terminal:
	$(MAKE) -C programs/shogi terminal-build

shogi-terminal-test:
	$(MAKE) -C programs/shogi terminal-test

shogi-terminal-size:
	$(MAKE) -C programs/shogi terminal-size

shogi-terminal-matrix:
	$(MAKE) -C programs/shogi terminal-size-matrix

shogi-terminal-i386-build:
	$(MAKE) -C programs/shogi terminal-i386-build

shogi-terminal-i386-test:
	$(MAKE) -C programs/shogi terminal-i386-test

shogi-terminal-i386-size:
	$(MAKE) -C programs/shogi terminal-i386-size

shogi-terminal-i386-matrix:
	$(MAKE) -C programs/shogi terminal-i386-matrix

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
