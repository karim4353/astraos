#include "process.h"
#include "thread.h"
#include "kmalloc.h"
#include "kernel.h"
#include "page_alloc.h"

static uint64_t next_pid = 1;

struct process *process_create(void) {
    struct process *proc = kmalloc(sizeof(struct process));
    if (!proc) {
        return NULL;
    }
    proc->pid = next_pid++;
    proc->num_threads = 0;
    proc->threads = NULL;
    proc->page_table = page_alloc(1); // Allocate page table
    if (!proc->page_table) {
        kfree(proc);
        return NULL;
    }
    // Initialize page table (simplified, assumes x86_64)
    memset(proc->page_table, 0, PAGE_SIZE);
    return proc;
}

void process_copy(struct process *parent, struct process *child) {
    // Copy page table (simplified, deep copy of memory mappings)
    memcpy(child->page_table, parent->page_table, PAGE_SIZE);
    // Copy thread state
    for (size_t i = 0; i < parent->num_threads; i++) {
        struct thread *t = kmalloc(sizeof(struct thread));
        *t = parent->threads[i];
        t->pid = child->pid;
        child->threads = krealloc(child->threads, (child->num_threads + 1) * sizeof(struct thread));
        child->threads[child->num_threads++] = *t;
    }
}

struct process *process_current(void) {
    struct thread *t = thread_current();
    if (!t) {
        return NULL;
    }
    // TODO: Lookup process by PID
    return NULL; // Placeholder
}
