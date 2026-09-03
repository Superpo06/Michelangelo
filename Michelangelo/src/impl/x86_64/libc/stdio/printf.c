#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <libs/stdio.h>
#include <libs/string.h>

bool print(const char* data, size_t length) {
	const unsigned char* bytes = (const unsigned char*) data;
	for (size_t i = 0; i < length; i++)
		if (putchar(bytes[i]) == EOF)
			return false;
	return true;
}

int printf(const char* format, ...)
{
	va_list args;
	va_start(args, format);

	int result = vprintf(format, args);

	va_end(args);
	return result;
}
/*
void log_message(const char* fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	vprintf(fmt, args);

	va_end(args);
}*/