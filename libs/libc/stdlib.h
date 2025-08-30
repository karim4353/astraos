#ifndef STDLIB_H
#define STDLIB_H

#include <sys/types.h>

void *malloc(size_t size);
void free(void *ptr);
void exit(int status);
int atoi(const char *str);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);

#endif // STDLIB_H
