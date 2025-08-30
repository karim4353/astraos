#ifndef THREAD_H
#define THREAD_H

#include <kernel.h>

#define THREAD_STATE_READY    0
#define THREAD_STATE_RUNNING  1
#define THREAD_STATE_WAITING  2
#define THREAD_STATE_EXITED   3

struct thread *thread_create(struct process *proc, void (*fn)(void*), void *arg);
struct thread *thread_current(void);
void thread_init(void);

#endif // THREAD_H
