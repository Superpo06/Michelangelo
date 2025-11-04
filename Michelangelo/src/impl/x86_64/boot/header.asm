section .multiboot_header
header_start:
    ; magic number that multiboot2 searches for - maybe different for other booters
    dd 0xe85250d6

    dd 0 ; protected mode for i386
    ; header_length
    dd header_end - header_start

    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))

    ; end tags
    dw 0
    dw 0
    dd 8
header_end:
