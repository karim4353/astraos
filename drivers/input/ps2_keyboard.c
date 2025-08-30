#include <kernel.h>
#include <irq.h>

#define PS2_DATA 0x60
#define PS2_STATUS 0x64

static void ps2_keyboard_handler(void *arg) {
    uint8_t scancode = inb(PS2_DATA);
    // Simplified: print scancode to console
    kprintf("Keyboard scancode: %x\n", scancode);
}

void ps2_keyboard_init(void) {
    // Enable keyboard
    outb(PS2_STATUS, 0xAE);
    // Clear output buffer
    while (inb(PS2_STATUS) & 0x01) {
        inb(PS2_DATA);
    }
    // Register IRQ1 for keyboard
    irq_register(1, ps2_keyboard_handler);
}
