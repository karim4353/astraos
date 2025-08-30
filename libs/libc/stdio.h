#ifndef STDIO_H
#define STDIO_H

#include <sys/types.h>

#define stdin  0
#define stdout 1
#define stderr 2

int printf(const char *format, ...);
int putchar(int c);
char *fgets(char *s, int size, int stream);
int puts(const char *s);

#endif // STDIO_H
