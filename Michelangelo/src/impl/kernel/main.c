#include <tty.h>
#include <libs/stdio.h>

void kernel_main(void) {
    /*print_clear();
    print_set_color(PRINT_COLOR_CYAN, PRINT_COLOR_WHITE);
    print_str("Yousk: Through heavens and earth, i alone am the honored one\n");
    print_str("works");*/
    terminal_initialize();
    terminal_writestring("Yousk2: ao no justsu........................................................................................................................");
}