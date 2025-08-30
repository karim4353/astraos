#include <kernel.h>

#define UART_BASE 0x3F8 // COM1

void uart_init(void) {
    // Disable interrupts
    outb(UART_BASE + 1, 0x00);
    // Set baud rate to 115200
    outb(UART_BASE + 3, 0x80); // Enable DLAB
    outb(UART_BASE + 0, 0x01); // Divisor low (115200 baud)
    outb(UART_BASE + 1, 0x00); // Divisor high
    outb(UART_BASE + 3, 0x03); // 8 bits, no parity, one stop bit
    outb(UART_BASE + 2, 0xC7); // Enable FIFO
    outb(UART_BASE + 4, 0x0B); // Enable IRQs
}

void uart_putc(char c) {
    while (!(inb(UART_BASE + 5) & 0x20)); // Wait for transmit buffer empty
    outb(UART_BASE, c);
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}
