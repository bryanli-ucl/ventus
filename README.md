# Ventus OS

A small x86 kernel built from scratch in C++ and x86 Assembly.

## Highlights

- Boots as a 32-bit Multiboot kernel through GRUB.
- Sets up a custom Global Descriptor Table (GDT) for protected-mode segmentation.
- Builds and loads an Interrupt Descriptor Table (IDT) with CPU exception and hardware IRQ entries.
- Remaps and controls the Programmable Interrupt Controller (PIC).
- Handles timer and keyboard interrupts through a small interrupt-handler abstraction.
- Reads keyboard input through PS/2 I/O ports and prints typed characters to the screen.
- Writes directly to VGA text memory for basic display output and logging.
- Uses a linker script to define the kernel memory layout and page-aligned sections.
- Runs in QEMU for fast boot, debug, and emulator-based testing workflows.

## Demo

### Boot Screen

![Ventus boot screen](docs/assets/start_up.png)

### Keyboard Interrupt Demo

<video src="docs/assets/keyboard_test.webm" controls>
  Keyboard interrupt demo
</video>

## Why I Built This

As a robotics and embedded systems student, I wanted to understand what exists beneath drivers, middleware, and operating systems. Building a kernel from scratch helped me understand bootstrapping, memory layout, interrupts, hardware communication, and system behavior without a standard runtime underneath.

The goal is educational and portfolio-oriented. Ventus is intentionally presented as a small kernel, not as a general-purpose OS.

## System Components

| Component | Purpose |
|-----------|---------|
| GDT | Protected-mode segmentation |
| IDT | Interrupt dispatch for exceptions and IRQs |
| PIC | Hardware interrupt control, remapping, masking, and EOI |
| Keyboard Driver | PS/2 keyboard input through scancodes |
| VGA Driver | Text-mode screen output and logging |
| Port I/O | Hardware communication through `in` and `out` instructions |
| GRUB + Multiboot | Bootloading into the kernel entry path |
| QEMU | Emulator workflow for running and debugging |

## Architecture

Ventus is organized around a minimal freestanding kernel path:

```text
GRUB / Multiboot
    |
    v
src/loader.asm
    |
    v
src/kernel.cpp
    |
    +--> GDT setup
    |
    +--> IDT setup
    |       |
    |       v
    |   Interrupt stubs
    |       |
    |       v
    |   IRQ dispatch
    |
    +--> Drivers
            |
            +--> Keyboard input
            +--> VGA output
            +--> Port I/O
```

- `src/loader.asm` defines the Multiboot header, disables interrupts during early boot, sets up a kernel stack, runs global constructors, and transfers control to the C++ kernel entry point.
- `src/kernel.cpp` initializes the core runtime pieces: VGA output, GDT, IDT, interrupt enabling, PIC masking, and driver activation.
- `src/gdt.cpp` and `include/gdt.hpp` define and load the GDT entries used by the kernel.
- `src/hardware/interrupts.cpp`, `src/hardware/interrupts_stubs.asm`, and `include/hardware/interrupts.hpp` build the IDT, provide interrupt stubs, dispatch handlers, and send end-of-interrupt signals to the PIC.
- `src/drivers/keyboard.cpp` implements a PS/2 keyboard driver that reads scancodes from port `0x60` and reports key events to a keyboard event handler.
- `src/hardware/display/` provides VGA text-mode output, display regions, and logging helpers.
- `src/hardware/port.cpp` and `include/hardware/port.hpp` wrap `in` and `out` port I/O instructions for 8-bit, 16-bit, and 32-bit accesses.
- `linker.ld` places the kernel at `0x00100000` and aligns major sections on 4 KiB boundaries, which provides a foundation for later paging and virtual-memory work.

## Features

- Freestanding 32-bit x86 kernel entry path.
- Custom GDT initialization.
- IDT setup for CPU exceptions and hardware interrupt requests.
- PIC initialization, IRQ remapping, masking, and EOI handling.
- Interrupt dispatch through registered C++ handler objects.
- PS/2 keyboard input.
- Basic timer interrupt handler.
- VGA text-mode screen output and logging.
- Basic port I/O wrappers.
- GRUB ISO boot path and QEMU run/debug targets.
- Early memory-layout groundwork through a custom linker script and aligned sections.

## Build and Run Instructions

Install a 32-bit-capable GCC/binutils toolchain, GRUB rescue tooling, and QEMU. On many Linux systems, the required packages are named similarly to:

```sh
sudo apt install build-essential binutils grub-pc-bin xorriso qemu-system-x86
```

Build the bootable ISO:

```sh
make
```

Run the ISO in QEMU:

```sh
make run
```

Start QEMU in a debugger-friendly mode, waiting for a GDB connection:

```sh
make debug
```

Run the kernel binary directly with QEMU:

```sh
make run-bin
```

Remove generated build artifacts:

```sh
make clean
```

## Tech Stack

- C++ in freestanding mode
- x86 Assembly
- GNU Make
- GNU assembler and linker
- Custom linker script
- GRUB Multiboot boot flow
- QEMU
- VGA text mode
- x86 port I/O

## What I Learned

- How Multiboot hands control to a kernel and how early boot code prepares a stack before entering C++.
- How GDT entries describe protected-mode code and data segments.
- How an IDT connects CPU exceptions and IRQs to kernel handlers.
- How PIC remapping and masking affect hardware interrupt delivery.
- How keyboard input arrives through PS/2 scancodes and I/O ports.
- How to work without the standard runtime, exceptions, RTTI, or normal userspace debugging assumptions.
- How linker scripts shape kernel placement, section alignment, and the groundwork needed for paging.

## Future Work

- Add explicit paging structures and enable virtual memory.
- Expand memory management beyond the current linker-defined layout.
- Add more device drivers, such as serial output or disk access.
- Improve debugging documentation with a GDB workflow.
- Add automated smoke checks for build artifacts where practical.
- Rename the GRUB menu entry to match Ventus consistently.
