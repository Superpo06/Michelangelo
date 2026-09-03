#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <libs/stdio.h>
#include <libs/string.h>

void kvprintf_unsigned(void (*out)(char, void*), void* ctx, long long unsigned int number, int radix) {
    char buf[65]; /* enough for binary 64-bit + NUL */
    int pos = 0;
    if (radix < 2) radix = 10;
    /* special case zero */
    if (number == 0) {
        out('0', ctx);
        return;
    }
    while (number > 0 && pos < (int)sizeof(buf)-1) {
        unsigned long long rem = number % (unsigned)radix;
        number /= (unsigned)radix;
        buf[pos++] = g_HexChars[rem];
    }
    /* output reversed */
    while (--pos >= 0) out(buf[pos], ctx);
}

/* signed version */
void kvprintf_signed(void (*out)(char, void*), void* ctx, long long int number, int radix) {
    if (number < 0) {
        out('-', ctx);
        unsigned long long u = (unsigned long long)(-(number + 1)) + 1ULL;
        kvprintf_unsigned(out, ctx, u, radix);
    } else {
        kvprintf_unsigned(out, ctx, (unsigned long long)number, radix);
    }
}

int kvprintf(void (*out)(char, void*), void* ctx, const char* format, va_list args) {
    int state = PRINTF_STATE_NORMAL;
    int length = PRINTF_LENGTH_DEFAULT;
    int radix = 10;
    bool sign = false;
    bool number = false;

    while (*format) {
        switch (state) {
            case PRINTF_STATE_NORMAL:
                if (*format == '%') {
                    state = PRINTF_STATE_LENGTH;
                    length = PRINTF_LENGTH_DEFAULT;
                } else {
                    out(*format, ctx);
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
                } else {
                    goto spec;
                }
                break;

            case PRINTF_STATE_LENGTH_LONG:
                if (*format == 'l') {
                    length = PRINTF_LENGTH_LONG_LONG;
                    state = PRINTF_STATE_SPEC_;
                } else {
                    goto spec;
                }
                break;

            case PRINTF_STATE_SPEC_:
            spec:
                switch (*format) {
                    case 'c':
                        out((char)va_arg(args, int), ctx);
                        break;

                    case 's':
                        char* str = va_arg(args, char*);

                        if (!str)
                            str = "(null)";

                        while (*str)
                            out(*str++, ctx);
                        break;

                    case '%':
                        out('%', ctx);
                        break;

                    case 'd':
                    case 'i':
                        radix = 10;
                        sign = true;
                        number = true;
                        break;

                    case 'u':
                        radix = 10;
                        sign = false;
                        number = true;
                        break;

                    case 'x':
                    case 'X':
                    case 'p':
                        radix = 16;
                        sign = false;
                        number = true;
                        break;

                    case 'o':
                        radix = 8;
                        sign = false;
                        number = true;
                        break;

                    default:
                        out('%', ctx);
                        out(*format, ctx);
                        break;
                }

                if (number) {
                    if (sign) {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT:
                                kvprintf_signed(out, ctx, va_arg(args, int), radix);
                                break;

                            case PRINTF_LENGTH_LONG:
                                kvprintf_signed(out, ctx, va_arg(args, long), radix);
                                break;

                            case PRINTF_LENGTH_LONG_LONG:
                                kvprintf_signed(out, ctx, va_arg(args, long long), radix);
                                break;
                        }
                    } else {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT:
                                kvprintf_unsigned(out, ctx,
                                    va_arg(args, unsigned int),
                                    radix
                                );
                                break;

                            case PRINTF_LENGTH_LONG:
                                kvprintf_unsigned(out, ctx,
                                    va_arg(args, unsigned long),
                                    radix
                                );
                                break;

                            case PRINTF_LENGTH_LONG_LONG:
                                kvprintf_unsigned(out, ctx,
                                    va_arg(args, unsigned long long),
                                    radix
                                );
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

    return 0;
}