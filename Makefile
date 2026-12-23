# Builds all course projects into bin/. Folder names contain spaces, so each
# program has an explicit rule.
CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=gnu11 -O2

BINS = bin/reverse bin/my-cat bin/my-grep bin/my-zip bin/my-unzip bin/wish

all: $(BINS)

bin:
	mkdir -p bin

bin/reverse: Project\ 1/reverse.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 1/reverse.c"

bin/my-cat: Project\ 2/my-cat.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 2/my-cat.c"

bin/my-grep: Project\ 2/my-grep.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 2/my-grep.c"

bin/my-zip: Project\ 2/my-zip.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 2/my-zip.c"

bin/my-unzip: Project\ 2/my-unzip.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 2/my-unzip.c"

bin/wish: Project\ 3/wish.c | bin
	$(CC) $(CFLAGS) -o $@ "Project 3/wish.c"

test: all
	sh tests/run.sh

clean:
	rm -rf bin

.PHONY: all test clean
