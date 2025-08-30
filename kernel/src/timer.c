#include <timer.h>
#include <irq.h>
#include <kernel.h>
#include <kmalloc.h>

#define PIT_FREQ 1193182
#define TICK_RATE 100 // Hz

struct timer {
    uint64_t expires;
    void (*callback)(void *);
    void *arg;
    struct timer *next;
};

static struct timer *timers;

void timer_init(void) {
    timers = NULL;
    // Setup PIT (Programmable Interval Timer) for x86_64
    uint16_t divisor = PIT_FREQ / TICK_RATE;
    outb(0x43, 0x36); // Channel 0, mode 3
    outb(0x40, divisor & 0xFF);
    outb(0x40, divisor >> 8);
    irq_register(0, timer_handler);
}

void timer_add(uint64_t ms, void (*callback)(void *), void *arg) {
    struct timer *t = kmalloc(sizeof(struct timer));
    t->expires = timer_get_ticks() + (ms * TICK_RATE / 1000);
    t->callback = callback;
    t->arg = arg;
    t->next = timers;
    timers = t;
}

static void timer_handler(void *arg) {
    uint64_t ticks = timer_get_ticks();
    struct timer *t = timers, *prev = NULL;
    while (t) {
        if (ticks >= t->expires) {
            t->callback(t->arg);
            if (prev) {
                prev->next = t->next;
            } else {
                timers = t->next;
            }
            struct timer *tmp = t;
            t = t->next;
            kfree(tmp);
        } else {
            prev = t;
            t = t->next;
        }
    }
    // Signal EOI (End of Interrupt)
    outb(0x20, 0x20);
}

uint64_t timer_get_ticks(void) {
    static uint64_t ticks = 0;
    return ticks++;
}
