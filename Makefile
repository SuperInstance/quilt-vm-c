CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99 -Isrc

all: gold test

gold: examples/gold.c src/quilt_vm.c src/quilt_vm.h
	$(CC) $(CFLAGS) -o gold examples/gold.c src/quilt_vm.c

test: tests/test_quilt_vm.c src/quilt_vm.c src/quilt_vm.h
	$(CC) $(CFLAGS) -o test_quilt_vm tests/test_quilt_vm.c src/quilt_vm.c
	./test_quilt_vm

clean:
	rm -f gold test_quilt_vm
