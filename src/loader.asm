# loader.asm
.set MAGIC_NUM, 0x1BADB002
.set FLAG, (1 << 0 | 1 << 1)
.set CHECKSUM, -(MAGIC_NUM + FLAG)

.section .multiboot
    .long MAGIC_NUM
    .long FLAG
    .long CHECKSUM

.section .text
.extern _start
.extern _call_all_constructors
.global loader

loader:

    cli
    fninit

    mov $kernel_stack, %esp

    call _call_all_constructors

    push %eax # MAGIC_NUM
    push %ebx # Grub Structure Pointer
    call _start

_stop:
    cli
    hlt
    jmp _stop

.section .bss
.space 2 * 1024 * 1024
kernel_stack:

.section .data
