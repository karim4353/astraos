#include <stdio.h>
#include <syscall.h>
#include <stdarg.h>
#include <string.h>

int putchar(int c) {
    char buf[1] = {(char)c};
    syscall(SYS_write, stdout, (uint64_t)buf, 1, 0, 0);
    return c;
}

int puts(const char *s) {
    size_t len = strlen(s);
    syscall(SYS_write, stdout, (uint64_t)s, len, 0, 0);
    putchar('\n');
    return len + 1;
}

int printf(const char *format, ...) {
    char buf[256]; // Fixed-size buffer for simplicity
    va_list args;
    va_start(args, format);
    int len = vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    syscall(SYS_write, stdout, (uint64_t)buf, len, 0, 0);
    return len;
}

char *fgets(char *s, int size, int stream) {
    if (size <= 0) {
        return NULL;
    }
    size_t read = syscall(SYS_read, stream, (uint64_t)s, size - 1, 0, 0);
    if (read <= 0) {
        return NULL;
    }
    s[read] = '\0';
    return s;
}
