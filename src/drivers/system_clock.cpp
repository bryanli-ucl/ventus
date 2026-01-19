#include "drivers/system_clock.hpp"

namespace ventus::drivers {

timer_handler::timer_handler(hardware::interrupt_manager& manager)
: interrupt_handler(manager.get_hardware_interrupt_offset() + 0x00, manager) {}

timer_handler::~timer_handler() {}

void timer_handler::handle_interrupt() {
    static int counter = 0;
    if (++counter % 100 == 0)
        hardware::display::scr.print("Timer tick\n");
}

} // namespace ventus::drivers