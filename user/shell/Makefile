CC = x86_64-astraos-gcc
CFLAGS = -Wall -O2 -ffreestanding -nostdlib -nostartfiles
LDFLAGS = -T ../linker.ld

all: shell

shell: shell.o
	$(CC) $(LDFLAGS) -o shell shell.o

shell.o: shell.c
	$(CC) $(CFLAGS) -c shell.c -o shell.o

clean:
	rm -f shell shell.o
