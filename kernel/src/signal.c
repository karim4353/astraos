#include <kernel.h>
#include <signal.h>
#include <thread.h>
#include <kmalloc.h>

struct signal {
    int sig;
    void (*handler)(int);
};

static struct signal *signals[MAX_SIGNALS];

void signal_init(void) {
    for (int i = 0; i < MAX_SIGNALS; i++) {
        signals[i] = NULL;
    }
}

int sys_kill(pid_t pid, int sig) {
    struct process *proc = process_find(pid); // Placeholder function
    if (!proc || sig < 0 || sig >= MAX_SIGNALS) {
        return -1;
    }
    struct signal *s = kmalloc(sizeof(struct signal));
    s->sig = sig;
    s->handler = NULL; // Default handler
    signals[sig] = s;
    // Notify thread (simplified)
    struct thread *t = proc->threads[0];
    if (t && t->state == THREAD_STATE_RUNNING) {
        t->pending_signal = sig;
    }
    return 0;
}

int sys_signal(int sig, void (*handler)(int)) {
    if (sig < 0 || sig >= MAX_SIGNALS) {
        return -1;
    }
    struct signal *s = signals[sig];
    if (!s) {
        s = kmalloc(sizeof(struct signal));
        s->sig = sig;
        signals[sig] = s;
    }
    s->handler = handler;
    return 0;
}

void signal_handle(struct thread *t) {
    if (t->pending_signal >= 0 && signals[t->pending_signal]) {
        void (*handler)(int) = signals[t->pending_signal]->handler;
        if (handler) {
            handler(t->pending_signal);
        } else {
            // Default action: terminate process
            t->state = THREAD_STATE_EXITED;
            scheduler_yield();
        }
        t->pending_signal = -1;
    }
}
