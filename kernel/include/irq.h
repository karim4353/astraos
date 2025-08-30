#ifndef IRQ_H
#define IRQ_H

#include <sys/types.h>

void irq_init(void);
void irq_register(uint32_t irq, void (*handler)(void *));
void irq_dispatch(uint32_t irq);

#endif // IRQ_H
