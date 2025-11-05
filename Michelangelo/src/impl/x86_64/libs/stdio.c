#include <libs/stdio.h>

static const size_t NUM_COLS = 80;
static const size_t NUM_ROWS = 25;

volatile uint8_t* const vga_buffer = (volatile uint8_t*)0xB8000;

static size_t col = 0;
static size_t row = 0;
static uint8_t terminal_color = (PRINT_COLOR_WHITE | (PRINT_COLOR_BLACK << 4));

static const char g_HexChars[] = "0123456789abcdef";

void clear_row(size_t y) {
    if (y >= NUM_ROWS) return;

    for (size_t x = 0; x < NUM_COLS; ++x) {
        size_t cell_index = y * NUM_COLS + x;
        vga_buffer[2 * cell_index] = ' ';
        vga_buffer[2 * cell_index + 1] = terminal_color;
    }
}

void clear_screen(void) {
    for (size_t r = 0; r < NUM_ROWS; ++r){
        clear_row(r);
    }
    row = 0;
    col = 0;
}

void scroll(size_t lines) {
    if (lines <= 0) return;
    if (lines >= NUM_ROWS) {
        clear_screen();
        return;
    }

    for (size_t y = lines; y < NUM_ROWS; ++y) {
        for (size_t x = 0; x < NUM_COLS; ++x) {
            size_t from = (y * NUM_COLS + x);
            size_t to   = ((y - lines) * NUM_COLS + x);
            vga_buffer[2 * to]     = vga_buffer[2 * from];
            vga_buffer[2 * to + 1] = vga_buffer[2 * from + 1];
        }
    }

    for (size_t y = NUM_ROWS - lines; y < NUM_ROWS; ++y){
        clear_row(y);
    }
    
    if (row >= lines) row -= lines;
    else row = 0;
}

void putchr(size_t x, size_t y, char c) {
    if (x >= NUM_COLS) {
        col = x % NUM_COLS;
        row += x / NUM_COLS;
    }
    
    if (y >= NUM_ROWS) {
        size_t needed = y - (NUM_ROWS - 1);
        scroll((int)needed);
    }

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


void set_terminal_color(uint8_t fg, uint8_t bg) {
    terminal_color = (fg & 0x0F) | ((bg & 0x0F) << 4);
}

/* Cursor-aware putc behaviour */
void putc(char c) {
    switch (c) {
        case '\n':
            col = 0;
            row++;
            if (row >= NUM_ROWS)
                scroll((int)(row - (NUM_ROWS - 1)));
            break;

        case '\t': {
            size_t spaces = 4 - (col % 4);
            for (size_t i = 0; i < spaces; ++i) putc(' ');
            break;
        }

        case '\r':
            col = 0;
            break;

        default:
            if (col >= NUM_COLS) {
                col = 0;
                row++;
                if (row >= NUM_ROWS)
                    scroll((int)(row - (NUM_ROWS - 1)));
            }
            putchr(col, row, c);
            col++;
            
            if (col >= NUM_COLS) {
                col = 0;
                row++;
                if (row >= NUM_ROWS)
                    scroll((int)(row - (NUM_ROWS - 1)));
            }
            break;
    }
}


void puts(char* str) {
    if (!str) return;
    for (size_t i = 0; ; ++i) {
        char ch = str[i];
        if (ch == '\0') return;
        putc(ch);
    }
}


void putcolor(size_t x, size_t y, uint8_t color) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return;
    size_t idx = y * NUM_COLS + x;
    vga_buffer[2 * idx + 1] = color;
}


uint8_t vga_getchar(size_t x, size_t y) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return 0;
    size_t idx = y * NUM_COLS + x;
    return vga_buffer[2 * idx];
}


uint8_t vga_getcolor(size_t x, size_t y) {
    if (x >= NUM_COLS || y >= NUM_ROWS) return 0;
    size_t idx = y * NUM_COLS + x;
    return vga_buffer[2 * idx + 1];
}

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

    while(*format) {
        switch (state) {
            case PRINTF_STATE_NORMAL:
                if (*format == '%') {
                    state = PRINTF_STATE_LENGTH;
                    length = PRINTF_LENGTH_DEFAULT;
                } else {
                    putc(*format);
                }
                break;

            case PRINTF_STATE_LENGTH:
                if (*format == 'h') {
                    length = PRINTF_LENGTH_SHORT;
                    state = PRINTF_STATE_LENGTH_SHORT;
                } else if (*format == 'l') {
                    length = PRINTF_LENGTH_LONG;
                    state = PRINTF_STATE_LENGTH_LONG;
                } else {
                    goto spec;
                }
                break;

            case PRINTF_STATE_LENGTH_SHORT:
                if (*format == 'h') {
                    length = PRINTF_LENGTH_SHORT_SHORT;
                    state = PRINTF_STATE_SPEC_;
                }
                else goto spec;
                break;

            case PRINTF_STATE_LENGTH_LONG:
                if (*format == 'l') {
                    length = PRINTF_LENGTH_LONG_LONG;
                    state = PRINTF_STATE_SPEC_;
                }
                else goto spec;
                break;

            case PRINTF_STATE_SPEC_:
            spec:
                switch (*format) {
                    case 'c': {
                        putc((char)va_arg(args, int));
                        break;
                    }
                    case 's': {
                        puts(va_arg(args, char*));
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
                        putc('%');
                        putc(*format);
                        break;
                }

                if (number) {
                    if (sign) {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT: 
                                printf_signed(va_arg(args, int), radix);
                                break;
    
                            case PRINTF_LENGTH_LONG:
                                printf_signed(va_arg(args, long), radix);
                                break;
                            
                            case PRINTF_LENGTH_LONG_LONG:
                                printf_signed(va_arg(args, long long), radix);
                                break;
                            
                        }
                    } else {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT:
                                printf_unsigned( va_arg(args, unsigned int), radix);
                                break;
                            
                            case PRINTF_LENGTH_LONG:
                                printf_unsigned(va_arg(args, unsigned long), radix);
                                break;
                            
                            case PRINTF_LENGTH_LONG_LONG:
                                printf_unsigned(va_arg(args, unsigned long long), radix);
                                break;
                        }
                    }
                }

                state = PRINTF_STATE_NORMAL;
                length = PRINTF_LENGTH_DEFAULT;
                radix = 10;
                sign = false;
                number = false;
                break;
        }
        format++;
    }
    va_end(args);
}