#include <libs/stdio.h>

void kernel_main(void) {
    clear_screen();
    putc('A');
    
    printf("Yousk2: Through heavens and earth, I alone am the honored one\n");
    int i = 0;
    for(i = 0; i < 10; i++){
        printf("Yousk: ao no justsu: %d\n", i);
    }
    //printf("%d %i %x %p %o %hd %hi %hhu %hhd\n", 1234, -5678, 0xdead, 0xbeef, 012354, (short)27, (short)-42, (unsigned char)20, (char)-10);
}