#include "scheduler.h"
#include "thread.h"
#include "kernel.h"
#include "kmalloc.h"

struct thread_queue {
    struct thread **threads;
    size_t count;
    size_t capacity;
};

static struct thread_queue ready_queue = {NULL, 0, 0};

void scheduler_init(void) {
    ready_queue.threads = kmalloc(16 * sizeof(struct thread *));
    ready_queue.capacity = 16;
    ready_queue.count = 0;
}

void scheduler_add_thread(struct thread *t) {
    if (ready_queue.count >= ready_queue.capacity) {
        ready_queue.capacity *= 2;
        ready_queue.threads = krealloc(ready_queue.threads, ready_queue.capacity * sizeof(struct thread *));
    }
    ready_queue.threads[ready_queue.count++] = t;
}

void scheduler_yield(void) {
    struct thread *current = thread_current();
    if (current) {
        current->state = THREAD_STATE_READY;
        scheduler_add_thread(current);
    }
    // Select next thread (round-robin)
    if (ready_queue.count == 0) {
        panic("No threads to schedule");
    }
    struct thread *next = ready_queue.threads[0];
    for (size_t i = 0; i < ready_queue.count - 1; i++) {
        ready_queue.threads[i] = ready_queue.threads[i + 1];
    }
    ready_queue.count--;
    next->state = THREAD_STATE_RUNNING;
    context_switch(current, next);
}

void scheduler_start(void) {
    scheduler_yield();
}
