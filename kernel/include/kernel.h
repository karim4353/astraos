#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

#define PAGE_SIZE 4096
#define KERNEL_STACK_SIZE (16 * 1024)

struct thread {
    uint64_t rsp;        // Stack pointer
    uint64_t rip;        // Instruction pointer
    uint64_t pid;        // Process ID
    uint64_t tid;        // Thread ID
    uint8_t priority;    // Scheduling priority
    uint8_t state;       // Running, waiting, etc.
};

struct process {
    uint64_t pid;        // Process ID
    struct thread *threads; // List of threads
    uint64_t num_threads;   // Thread count
    uint64_t *page_table;   // Virtual memory table
};

void kernel_main(void);
void panic(const char *msg);
void kprintf(const char *fmt, ...);

#endif // KERNEL_H
