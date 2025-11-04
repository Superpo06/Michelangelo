ENTRY(start)

SECTIONS
{
    . = 0x100;
    .boot :
    {
        KEEP(*(.multiboot_header))
    }
    . = 0x100000;
    .text ALIGN(4K) :
    {
        *(.text)
        *(.rodata)
    }
    
    .bss ALIGN(4K) :
    {
        __bss_start = .;
        *(.bss)
        *(COMMON)
        __bss_end = .;
    }
}