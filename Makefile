CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

all: roomsched

roomsched: src/main.c src/sched.c src/sched.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/sched.c $(LDFLAGS)

# libFuzzer harness for the command handler: make fuzz CC=clang
fuzz: fuzz/fuzz_sched.c src/sched.c
	$(CC) -g -O1 -fsanitize=fuzzer,address -Isrc -o fuzz_sched fuzz/fuzz_sched.c src/sched.c

test: roomsched
	sh tests/run.sh ./roomsched

clean:
	rm -f roomsched fuzz_sched

.PHONY: all fuzz test clean
