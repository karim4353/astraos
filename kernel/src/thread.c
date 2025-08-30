#include "thread.h"
#include "kernel.h"
#include "kmalloc.h"
#include "scheduler.h"

struct thread *thread_create(struct process *proc, void (*fn)(void*), void *arg) {
    struct thread *t = kmalloc(sizeof(struct thread));
    if (!t) {
        return NULL;
    }
    t->rsp = (uint64_t)kmalloc(KERNEL_STACK_SIZE) + KERNEL_STACK_SIZE;
    t->rip = (uint64_t)fn;
    t->pid = proc->pid;
    t->tid = proc->num_threads++;
    t->state = THREAD_STATE_READY;
    t->priority = 1; // Default priority
    proc->threads = krealloc(proc->threads, proc->num_threads * sizeof(struct thread));
    proc->threads[proc->num_threads - 1] = *t;
    scheduler_add_thread(t);
    return t;
}

struct thread *thread_current(void) {
    // TODO: Get current thread from CPU register or TLS
    return NULL; // Placeholder
}

void thread_init(void) {
    // Initialize thread subsystem (e.g., TLS, initial thread)
}
