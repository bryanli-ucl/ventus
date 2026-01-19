// gdt.cpp
#include "gdt.hpp"
namespace ventus {
global_descriptor_table::segment_descriptor::segment_descriptor(uint32_t base, uint32_t limit, uint8_t type) {

    uint8_t* target = (uint8_t*)this;

    // AVL 1bits (bit 20 (+32))
    // L 1bits (bit 21 (+32))
    // D/B 1bits (bit 22 (+32))
    // G 1bits (bit 23 (+32))
    if (limit < 1048576) { // 2^20 = 1M
        target[6] = 0x40;  // 0100 0000
    } else {
        target[6] = 0xC0; // 1100 0000
        if ((limit & 0xFFF) != 0xFFF) {
            // if the last 12 bits of limit are not all 1
            limit = (limit >> 12) - 1;
        } else {
            limit = (limit >> 12);
        }
    }


    // Segments Limit 15:00 (bit 0 - 15)
    // Segments Limit 19:16 (bit 16 - 19)(+32)
    target[0] = (limit >> 0) & 0xFF;
    target[1] = (limit >> 8) & 0xFF;
    target[6] |= (limit >> 16) & 0xF;


    // Base Address 15:00 (bit 16 - 31)
    target[2] = (base >> 0) & 0xFF;
    target[3] = (base >> 8) & 0xFF;
    // Base Address 23:16 (bit 0 - 7 (+32))
    target[4] = (base >> 16) & 0xFF;
    // Base Address 31:24 (bit 24 - 31 (+32))
    target[7] = (base >> 24) & 0xFF;


    // Type 4bits   (bit 8 - 11 (+32))
    // S 1bits      (bit 12 (+32))
    // DPL 2bits    (bit 13 - 14 (+32))
    // P 1bits      (bit 15 (+32))
    target[5] = type;
}

global_descriptor_table::segment_descriptor::~segment_descriptor() {}

uint32_t global_descriptor_table::segment_descriptor::get_base() {
    // uint8_t* target = (uint8_t*)this;

    // uint32_t res = 0;
    // res |= target[7] << 24;
    // res |= target[4] << 16;
    // res |= target[3] << 8;
    // res |= target[2] << 0;
    // return res;
    uint8_t* target = (uint8_t*)this;
    uint32_t result = target[7];
    result          = (result << 8) + target[4];
    result          = (result << 8) + target[3];
    result          = (result << 8) + target[2];
    return result;
}

uint32_t global_descriptor_table::segment_descriptor::get_limit() {
    // uint8_t* target = (uint8_t*)this;

    // uint32_t res = 0;
    // res |= (target[6] & 0xF) << 16;
    // res |= target[1] << 8;
    // res |= target[0] << 0;

    // if ((target[6] & 0xC0) == 0xC0)
    //     res = (res << 12) | 0xFFF;

    // return res;


    uint8_t* target = (uint8_t*)this;
    uint32_t result = target[6] & 0xf;
    result          = (result << 8) + target[1];
    result          = (result << 8) + target[0];

    if ((target[6] & 0xC0) == 0xC0)
        result = (result << 12) | 0xfff;
    return result;
}

global_descriptor_table::global_descriptor_table()
: m_null_segment_descriptor(0, 0, 0),
  m_unused_segment_descriptor(0, 0, 0),
  m_text_segment_descriptor(0, 64 * 1024 * 1024, 0x9A),
  m_data_segment_descriptor(0, 64 * 1024 * 1024, 0x92) {

    struct gdtr_t {
        uint16_t limit;
        uint32_t base;
    } __attribute__((packed));

    gdtr_t gdtr;
    gdtr.limit = sizeof(global_descriptor_table) - 1;
    gdtr.base  = (uint32_t)this;
    asm volatile("lgdt %0" : : "m"(gdtr));

    // uint32_t gdtr[2];
    // gdtr[1] = (uint32_t)(this);
    // gdtr[0] = sizeof(global_descriptor_table) << 16;
    // asm volatile("lgdt (%0)" : : "p"(((uint8_t*)gdtr) + 2));
}

global_descriptor_table::~global_descriptor_table() {}

uint16_t global_descriptor_table::get_text_segment_selector() {
    return ((uint8_t*)(&m_text_segment_descriptor) - (uint8_t*)this) >> 3;
}

uint16_t global_descriptor_table::get_data_segment_selector() {
    return ((uint8_t*)(&m_data_segment_descriptor) - (uint8_t*)this) >> 3;
}
} // namespace ventus