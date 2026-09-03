#include <stddef.h>
#include <stdint.h>

#include <tty.h>

/*
 * VGA text-mode memory starts at physical address 0xB8000.
 *
 * Each screen cell is:
 *
 *     8 bits  character
 *     8 bits  color
 *
 * Therefore one Char is exactly 2 bytes.
 */
static volatile struct Char* const VGA_MEMORY = (volatile struct Char*)0xB8000;

static size_t terminal_row = 0;
static size_t terminal_column = 0;

static uint8_t terminal_color = PRINT_COLOR_WHITE | (PRINT_COLOR_BLACK << 4);

static uint8_t make_color(uint8_t foreground, uint8_t background) {
    return (foreground & 0x0F) | ((background & 0x0F) << 4);
}

void terminal_initialize(void) {
    terminal_row = 0;
    terminal_column = 0;

    terminal_color = make_color(PRINT_COLOR_LIGHT_GRAY, PRINT_COLOR_BLACK);
    terminal_clear();
}

void terminal_set_color(uint8_t foreground, uint8_t background) {
    terminal_color = make_color(foreground, background);
}

void terminal_putcolor(size_t x, size_t y, uint8_t color) {
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT) return;
    size_t idx = y * VGA_HEIGHT + x;
    VGA_MEMORY[idx].color = color;
}

void terminal_putentryat(char character, uint8_t color, size_t x, size_t y) {
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT)return;
    size_t index = y * VGA_WIDTH + x;
    VGA_MEMORY[index].character = (uint8_t)character;
    VGA_MEMORY[index].color = color;
}

void terminal_clear_row(size_t row) {
    if (row >= VGA_HEIGHT) return;

    for (size_t column = 0; column < VGA_WIDTH; ++column) {
        terminal_putentryat(' ', terminal_color, column, row);
    }
}

void terminal_clear(void) {
    for (size_t row = 0; row < VGA_HEIGHT; ++row) {
        terminal_clear_row(row);
    }

    terminal_row = 0;
    terminal_column = 0;
}

void terminal_scroll(size_t lines) {
    if (lines == 0)return;

    if (lines >= VGA_HEIGHT) {
        terminal_clear();
        return;
    }

    for (size_t y = lines; y < VGA_HEIGHT; ++y) {
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            size_t destination = (y - lines) * VGA_WIDTH + x;
            size_t source = y * VGA_WIDTH + x;
            VGA_MEMORY[destination] = VGA_MEMORY[source];
        }
    }

    for (size_t y = VGA_HEIGHT - lines; y < VGA_HEIGHT; ++y) {
        terminal_clear_row(y);
    }

    if (terminal_row >= lines)
        terminal_row -= lines;
    else
        terminal_row = 0;
}

void terminal_putchar(char character) {
    switch (character) {
        case '\n':
            terminal_column = 0;
            terminal_row++;
            break;
        case '\r':
            terminal_column = 0;
            break;
        case '\t': {
            size_t spaces = 4 - (terminal_column % 4);

            for (size_t i = 0; i < spaces; ++i) {
                terminal_putchar(' ');
            }

            return;
        }

        default:
            terminal_putentryat(character, terminal_color, terminal_column, terminal_row);
            terminal_column++;
            if (terminal_column >= VGA_WIDTH) {
                terminal_column = 0;
                terminal_row++;
            }

            break;
    }
    if (terminal_row >= VGA_HEIGHT) {
        terminal_scroll(terminal_row - (VGA_HEIGHT - 1));
    }
}

void terminal_write(const char* data, size_t size) {
    if (data == NULL) return;

    for (size_t i = 0; i < size; ++i) {
        terminal_putchar(data[i]);
    }
}

void terminal_writestring(const char* data) {
    if (data == NULL) return;

    while (*data != '\0') {
        terminal_putchar(*data);
        ++data;
    }
}

char terminal_getchar(size_t x, size_t y) {
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT) return 0;
    size_t index = y * VGA_WIDTH + x;
    return (char)VGA_MEMORY[index].character;
}

uint8_t terminal_getcolor(size_t x, size_t y) {
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT)return 0;
    size_t index = y * VGA_WIDTH + x;
    return VGA_MEMORY[index].color;
}

size_t terminal_get_row(void) {
    return terminal_row;
}

size_t terminal_get_column(void) {
    return terminal_column;
}