#include <libs/stdio.h>

#if defined(__is_libk)
#include <tty.h>
#endif

int putchar(int ic) {
	char c = (char) ic;
#if defined(__is_libk)
	terminal_write(&c, sizeof(c));
#else
	// TODO: Implement stdio and the write system call.
#endif
	return ic;
}
