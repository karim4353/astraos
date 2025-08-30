CC = x86_64-astraos-gcc
CFLAGS = -Wall -O2 -ffreestanding -nostdlib -nostartfiles
LDFLAGS = -T ../../linker.ld

all: cat

cat: cat.o
	$(CC) $(LDFLAGS) -o cat cat.o

cat.o: cat.c
	$(CC) $(CFLAGS) -c cat.c -o cat.o

clean:
	rm -f cat cat.o
