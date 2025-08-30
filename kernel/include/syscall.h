#ifndef SYSCALL_H
#define SYSCALL_H

#include <stdint.h>

#define SYS_exit  1
#define SYS_write 4
#define SYS_read  3
#define SYS_fork  2
#define SYS_open  5
#define SYS_close 6
#define SYS_socket 41

struct syscall_args {
    uint64_t arg0;
    uint64_t arg1;
    uint64_t arg2;
    uint64_t arg3;
    uint64_t arg4;
    uint64_t arg5;
};

void syscall_init(void);
uint64_t syscall_dispatch(uint64_t syscall_no, struct syscall_args *args);

#endif // SYSCALL_H
