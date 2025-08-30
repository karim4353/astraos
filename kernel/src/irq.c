#include <irq.h>
#include <kernel.h>
#include <kmalloc.h>

struct irq_handler {
    uint32_t irq;
    void (*handler)(void *);
    void *arg;
    struct irq_handler *next;
};

static struct irq_handler *irq_handlers[16];

void irq_init(void) {
    for (int i = 0; i < 16; i++) {
        irq_handlers[i] = NULL;
    }
}

void irq_register(uint32_t irq, void (*handler)(void *)) {
    struct irq_handler *h = kmalloc(sizeof(struct irq_handler));
    h->irq = irq;
    h->handler = handler;
    h->arg = NULL;
    h->next = irq_handlers[irq];
    irq_handlers[irq] = h;
    // Enable IRQ in PIC (simplified)
    outb(0x21, inb(0x21) & ~(1 << irq));
}

void irq_dispatch(uint32_t irq) {
    struct irq_handler *h = irq_handlers[irq];
    while (h) {
        h->handler(h->arg);
        h = h->next;
    }
}
