#include "print.h"

void kernel_main(void) {
    volatile int dummy = 0; // prevents compiler from optimizing away
    print_clear();
    print_set_color(PRINT_COLOR_CYAN, PRINT_COLOR_BLACK);
    print_str("Yousk: Through heavens and earth, i alone am the honored one");
    (void)dummy; // suppress unused warning
}