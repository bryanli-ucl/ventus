// gdt.hpp
#pragma once

#include "common/types.hpp"
namespace ventus {

using namespace common::types;

class global_descriptor_table {

    class segment_descriptor {
        public:
        segment_descriptor(uint32_t base, uint32_t limit, uint8_t type) noexcept;
        ~segment_descriptor() noexcept;

        uint32_t get_base() noexcept;
        uint32_t get_limit() noexcept;

        private:
        uint16_t m_limit_lo;
        uint16_t m_base_lo;
        uint8_t m_base_md;
        uint8_t m_type;
        uint8_t m_flags_limits_hi;
        uint8_t m_base_hi;
    } __attribute__((packed));

    segment_descriptor m_null_segment_descriptor;
    segment_descriptor m_unused_segment_descriptor;
    segment_descriptor m_text_segment_descriptor;
    segment_descriptor m_data_segment_descriptor;

    public:
    global_descriptor_table() noexcept;
    ~global_descriptor_table() noexcept;

    uint16_t get_text_segment_selector() noexcept;
    uint16_t get_data_segment_selector() noexcept;
};
} // namespace ventus