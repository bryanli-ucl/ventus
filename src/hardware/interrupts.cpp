// interrupts.cpp
#include "hardware/interrupts.hpp"

namespace ventus::hardware {

interrupt_manager::gate_descriptor_t interrupt_manager::m_interrupt_descriptor_table[256];
interrupt_manager* interrupt_manager::m_interrupt_manager_instance = nullptr;
interrupt_handler* interrupt_manager::m_handlers[256]              = {};

void interrupt_manager::set_interrupt_descriptor_table_entry(uint8_t interrupt_number, uint16_t segment_selector_offest, void (*handler)(), uint8_t DPL, uint8_t type) {
    m_interrupt_descriptor_table[interrupt_number].reserve              = 0x00;
    m_interrupt_descriptor_table[interrupt_number].access               = (0x80) | ((DPL & 3) << 5) | (type & 0x0F);
    m_interrupt_descriptor_table[interrupt_number].entry_address_lo     = ((uint32_t)handler) & 0xFFFF;
    m_interrupt_descriptor_table[interrupt_number].entry_address_hi     = (((uint32_t)handler) >> 16) & 0xFFFF;
    m_interrupt_descriptor_table[interrupt_number].gdt_segment_selector = segment_selector_offest;
}

void interrupt_manager::set_interrupt_handler(uint8_t int_num, interrupt_handler* int_handler) {
    m_handlers[int_num] = int_handler;
}

interrupt_handler* interrupt_manager::get_interrupt_handler(uint8_t int_num) {
    return m_handlers[int_num];
}

interrupt_manager::interrupt_manager(uint16_t hardware_interrupt_offset, global_descriptor_table& gdt)
: m_hardware_interrupt_offset(hardware_interrupt_offset),
  m_pic_master_cmd(0x20), m_pic_master_dta(0x21),
  m_pic_slave_cmd(0xA0), m_pic_slave_dta(0xA1) {

    LOG_DEBUG("Interrupt offset passed: ", hardware_interrupt_offset);
    LOG_DEBUG("Member variable value: ", m_hardware_interrupt_offset);

    uint16_t text_seg = gdt.get_text_segment_selector() << 3;
    LOG_DEBUG("Text segment selector: ", text_seg);
    uint16_t cs;
    asm volatile("mov %%cs, %0" : "=r"(cs));
    LOG_DEBUG("Current CS: ", cs);
    if (cs != text_seg) {
        LOG_DEBUG("WARNING: CS mismatch!");
    }

    const uint8_t IDT_INTERRUPT_GATA = 0x0E;

    for (uint16_t i = 0; i < 256; i++) {
        set_interrupt_handler(i, nullptr);
        set_interrupt_descriptor_table_entry(i, text_seg, ignored_interrupt_handler, 0, IDT_INTERRUPT_GATA);
    }

    set_interrupt_descriptor_table_entry(0x00, text_seg, handle_interrupt_exception0x00, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x01, text_seg, handle_interrupt_exception0x01, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x02, text_seg, handle_interrupt_exception0x02, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x03, text_seg, handle_interrupt_exception0x03, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x04, text_seg, handle_interrupt_exception0x04, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x05, text_seg, handle_interrupt_exception0x05, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x06, text_seg, handle_interrupt_exception0x06, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x07, text_seg, handle_interrupt_exception0x07, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x08, text_seg, handle_interrupt_exception0x08, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x09, text_seg, handle_interrupt_exception0x09, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0A, text_seg, handle_interrupt_exception0x0A, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0B, text_seg, handle_interrupt_exception0x0B, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0C, text_seg, handle_interrupt_exception0x0C, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0D, text_seg, handle_interrupt_exception0x0D, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0E, text_seg, handle_interrupt_exception0x0E, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x0F, text_seg, handle_interrupt_exception0x0F, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x10, text_seg, handle_interrupt_exception0x10, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x11, text_seg, handle_interrupt_exception0x11, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x12, text_seg, handle_interrupt_exception0x12, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(0x13, text_seg, handle_interrupt_exception0x13, 0, IDT_INTERRUPT_GATA);

    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x00, text_seg, handle_interrupt_request0x00, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x01, text_seg, handle_interrupt_request0x01, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x02, text_seg, handle_interrupt_request0x02, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x03, text_seg, handle_interrupt_request0x03, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x04, text_seg, handle_interrupt_request0x04, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x05, text_seg, handle_interrupt_request0x05, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x06, text_seg, handle_interrupt_request0x06, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x07, text_seg, handle_interrupt_request0x07, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x08, text_seg, handle_interrupt_request0x08, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x09, text_seg, handle_interrupt_request0x09, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0A, text_seg, handle_interrupt_request0x0A, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0B, text_seg, handle_interrupt_request0x0B, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0C, text_seg, handle_interrupt_request0x0C, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0D, text_seg, handle_interrupt_request0x0D, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0E, text_seg, handle_interrupt_request0x0E, 0, IDT_INTERRUPT_GATA);
    set_interrupt_descriptor_table_entry(m_hardware_interrupt_offset + 0x0F, text_seg, handle_interrupt_request0x0F, 0, IDT_INTERRUPT_GATA);

    m_pic_master_cmd.write(0x11);
    m_pic_slave_cmd.write(0x11);

    m_pic_master_dta.write(m_hardware_interrupt_offset);
    m_pic_slave_dta.write(m_hardware_interrupt_offset + 8);

    m_pic_master_dta.write(0x04);
    m_pic_slave_dta.write(0x02);

    m_pic_master_dta.write(0x01);
    m_pic_slave_dta.write(0x01);

    m_pic_master_dta.write(0xFF);
    m_pic_slave_dta.write(0xFF);

    interrput_descriptor_table_pointer_t idt;
    idt.size = 256 * sizeof(gate_descriptor_t) - 1;
    idt.base = (uint32_t)m_interrupt_descriptor_table;
    asm volatile("lidt %0" : : "m"(idt));

    interrput_descriptor_table_pointer_t verify_idt;
    asm volatile("sidt %0" : "=m"(verify_idt));

    LOG_DEBUG("IDT loaded at: ", verify_idt.base);
    LOG_DEBUG("IDT size: ", (uint32_t)verify_idt.size);

    if (verify_idt.base != (uint32_t)m_interrupt_descriptor_table) {
        LOG_DEBUG("ERROR: IDT not loaded correctly!");
    }
}

interrupt_manager::~interrupt_manager() {
    disable();
}

void interrupt_manager::enable() {
    if (m_interrupt_manager_instance != nullptr)
        disable();
    m_interrupt_manager_instance = this;
    asm volatile("sti");
}

void interrupt_manager::disable() {
    if (m_interrupt_manager_instance != this)
        return;
    m_interrupt_manager_instance = nullptr;
    asm volatile("cli");
}

uint8_t interrupt_manager::get_pic_master_mask() {
    return m_pic_master_dta.read();
}

uint8_t interrupt_manager::get_pic_slave_mask() {
    return m_pic_slave_dta.read();
}

void interrupt_manager::set_pic_master_mask(uint8_t mask) {
    m_pic_master_dta.write(mask);
}

void interrupt_manager::set_pic_slave_mask(uint8_t mask) {
    m_pic_slave_dta.write(mask);
}

uint16_t interrupt_manager::get_hardware_interrupt_offset() {
    return m_hardware_interrupt_offset;
}

void interrupt_manager::send_eoi(uint8_t int_num) {
    if (m_hardware_interrupt_offset <= int_num && int_num < m_hardware_interrupt_offset + 16) {
        if (int_num >= m_hardware_interrupt_offset + 8)
            m_pic_slave_cmd.write(0x20);
        m_pic_master_cmd.write(0x20);
    }
}

extern "C" void interrupt_manager::handle_interrupt_wrapper(uint8_t int_num) {
    if (interrupt_manager::m_interrupt_manager_instance) {
        interrupt_manager::m_interrupt_manager_instance->handle_interrupt(int_num);
    }
}

void interrupt_manager::handle_interrupt(uint8_t int_num) {

    if (int_num >= m_hardware_interrupt_offset && int_num < m_hardware_interrupt_offset + 16) {

        uint8_t irq = int_num - m_hardware_interrupt_offset;

        LOG_TRACE("[IRQ", irq, "]");

        if (m_handlers[int_num] != nullptr) {
            LOG_TRACE("has handlers handled");
            m_handlers[int_num]->handle_interrupt();
        } else {
            LOG_TRACE("no handlers handled");
        }

        send_eoi(int_num);
        LOG_TRACE("end int");

    } else if (int_num < 0x20) {
        LOG_ERROR("[EXC", int_num, "]");
        while (1) asm("hlt");
    } else {
        LOG_ERROR("[UNK", int_num, "]");
    }
}

void interrupt_manager::ignored_interrupt_handler() {
    asm volatile("iret");
}

interrupt_handler::interrupt_handler(uint8_t int_num, interrupt_manager& int_manager)
: m_interrupt_number(int_num), m_interrupt_manager(int_manager) {
    m_interrupt_manager.set_interrupt_handler(int_num, this);
}

interrupt_handler::~interrupt_handler() {
    if (m_interrupt_manager.get_interrupt_handler(m_interrupt_number) == this) {
        m_interrupt_manager.set_interrupt_handler(m_interrupt_number, nullptr);
    }
}

} // namespace ventus::hardware