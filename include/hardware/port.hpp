// port.hpp
#pragma once

#include "common/type_traits.hpp"
#include "common/types.hpp"
namespace ventus::hardware {

using namespace common::types;

class port_base {
    protected:
    uint16_t m_port_num;

    port_base(uint16_t port_num);
    ~port_base();

    port_base(const port_base&)            = delete;
    port_base& operator=(const port_base&) = delete;
    port_base(port_base&&)                 = delete;
    port_base& operator=(port_base&&)      = delete;
};

template <typename T, bool Slow = false>
class port : public port_base {
    static_assert(
    common::is_same<T, uint8_t>::value ||
    common::is_same<T, uint16_t>::value ||
    common::is_same<T, uint32_t>::value,
    "Port type must be uint8_t, uint16_t or uint32_t.");

    public:
    port(uint16_t port_num) : port_base(port_num) {}
    ~port() = default;

    virtual void write(T data) {
        if constexpr (Slow == true) {
            asm volatile(
            "out %0, %1\n"
            "nop\n"
            "nop" : : "a"(data), "Nd"(m_port_num) : "memory", "cc");
        } else {
            asm volatile("out %0, %1" : : "a"(data), "Nd"(m_port_num) : "memory", "cc");
        }
    }

    virtual T read() {
        T data;
        if constexpr (Slow == true) {
            asm volatile(
            "in %1, %0\n"
            "nop\n"
            "nop" : "=a"(data) : "Nd"(m_port_num) : "memory", "cc");
        } else {
            asm volatile("in %1, %0" : "=a"(data) : "Nd"(m_port_num) : "memory", "cc");
        }
        return data;
    }
};

using port_8bit  = port<uint8_t, false>;
using port_16bit = port<uint16_t, false>;
using port_32bit = port<uint32_t, false>;

using port_8bit_slow  = port<uint8_t, true>;
using port_16bit_slow = port<uint16_t, true>;
using port_32bit_slow = port<uint32_t, true>;
} // namespace ventus::hardware