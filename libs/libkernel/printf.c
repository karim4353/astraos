#include <kernel.h>
#include <stdarg.h>

static void putchar_serial(char c) {
    // Placeholder: Output to UART or console
    *(volatile char *)0x3F8 = c; // x86_64 COM1 port
}

static void print_string(const char *s) {
    while (*s) {
        putchar_serial(*s++);
    }
}

static void print_number(uint64_t num, int base) {
    char buf[32];
    int i = 0;
    if (num == 0) {
        putchar_serial('0');
        return;
    }
    while (num) {
        int digit = num % base;
        buf[i++] = digit < 10 ? '0' + digit : 'a' + digit - 10;
        num /= base;
    }
    while (i--) {
        putchar_serial(buf[i]);
    }
}

void kprintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 's':
                    print_string(va_arg(args, const char *));
                    break;
                case 'd':
                    print_number(va_arg(args, int), 10);
                    break;
                case 'x':
                    print_string("0x");
                    print_number(va_arg(args, uint64_t), 16);
                    break;
                default:
                    putchar_serial(*fmt);
            }
        } else {
            putchar_serial(*fmt);
        }
        fmt++;
    }
    va_end(args);
}
