// interrupts.hpp
#pragma once

#include "gdt.hpp"

#include "common/types.hpp"

#include "hardware/display/logger.hpp"
#include "hardware/display/vga.hpp"

#include "hardware/port.hpp"

namespace ventus::hardware {

using namespace common::types;

class interrupt_manager;

class interrupt_handler {

    uint8_t m_interrupt_number;
    interrupt_manager& m_interrupt_manager;

    protected:
    interrupt_handler(uint8_t int_num, interrupt_manager& int_manager);
    ~interrupt_handler();

    public:
    virtual void handle_interrupt() = 0;
};

class interrupt_manager {
    friend class interrupt_handler;

    public:
    interrupt_manager(uint16_t hardware_interrupt_offest, global_descriptor_table& gdt);
    ~interrupt_manager();

    uint8_t get_pic_master_mask();
    uint8_t get_pic_slave_mask();
    void set_pic_master_mask(uint8_t mask);
    void set_pic_slave_mask(uint8_t mask);

    void enable();
    void disable();

    uint16_t get_hardware_interrupt_offset();

    void set_interrupt_handler(uint8_t int_num, interrupt_handler* int_handler);
    interrupt_handler* get_interrupt_handler(uint8_t int_num);

    protected:
    static interrupt_manager* m_interrupt_manager_instance;
    static interrupt_handler* m_handlers[256];

    static void handle_interrupt_wrapper(uint8_t int_num);

    struct gate_descriptor_t {
        uint16_t entry_address_lo;
        uint16_t gdt_segment_selector;
        uint8_t reserve;
        uint8_t access;
        uint16_t entry_address_hi;
    } __attribute__((packed));

    static gate_descriptor_t m_interrupt_descriptor_table[256];
    uint16_t m_hardware_interrupt_offset;

    struct interrput_descriptor_table_pointer_t {
        uint16_t size;
        uint32_t base;
    } __attribute__((packed));


    port_8bit_slow m_pic_master_cmd;
    port_8bit_slow m_pic_master_dta;
    port_8bit_slow m_pic_slave_cmd;
    port_8bit_slow m_pic_slave_dta;

    static void set_interrupt_descriptor_table_entry(uint8_t int_num, uint16_t seg_select, void (*handler)(), uint8_t DPL, uint8_t type);

    void send_eoi(uint8_t int_num);
    void handle_interrupt(uint8_t int_num);

    static void ignored_interrupt_handler();
    static void handle_interrupt_request0x00(); // system clock
    static void handle_interrupt_request0x01(); // keyboard
    static void handle_interrupt_request0x02(); // connect to clave PIC, int 0x8-0xF
    static void handle_interrupt_request0x03(); // serial 2
    static void handle_interrupt_request0x04(); // serial 1
    static void handle_interrupt_request0x05(); // parallel port 2 3 / sound
    static void handle_interrupt_request0x06(); // floppy disk
    static void handle_interrupt_request0x07(); // parallel port 1
    static void handle_interrupt_request0x08(); // real-time clock (RTC)
    static void handle_interrupt_request0x09(); // advanced configuration and power interface (ACPI)
    static void handle_interrupt_request0x0A(); // use for peripherals
    static void handle_interrupt_request0x0B(); // use for peripherals
    static void handle_interrupt_request0x0C(); // mouse and PS2
    static void handle_interrupt_request0x0D(); // CPU co-processor
    static void handle_interrupt_request0x0E(); // primary ATA
    static void handle_interrupt_request0x0F(); // secondary ATA

    static void handle_interrupt_exception0x00();
    static void handle_interrupt_exception0x01();
    static void handle_interrupt_exception0x02();
    static void handle_interrupt_exception0x03();
    static void handle_interrupt_exception0x04();
    static void handle_interrupt_exception0x05();
    static void handle_interrupt_exception0x06();
    static void handle_interrupt_exception0x07();
    static void handle_interrupt_exception0x08();
    static void handle_interrupt_exception0x09();
    static void handle_interrupt_exception0x0A();
    static void handle_interrupt_exception0x0B();
    static void handle_interrupt_exception0x0C();
    static void handle_interrupt_exception0x0D();
    static void handle_interrupt_exception0x0E();
    static void handle_interrupt_exception0x0F();
    static void handle_interrupt_exception0x10();
    static void handle_interrupt_exception0x11();
    static void handle_interrupt_exception0x12();
    static void handle_interrupt_exception0x13();
};
} // namespace ventus::hardware