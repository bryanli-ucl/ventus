// kernel.cpp

#include "gdt.hpp"

#include "common/types.hpp"

#include "drivers/driver.hpp"
#include "drivers/keyboard.hpp"
#include "drivers/system_clock.hpp"

#include "hardware/display/logger.hpp"
#include "hardware/display/vga_regions.hpp"
#include "hardware/interrupts.hpp"

using namespace ventus::common::types;

class print_key_keyboard_handler : public ventus::driver::keyboard_event_handler {
    private:
    ventus::hardware::display::screen& m_user = ventus::hardware::display::get_user_area();

    public:
    void key_pressed(char c) override {
        m_user.print(c);
        if (c == '\n') {
            m_user.print("> ");
        }
    }

    void key_released(char c) override {}
};

extern "C" void start(void* multiboot_structure, ventus::common::types::uint32_t magic_number) {

    ventus::hardware::display::screen& user = ventus::hardware::display::get_user_area();

    LOG_SECTION("==================== Ventus setup =====================");

    // GDT ...
    ventus::global_descriptor_table gdt;
    LOG_INFO("GDT initialized                                   [OK]");

    // IDT ...
    ventus::hardware::interrupt_manager idt(0x20, gdt);
    LOG_INFO("IDT initialized                                   [OK]");
    // check IDT
    if constexpr (true) {
        uint32_t eflags;
        asm volatile("pushf\n pop %0" : "=r"(eflags));
        LOG_DEBUG("EFLAGS before sti: ", eflags, "");
        idt.enable();
        asm volatile("pushf\n pop %0" : "=r"(eflags));
        LOG_DEBUG("EFLAGS after sti: ", eflags, "");
        if (eflags & 0x200) {
            LOG_DEBUG("Interrupts enabled (IF=1)                         [OK]");
        } else {
            LOG_FATAL("Interrupts NOT enabled (IF=0)                     [FATAL]");
        }
    }

    idt.set_pic_master_mask(0xFD);
    LOG_INFO("en int 0, 1                                       [OK]");

    // Drivers ...
    ventus::driver::driver_manager drv_mgr;

    // Keyboards
    print_key_keyboard_handler prt_kb_handler;
    ventus::driver::keyboard_driver keyboard(idt, &prt_kb_handler);
    LOG_INFO("Keyboard initialized                              [OK]");
    uint8_t kbd_int = 0x21; // IRQ1 = 0x20 + 0x01
    if (idt.get_interrupt_handler(kbd_int) != nullptr) {
        LOG_DEBUG("Handler registered at INT ", kbd_int);
    } else {
        LOG_ERROR("ERROR: No handler at INT ", kbd_int);
    }

    drv_mgr.add_driver(&keyboard);

    drv_mgr.activate_all();

    user.set_color(ventus::hardware::display::LIGHT_CYAN);
    user.println("=== Welcome to Ventus ===");
    user.set_color(ventus::hardware::display::WHITE);
    user.print("> ");

    while (1) asm("hlt");
}

using constructor = void (*)();
extern "C" constructor ctors_start[];
extern "C" constructor ctors_end[];
extern "C" void call_all_constructors() {
    for (auto f = ctors_start; f != ctors_end; f++)
        (*f)();
}

using destructor = void (*)();
extern "C" void atexit(destructor func) noexcept {}
