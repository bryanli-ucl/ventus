# interrupt_stubs.asm
.set IRQ_BASE, 0x20

.section .text
.extern __ZN6ventus8hardware17interrupt_manager24handle_interrupt_wrapperEh

.macro M_HANDLE_INTERRUPT_REQUEST inum
.global __ZN6ventus8hardware17interrupt_manager28handle_interrupt_request\inum\()Ev
__ZN6ventus8hardware17interrupt_manager28handle_interrupt_request\inum\()Ev:
    cli
    pushal 
    pushl %ds
    pushl %es
    pushl %fs
    pushl %gs
    
    pushl $(\inum + IRQ_BASE)
    call __ZN6ventus8hardware17interrupt_manager24handle_interrupt_wrapperEh
    addl $4, %esp
    
    popl %gs
    popl %fs
    popl %es
    popl %ds
    popal
    
    iret
.endm

.macro M_HANDLE_INTERRUPT_EXCEPTION inum
.global __ZN6ventus8hardware17interrupt_manager30handle_interrupt_exception\inum\()Ev
__ZN6ventus8hardware17interrupt_manager30handle_interrupt_exception\inum\()Ev:
    cli
    pushal 
    pushl %ds
    pushl %es
    pushl %fs
    pushl %gs
    
    pushl $(\inum)
    call __ZN6ventus8hardware17interrupt_manager24handle_interrupt_wrapperEh
    addl $4, %esp
    
    popl %gs
    popl %fs
    popl %es
    popl %ds
    popal
    
    iret
.endm
M_HANDLE_INTERRUPT_REQUEST 0x00
M_HANDLE_INTERRUPT_REQUEST 0x01
M_HANDLE_INTERRUPT_REQUEST 0x02
M_HANDLE_INTERRUPT_REQUEST 0x03
M_HANDLE_INTERRUPT_REQUEST 0x04
M_HANDLE_INTERRUPT_REQUEST 0x05
M_HANDLE_INTERRUPT_REQUEST 0x06
M_HANDLE_INTERRUPT_REQUEST 0x07
M_HANDLE_INTERRUPT_REQUEST 0x08
M_HANDLE_INTERRUPT_REQUEST 0x09
M_HANDLE_INTERRUPT_REQUEST 0x0A
M_HANDLE_INTERRUPT_REQUEST 0x0B
M_HANDLE_INTERRUPT_REQUEST 0x0C
M_HANDLE_INTERRUPT_REQUEST 0x0D
M_HANDLE_INTERRUPT_REQUEST 0x0E
M_HANDLE_INTERRUPT_REQUEST 0x0F

M_HANDLE_INTERRUPT_EXCEPTION 0x00
M_HANDLE_INTERRUPT_EXCEPTION 0x01
M_HANDLE_INTERRUPT_EXCEPTION 0x02
M_HANDLE_INTERRUPT_EXCEPTION 0x03
M_HANDLE_INTERRUPT_EXCEPTION 0x04
M_HANDLE_INTERRUPT_EXCEPTION 0x05
M_HANDLE_INTERRUPT_EXCEPTION 0x06
M_HANDLE_INTERRUPT_EXCEPTION 0x07
M_HANDLE_INTERRUPT_EXCEPTION 0x08
M_HANDLE_INTERRUPT_EXCEPTION 0x09
M_HANDLE_INTERRUPT_EXCEPTION 0x0A
M_HANDLE_INTERRUPT_EXCEPTION 0x0B
M_HANDLE_INTERRUPT_EXCEPTION 0x0C
M_HANDLE_INTERRUPT_EXCEPTION 0x0D
M_HANDLE_INTERRUPT_EXCEPTION 0x0E
M_HANDLE_INTERRUPT_EXCEPTION 0x0F
M_HANDLE_INTERRUPT_EXCEPTION 0x10
M_HANDLE_INTERRUPT_EXCEPTION 0x11
M_HANDLE_INTERRUPT_EXCEPTION 0x12
M_HANDLE_INTERRUPT_EXCEPTION 0x13

