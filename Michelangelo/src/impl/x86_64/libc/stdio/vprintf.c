#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <libs/stdio.h>
#include <libs/string.h>

void vga_out(char c, void* ctx) {
    (void)ctx;
    terminal_putchar(c);
}

int vprintf(const char* format, va_list args) {
    return kvprintf(vga_out, NULL, format, args);
}
