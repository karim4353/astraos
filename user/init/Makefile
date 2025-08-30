CC = x86_64-astraos-gcc
CFLAGS = -Wall -O2 -ffreestanding -nostdlib -nostartfiles
LDFLAGS = -T ../linker.ld

all: init

init: init.o
	$(CC) $(LDFLAGS) -o init init.o

init.o: init.c
	$(CC) $(CFLAGS) -c init.c -o init.o

clean:
	rm -f init init.o
