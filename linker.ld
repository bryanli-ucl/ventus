ENTRY(loader)

OUTPUT_FORMAT(elf32-i386)
OUTPUT_ARCH(i386:i386)

SECTIONS {
    . = 0x0100000;

    .text ALIGN(4K) :AT(ADDR(.text)){
        *(.multiboot)
        *(.text*)
        *(.rodata*)
    }

    .data ALIGN(4K) :{
        *(.data*)
    }

    .ctors : ALIGN(4) {
        PROVIDE(_ctors_start = .);
        KEEP(*(.init_array))
        KEEP(*(.init_array.*))
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.ctors))
        KEEP(*(.ctors.*))
        PROVIDE(_ctors_end = .);
    }

    .bss ALIGN(4K) :{
        *(COMMON)
        *(.bss*)
    }

    /DISCARD/ :{
        *(.fini_array*)
        *(.comment)
        *(.note*)
        *(.eh_frame)
        *(.gcc_except_table)
    }
}