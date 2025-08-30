 --- file: kernel/src/main.c ---
#include "kernel.h"
#include "syscall.h"
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt.h>
#include "scheduler.h"
#include "kmalloc.h"
#include "vfs.h"
#include "thread.h"

void kernel_main(void) {
    gdt_init();          // Initialize GDT
    idt_init();          // Initialize IDT
    syscall_init();      // Initialize syscall table
    kmalloc_init();      // Initialize slab allocator
    vfs_init();          // Initialize virtual file system
    scheduler_init();    // Initialize scheduler
    thread_init();       // Initialize threading subsystem

    // Create init process
    struct process *init_proc = process_create();
    thread_create(init_proc, user_init, NULL);

    // Start scheduler
    scheduler_start();

    // Should not reach here
    panic("Kernel main returned");
}

void panic(const char *msg) {
    kprintf("KERNEL PANIC: %s\n", msg);
    asm volatile("cli; hlt");
}
