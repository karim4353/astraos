 --- file: kernel/arch/x86_64/idt.c ---
#include <arch/x86_64/idt.h>
#include "kernel.h"

struct idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_ptr idt_ptr;

void idt_set_entry(uint8_t vector, void (*handler)(void), uint8_t type_attr) {
    uint64_t addr = (uint64_t)handler;
    idt[vector].offset_low = addr & 0xFFFF;
    idt[vector].selector = 0x08; // Kernel code segment
    idt[vector].ist = 0;
    idt[vector].type_attr = type_attr;
    idt[vector].offset_mid = (addr >> 16) & 0xFFFF;
    idt[vector].offset_high = (addr >> 32) & 0xFFFFFFFF;
    idt[vector].zero = 0;
}

void idt_init(void) {
    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = (uint64_t)&idt;

    // Set up exception handlers (placeholders)
    for (int i = 0; i < 32; i++) {
        idt_set_entry(i, default_isr, 0x8E); // Interrupt gate
    }

    // Set up IRQ handlers (placeholders)
    for (int i = 32; i < 256; i++) {
        idt_set_entry(i, default_irq, 0x8E);
    }

    asm volatile ("lidt %0" : : "m"(idt_ptr));
}

void default_isr(void) {
    panic("Unhandled exception");
}

void default_irq(void) {
    // TODO: Implement IRQ dispatching
}
