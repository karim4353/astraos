CC = x86_64-astraos-gcc
CFLAGS = -Wall -O2 -ffreestanding -nostdlib -nostartfiles
LDFLAGS = -T ../../linker.ld

all: ls

ls: ls.o
	$(CC) $(LDFLAGS) -o ls ls.o

ls.o: ls.c
	$(CC) $(CFLAGS) -c ls.c -o ls.o

clean:
	rm -f ls ls.o
