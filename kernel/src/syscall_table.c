#include "syscall.h"
#include "kernel.h"
#include "vfs.h"
#include "thread.h"
#include "process.h"

uint64_t sys_exit(struct syscall_args *args) {
    struct thread *current = thread_current();
    current->state = THREAD_STATE_EXITED;
    scheduler_yield();
    return 0; // Unreachable
}

uint64_t sys_write(struct syscall_args *args) {
    int fd = args->arg0;
    const void *buf = (const void *)args->arg1;
    size_t count = args->arg2;
    struct file *file = vfs_get_file(fd);
    if (!file || !buf || count == 0) {
        return -1;
    }
    return vfs_write(file, buf, count);
}

uint64_t sys_read(struct syscall_args *args) {
    int fd = args->arg0;
    void *buf = (void *)args->arg1;
    size_t count = args->arg2;
    struct file *file = vfs_get_file(fd);
    if (!file || !buf || count == 0) {
        return -1;
    }
    return vfs_read(file, buf, count);
}

uint64_t sys_fork(struct syscall_args *args) {
    struct process *parent = process_current();
    struct process *child = process_create();
    if (!child) {
        return -1;
    }
    // Copy address space and thread state
    process_copy(parent, child);
    struct thread *child_thread = thread_create(child, parent->threads[0].rip, NULL);
    child_thread->state = THREAD_STATE_READY;
    return child->pid;
}

uint64_t sys_open(struct syscall_args *args) {
    const char *pathname = (const char *)args->arg0;
    int flags = args->arg1;
    if (!pathname) {
        return -1;
    }
    return vfs_open(pathname, flags);
}

uint64_t sys_close(struct syscall_args *args) {
    int fd = args->arg0;
    return vfs_close(fd);
}

uint64_t sys_socket(struct syscall_args *args) {
    int domain = args->arg0;
    int type = args->arg1;
    int protocol = args->arg2;
    return socket_create(domain, type, protocol);
}
