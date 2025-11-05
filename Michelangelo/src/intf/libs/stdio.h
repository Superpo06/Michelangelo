#ifndef _STDIO_H
#define _STDIO_H 1

#include <stdbool.h>
#include <stdarg.h>
#include <stdint.h>
#include <libs/string.h>

#define EOF (-1)

#define PRINTF_STATE_NORMAL 0
#define PRINTF_STATE_LENGTH 1
#define PRINTF_STATE_LENGTH_SHORT 2
#define PRINTF_STATE_LENGTH_LONG 3
#define PRINTF_STATE_SPEC_ 4

#define PRINTF_LENGTH_DEFAULT       0
#define PRINTF_LENGTH_SHORT_SHORT   1
#define PRINTF_LENGTH_SHORT         2
#define PRINTF_LENGTH_LONG_LONG     3
#define PRINTF_LENGTH_LONG          4

#ifdef __cplusplus
extern "C" {
#endif

enum{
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
    PRINT_COLOR_WHITE = 15,
};

void clear_row(size_t row);
void clear_screen() ;
void scroll(size_t lines);
void putchr_colored(size_t x, size_t y, char c, uint8_t color);
void putchr(size_t x, size_t y, char c);
void putc(char c);
void puts(char* str);
void putcolor(size_t x, size_t y, uint8_t color);
uint8_t getchar(size_t x, size_t y);
uint8_t getcolor(size_t x, size_t y);
void printf_unsigned(unsigned long long number, int radix);
void printf_signed(long long number, int radix);
void printf(const char* format, ...);

#ifdef __cplusplus
}
#endif

#endif
