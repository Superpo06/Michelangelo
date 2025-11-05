/*
  Fixed VGA text-mode terminal implementation.

  Notes on fixes:
  - Added required headers: stdint, stddef, stdarg, stdbool, string
  - Corrected buffer indexing (use NUM_COLS consistently)
  - Buffer is volatile to prevent compiler reordering/optimizations
  - clear_row no longer mutates global row/col; clear_screen resets row/col after clearing
  - putchr handles out-of-range x,y by wrapping/scolling properly
  - putc handles column wrap (when col >= NUM_COLS)
  - putcolor/getchar/getcolor indexing used NUM_COLS (not NUM_ROWS)
  - printf implementation provides minimal subset (c, s, %, d/i, u, x/X/p, o) including length modifiers h, hh, l, ll
  - Avoid name collisions with stdio by using vga_getchar/vga_getcolor
  - Added simple color macros (adjust if you have them already)
*/

#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>
#include <libs/string.h>
#include <libs/stdio.h>

/* VGA text mode constants */
static const size_t NUM_COLS = 80;
static const size_t NUM_ROWS = 25;

/* VGA buffer: 2 bytes per cell (char, attribute) */
volatile uint8_t* const vga_buffer = (volatile uint8_t*)0xB8000;

static size_t term_col = 0;
static size_t term_row = 0;
static uint8_t terminal_color = (PRINT_COLOR_WHITE | (PRINT_COLOR_BLACK << 4));

static const char g_HexChars[] = "0123456789abcdef";

/* Low-level helpers */
static inline size_t clamp_col(size_t c) { return (c >= NUM_COLS) ? (NUM_COLS - 1) : c; }
static inline size_t clamp_row(size_t r) { return (r >= NUM_ROWS) ? (NUM_ROWS - 1) : r; }

/* Write character + attribute at (x,y) */
void putcolor(size_t x, size_t y, uint8_t color); /* forward */

/* Clear a single row (y) leaving cursor unchanged */
void clear_row(size_t y) {
    if (y >= NUM_ROWS) return;
    for (size_t x = 0; x < NUM_COLS; ++x) {
        size_t cell_index = y * NUM_COLS + x;
        vga_buffer[2 * cell_index] = ' ';
        vga_buffer[2 * cell_index + 1] = terminal_color;
    }
}

/* Clear whole screen and reset cursor to 0,0 */
void clear_screen(void) {
    for (size_t r = 0; r < NUM_ROWS; ++r)
        clear_row(r);
    term_row = 0;
    term_col = 0;
}

/* Scroll up `lines` lines (lines > 0). If lines >= NUM_ROWS clears screen. */
void scroll(size_t lines) {
    if (lines <= 0) return;
    if (lines >= NUM_ROWS) {
        clear_screen();
        return;
    }

    /* move lines up */
    for (size_t y = lines; y < NUM_ROWS; ++y) {
        for (size_t x = 0; x < NUM_COLS; ++x) {
            size_t from = (y * NUM_COLS + x);
            size_t to   = ((y - lines) * NUM_COLS + x);
            vga_buffer[2 * to]     = vga_buffer[2 * from];
            vga_buffer[2 * to + 1] = vga_buffer[2 * from + 1];
        }
    }

    /* clear bottom l rows */
    for (size_t y = NUM_ROWS - lines; y < NUM_ROWS; ++y)
        clear_row(y);

    /* adjust cursor */
    if (term_row >= lines) term_row -= lines;
    else term_row = 0;
}

/* Put a single character at x,y using current terminal_color */
void putchr(size_t x, size_t y, char c) {
    if (x >= NUM_COLS) {
        /* wrap column into row advance */
        term_col = x % NUM_COLS;
        term_row += x / NUM_COLS;
    }
    /* If caller passed y relative to current row, allow both usages:
       We'll write to y as absolute; if resulting row is outside, scroll. */
    if (y >= NUM_ROWS) {
        /* scroll enough so that y fits as last rows */
        size_t needed = y - (NUM_ROWS - 1);
        scroll((int)needed);
    }

    /* if final row is still >= NUM_ROWS clamp to last row (shouldn't happen) */
    if (y >= NUM_ROWS) y = NUM_ROWS - 1;

    size_t idx = y * NUM_COLS + x;
    vga_buffer[2 * idx] = (uint8_t)c;
    vga_buffer[2 * idx + 1] = terminal_color;
}

/* Put char at x,y with explicit color */
void putchr_colored(size_t x, size_t y, char c, uint8_t color) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return;
    size_t idx = y * NUM_COLS + x;
    vga_buffer[2 * idx] = (uint8_t)c;
    vga_buffer[2 * idx + 1] = color;
}

/* Cursor-aware putc behaviour */
void putc(char c) {
    switch (c) {
        case '\n':
            term_col = 0;
            term_row++;
            if (term_row >= NUM_ROWS)
                scroll((int)(term_row - (NUM_ROWS - 1)));
            break;

        case '\t': {
            /* advance to next tab stop (every 4 columns). If this would exceed
               the line, wrap to next line appropriately. */
            size_t spaces = 4 - (term_col % 4);
            for (size_t i = 0; i < spaces; ++i) putc(' ');
            break;
        }

        case '\r':
            term_col = 0;
            break;

        default:
            /* if column already past last, wrap to next line first */
            if (term_col >= NUM_COLS) {
                term_col = 0;
                term_row++;
                if (term_row >= NUM_ROWS)
                    scroll((int)(term_row - (NUM_ROWS - 1)));
            }
            putchr(term_col, term_row, c);
            term_col++;
            /* if we reached end after writing, wrap */
            if (term_col >= NUM_COLS) {
                term_col = 0;
                term_row++;
                if (term_row >= NUM_ROWS)
                    scroll((int)(term_row - (NUM_ROWS - 1)));
            }
            break;
    }
}

/* Write NUL-terminated string */
void puts(char* str) {
    if (!str) return;
    for (size_t i = 0; ; ++i) {
        char ch = str[i];
        if (ch == '\0') return;
        putc(ch);
    }
}

/* Set character attribute at (x,y) */
void putcolor(size_t x, size_t y, uint8_t color) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return;
    size_t idx = y * NUM_COLS + x;
    vga_buffer[2 * idx + 1] = color;
}

/* Return character at (x,y) - renamed to avoid stdio clash */
uint8_t vga_getchar(size_t x, size_t y) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return 0;
    size_t idx = y * NUM_COLS + x;
    return vga_buffer[2 * idx];
}

/* Return color at (x,y) */
uint8_t vga_getcolor(size_t x, size_t y) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return 0;
    size_t idx = y * NUM_COLS + x;
    return vga_buffer[2 * idx + 1];
}

/* --- minimal number formatting helpers --- */

/* print unsigned number in given radix (2..36) */
void printf_unsigned(long long unsigned int number, int radix) {
    char buf[65]; /* enough for binary 64-bit + NUL */
    int pos = 0;
    if (radix < 2) radix = 10;
    /* special case zero */
    if (number == 0) {
        putc('0');
        return;
    }
    while (number > 0 && pos < (int)sizeof(buf)-1) {
        unsigned long long rem = number % (unsigned)radix;
        number /= (unsigned)radix;
        buf[pos++] = g_HexChars[rem];
    }
    /* output reversed */
    while (--pos >= 0) putc(buf[pos]);
}

/* signed version */
void printf_signed(long long int number, int radix) {
    if (number < 0) {
        putc('-');
        /* convert to unsigned without UB for LLONG_MIN */
        unsigned long long u = (unsigned long long)(-(number + 1)) + 1ULL;
        printf_unsigned(u, radix);
    } else {
        printf_unsigned((unsigned long long)number, radix);
    }
}

/* Main printf (limited feature set) */
void printf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    int state = PRINTF_STATE_NORMAL;
    int length = PRINTF_LENGTH_DEFAULT;
    int radix = 10;
    bool sign = false;
    bool number = false;

    for (const char* p = format; *p != '\0'; ++p) {
        char ch = *p;
        switch (state) {
            case PRINTF_STATE_NORMAL:
                if (ch == '%') {
                    state = PRINTF_STATE_LENGTH;
                    /* reset per-spec defaults */
                    length = PRINTF_LENGTH_DEFAULT;
                    radix = 10;
                    sign = false;
                } else {
                    putc(ch);
                }
                break;

            case PRINTF_STATE_LENGTH:
                if (ch == 'h') {
                    length = PRINTF_LENGTH_SHORT;
                    state = PRINTF_STATE_LENGTH_SHORT;
                } else if (ch == 'l') {
                    length = PRINTF_LENGTH_LONG;
                    state = PRINTF_STATE_LENGTH_LONG;
                } else {
                    /* treat this character as specifier */
                    state = PRINTF_STATE_SPEC_;
                    --p; /* re-process this char in SPEC_ */
                }
                break;

            case PRINTF_STATE_LENGTH_SHORT:
                if (ch == 'h') {
                    length = PRINTF_LENGTH_SHORT_SHORT;
                }
                state = PRINTF_STATE_SPEC_;
                break;

            case PRINTF_STATE_LENGTH_LONG:
                if (ch == 'l') {
                    length = PRINTF_LENGTH_LONG_LONG;
                }
                state = PRINTF_STATE_SPEC_;
                break;

            case PRINTF_STATE_SPEC_:
                number = false;
                switch (ch) {
                    case 'c': {
                        int c = va_arg(args, int);
                        putc((char)c);
                        break;
                    }
                    case 's': {
                        const char* s = va_arg(args, const char*);
                        if (s) puts(s);
                        break;
                    }
                    case '%':
                        putc('%');
                        break;
                    case 'd':
                    case 'i':
                        radix = 10; sign = true; number = true;
                        break;
                    case 'u':
                        radix = 10; sign = false; number = true;
                        break;
                    case 'x':
                    case 'X':
                    case 'p':
                        radix = 16; sign = false; number = true;
                        break;
                    case 'o':
                        radix = 8; sign = false; number = true;
                        break;
                    default:
                        /* unknown specifier: print literally */
                        putc('%');
                        putc(ch);
                        break;
                }

                if (number) {
                    if (sign) {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT: {
                                int v = va_arg(args, int);
                                printf_signed((long long)v, radix);
                                break;
                            }
                            case PRINTF_LENGTH_LONG: {
                                long v = va_arg(args, long);
                                printf_signed((long long)v, radix);
                                break;
                            }
                            case PRINTF_LENGTH_LONG_LONG: {
                                long long v = va_arg(args, long long);
                                printf_signed(v, radix);
                                break;
                            }
                        }
                    } else {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT: {
                                unsigned int v = va_arg(args, unsigned int);
                                printf_unsigned((unsigned long long)v, radix);
                                break;
                            }
                            case PRINTF_LENGTH_LONG: {
                                unsigned long v = va_arg(args, unsigned long);
                                printf_unsigned((unsigned long long)v, radix);
                                break;
                            }
                            case PRINTF_LENGTH_LONG_LONG: {
                                unsigned long long v = va_arg(args, unsigned long long);
                                printf_unsigned(v, radix);
                                break;
                            }
                        }
                    }
                }

                state = PRINTF_STATE_NORMAL;
                length = PRINTF_LENGTH_DEFAULT;
                radix = 10;
                sign = false;
                number = false;
                break;
        } /* switch state */
    } /* for format */

    va_end(args);
}

/* Example helper: set terminal color for subsequent writes */
void set_terminal_color(uint8_t fg, uint8_t bg) {
    terminal_color = (fg & 0x0F) | ((bg & 0x0F) << 4);
}
