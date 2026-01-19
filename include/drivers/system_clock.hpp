#pragma once

#include "hardware/interrupts.hpp"
namespace ventus::drivers {
class timer_handler : public hardware::interrupt_handler {
    public:
    timer_handler(hardware::interrupt_manager& manager);
    ~timer_handler();

    virtual void handle_interrupt();
};
} // namespace ventus::drivers