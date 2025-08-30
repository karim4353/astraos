
#include <stdlib.h>
#include <syscall.h>
#include <string.h>

void *malloc(size_t size) {
    // Userland heap allocation (syscall to kernel)
    return (void *)syscall(SYS_mmap, size, 0, 0, 0, 0);
}

void free(void *ptr) {
    syscall(SYS_munmap, (uint64_t)ptr, 0, 0, 0, 0);
}

void exit(int status) {
    syscall(SYS_exit, status, 0, 0, 0, 0);
}

int atoi(const char *str) {
    int result = 0;
    int sign = 1;
    if (*str == '-') {
        sign = -1;
        str++;
    }
    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }
    return sign * result;
}

void *calloc(size_t nmemb, size_t size) {
    size_t total = nmemb * size;
    void *ptr = malloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}

void *realloc(void *ptr, size_t size) {
    if (!ptr) {
        return malloc(size);
    }
    void *new_ptr = malloc(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, size); // Simplified, assumes new size >= old
        free(ptr);
    }
    return new_ptr;
}