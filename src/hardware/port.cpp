// port.cpp
#include "hardware/port.hpp"
namespace ventus::hardware {

port_base::port_base(uint16_t port_num)
: m_port_num(port_num) {}

port_base::~port_base() {}

} // namespace ventus::hardware