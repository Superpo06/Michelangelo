#ifndef _KERNEL_TTY_H
#define _KERNEL_TTY_H

#include <stddef.h>
#include <stdint.h>

/* * VGA text-mode dimensions. */
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* * VGA color values. */
typedef enum {
    PRINT_COLOR_BLACK = 0,
    PRINT_COLOR_BLUE = 1,
    PRINT_COLOR_GREEN = 2,
    PRINT_COLOR_CYAN = 3,
    PRINT_COLOR_RED = 4,
    PRINT_COLOR_MAGENTA = 5,
    PRINT_COLOR_BROWN = 6,
    PRINT_COLOR_LIGHT_GRAY = 7,
    PRINT_COLOR_DARK_GRAY = 8,
    PRINT_COLOR_LIGHT_BLUE = 9,
    PRINT_COLOR_LIGHT_GREEN = 10,
    PRINT_COLOR_LIGHT_CYAN = 11,
    PRINT_COLOR_LIGHT_RED = 12,
    PRINT_COLOR_PINK = 13,
    PRINT_COLOR_YELLOW = 14,
    PRINT_COLOR_WHITE = 15 } vga_color_t;

typedef struct Char {
    uint8_t character;
    uint8_t color;
} Char;

_Static_assert(sizeof(Char) == 2, "Char must be exactly 2 bytes");
/* * Initialize the terminal. */
void terminal_initialize(void);
/* * Clear the entire terminal screen. */
void terminal_clear(void);
/* * Clear a single row. */
void terminal_clear_row(size_t row);
/* * Scroll the terminal upward by the specified number of lines. */
void terminal_scroll(size_t lines);
/* * Set the current terminal foreground/background color. */
void terminal_set_color(uint8_t foreground, uint8_t background);
/* * Write a character at an explicit screen position. *
 * * This does NOT modify the terminal cursor. */
void terminal_putentryat( char character, uint8_t color, size_t x, size_t y );
/* * Write a character using the terminal cursor. *
 * * Handles: * \n * \r * \t * normal characters */
void terminal_putchar(char character);
/* * Write exactly `size` characters. */
void terminal_write( const char* data, size_t size );
/* * Write a null-terminated string. */
void terminal_writestring( const char* data );
/* * Read a character from VGA memory. */
char terminal_getchar( size_t x, size_t y );
/* * Read the color from VGA memory. */
uint8_t terminal_getcolor( size_t x, size_t y );
/* * Get the current cursor position. */
size_t terminal_get_row(void); size_t terminal_get_column(void);

#endif