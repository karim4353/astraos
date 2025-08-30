#include "syscall.h"
#include "kernel.h"
#include "vfs.h"
#include <arch/x86_64/intr.h>

extern uint64_t sys_exit(struct syscall_args *args);
extern uint64_t sys_write(struct syscall_args *args);
extern uint64_t sys_read(struct syscall_args *args);
extern uint64_t sys_fork(struct syscall_args *args);
extern uint64_t sys_open(struct syscall_args *args);
extern uint64_t sys_close(struct syscall_args *args);
extern uint64_t sys_socket(struct syscall_args *args);

static uint64_t (*syscall_table[])(struct syscall_args *) = {
    [SYS_exit]  = sys_exit,
    [SYS_write] = sys_write,
    [SYS_read]  = sys_read,
    [SYS_fork]  = sys_fork,
    [SYS_open]  = sys_open,
    [SYS_close] = sys_close,
    [SYS_socket] = sys_socket,
};

void syscall_init(void) {
    // Set up syscall interrupt (x86_64-specific)
    idt_set_entry(0x80, syscall_handler, 0xEE); // User-accessible interrupt gate
}

uint64_t syscall_dispatch(uint64_t syscall_no, struct syscall_args *args) {
    if (syscall_no >= sizeof(syscall_table) / sizeof(syscall_table[0]) ||
        !syscall_table[syscall_no]) {
        kprintf("Invalid syscall: %d\n", syscall_no);
        return -1;
    }
    return syscall_table[syscall_no](args);
}

__attribute__((naked))
void syscall_handler(void) {
    asm volatile (
        "push %rax\n"
        "push %rbx\n"
        "push %rcx\n"
        "push %rdx\n"
        "push %rsi\n"
        "push %rdi\n"
        "push %rbp\n"
        "mov %rsp, %rdi\n"      // Pass stack pointer as args
        "call syscall_dispatch\n"
        "pop %rbp\n"
        "pop %rdi\n"
        "pop %rsi\n"
        "pop %rdx\n"
        "pop %rcx\n"
        "pop %rbx\n"
        "pop %rax\n"
        "iretq\n"
    );
}