#include <arch/x86_64/gdt.h>
#include "kernel.h"

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

static struct gdt_entry gdt[5];
static struct gdt_ptr gdt_ptr;

void gdt_init(void) {
    // Null descriptor
    gdt[0] = (struct gdt_entry){0};

    // Kernel code segment (64-bit, executable, present)
    gdt[1].limit_low = 0xFFFF;
    gdt[1].access = 0x9A; // Present, ring 0, executable
    gdt[1].granularity = 0xAF; // 64-bit mode, page granularity

    // Kernel data segment
    gdt[2].limit_low = 0xFFFF;
    gdt[2].access = 0x92; // Present, ring 0, writable
    gdt[2].granularity = 0xCF; // Page granularity

    // User code segment
    gdt[3].limit_low = 0xFFFF;
    gdt[3].access = 0xFA; // Present, ring 3, executable
    gdt[3].granularity = 0xAF; // 64-bit mode

    // User data segment
    gdt[4].limit_low = 0xFFFF;
    gdt[4].access = 0xF2; // Present, ring 3, writable
    gdt[4].granularity = 0xCF;

    gdt_ptr.limit = sizeof(gdt) - 1;
    gdt_ptr.base = (uint64_t)&gdt;

    asm volatile (
        "lgdt %0\n"
        "mov $0x10, %%ax\n"
        "mov %%ax, %%ds\n"
        "mov %%ax, %%es\n"
        "mov %%ax, %%fs\n"
        "mov %%ax, %%gs\n"
        "mov %%ax, %%ss\n"
        : : "m"(gdt_ptr) : "ax"
    );
}
