// keyboard.hpp
#pragma once

#include "common/types.hpp"

#include "drivers/driver.hpp"

#include "hardware/interrupts.hpp"
#include "hardware/port.hpp"

namespace ventus::driver {

class keyboard_event_handler {
    public:
    keyboard_event_handler();

    virtual void key_pressed(char key)  = 0;
    virtual void key_released(char key) = 0;
};

class keyboard_driver : public hardware::interrupt_handler, public driver {
    public:
    keyboard_driver(hardware::interrupt_manager& int_manager, keyboard_event_handler* handler);
    ~keyboard_driver();

    void activate() override;
    uint8_t reset() override;
    void deactivate() override;

    virtual void handle_interrupt();

    private:
    hardware::port_8bit m_port_dta;
    hardware::port_8bit m_port_cmd;

    keyboard_event_handler* m_handler;
};

} // namespace ventus::driver
