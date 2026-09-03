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

static const size_t NUM_COLS = 80;
static const size_t NUM_ROWS = 25;

struct Char {
    uint8_t character;
    uint8_t color;
};

extern volatile struct Char* const vga_buffer;

extern size_t col;
extern size_t row;
extern uint8_t terminal_color;

static const char g_HexChars[] = "0123456789abcdef";

void vga_out(char c, void* ctx);
int putchar(int c);
int puts(const char* str);
void printf_unsigned(unsigned long long number, int radix);
void printf_signed(long long number, int radix);
int printf(const char* format, ...);
int vprintf(const char* format, va_list args);
void kvprintf_unsigned(void (*out)(char, void*), void* ctx, long long unsigned int number, int radix);
void kvprintf_signed(void (*out)(char, void*), void* ctx, long long int number, int radix);

int sprintf(char* buffer, const char* fmt, ...);
/*char buf[64];

sprintf(buf, "%d", 42);*/
int vsprintf(char* buffer, const char* fmt, va_list args);
int snprintf(char* buffer, size_t size, const char* fmt, ...);
/*char buf[8];

snprintf(buf, sizeof(buf),
         "Hello world");*/
int vsnprintf(char* buffer, size_t size, const char* fmt, va_list args);
/*int fprintf(FILE* stream, const char* fmt, ...);
int vfprintf(FILE* stream, const char* fmt, va_list args);*/
int kvprintf(void (*out)(char, void*), void* ctx, const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif
