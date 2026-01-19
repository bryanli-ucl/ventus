CC = cc
CXX = g++
LD = ld
AS = as

CC_PARA  = \
	-I include \
    -m32 \
    -nostdlib \
    -ffreestanding \
    -fno-use-cxa-atexit \
    -fno-exceptions \
    -fno-builtin \
    -fno-rtti \
    -fleading-underscore \
    -fno-pie \
    -fno-pic \
    -Wall \
    -Werror \
	-fno-tree-dce \
	-fno-devirtualize \
    -fno-threadsafe-statics \
    -fno-omit-frame-pointer \
	-mno-accumulate-outgoing-args\
    -mno-sse \
    -mno-mmx

CXX_PARA = ${CC_PARA}

ASM_PARA = \
	--32

LD_PARA  = \
	-melf_i386 \
	-no-pie

objs = \
	obj/loader.o \
	obj/kernel.o \
	obj/gdt.o \
	obj/drivers/driver.o \
	obj/drivers/keyboard.o \
	obj/drivers/system_clock.o\
	obj/hardware/port.o \
	obj/hardware/interrupts.o \
	obj/hardware/interrupts_stubs.o \
	obj/hardware/display/vga.o \
	obj/hardware/display/logger.o \
	obj/hardware/display/vga_regions.o \

PHONY += default
default: kernel.iso

obj/%.o: src/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXX_PARA) -o $@ -c $<

obj/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CC_PARA) -o $@ -c $<

obj/%.o: src/%.asm
	mkdir -p $(@D)
	$(AS) $(ASM_PARA) -o $@ $<

kernel.bin: linker.ld ${objs}
	ld ${LD_PARA} -T $< -o $@ ${objs}

kernel.iso: kernel.bin
	@rm iso/boot/kernel.bin || true
	cp kernel.bin iso/boot/
	grub-mkrescue -o kernel.iso iso/ --modules="multiboot normal configfile part_msdos fat iso9660" -d /usr/lib/grub/i386-pc

.PHONY += run
run: clean kernel.iso
	qemu-system-i386 \
	-cdrom kernel.iso \
	-m 256M \
	-d guest_errors \
	-no-reboot

.PHONY += debug
debug: kernel.iso
	qemu-system-i386 	\
	-cdrom kernel.iso	\
	-m 256M 			\
	-d guest_errors		\
	-s \
	-S

.PHONY += run-bin
run-bin: kernel.bin
	(killall qemu-system-i386 && sleep 1) || true
	qemu-system-i386 -kernel kernel.bin -m 256M -vga std -serial stdio

.PHONY += clean
clean:
	rm -rf obj kernel.bin kernel.iso
