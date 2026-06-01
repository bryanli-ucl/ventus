# Ventus Portfolio Summary

Ventus is a small x86 kernel project focused on protected-mode bootstrapping, interrupt handling, keyboard input, and basic hardware I/O without a standard runtime.

## GitHub Repository Description

Small x86 kernel built from scratch in C++ and Assembly, featuring GDT/IDT setup, PIC interrupt handling, PS/2 keyboard input, VGA text output, and QEMU-based debugging.

## Resume Bullets

- Built a small x86 kernel from scratch, implementing GDT, IDT, interrupt handling, keyboard input, basic I/O, and early memory-layout groundwork for paging.
- Developed low-level C++ and assembly modules to understand protected mode, virtual memory concepts, and hardware-software interaction.
- Used emulator and Linux tooling to debug kernel boot, memory layout, and interrupt behaviour without standard runtime support.

## Short Project Description

Ventus is a freestanding 32-bit x86 kernel that boots through GRUB, initializes core descriptor tables, handles hardware interrupts, reads PS/2 keyboard input, and writes directly to VGA text memory. The project demonstrates low-level systems programming concepts while staying intentionally small and educational.
