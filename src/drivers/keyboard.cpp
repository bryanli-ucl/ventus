// keyboard.cpp
#include "drivers/keyboard.hpp"

#include "hardware/display/vga_regions.hpp"

namespace ventus::driver {

using namespace common::types;

keyboard_driver::keyboard_driver(hardware::interrupt_manager& int_manager, keyboard_event_handler* handler)
: interrupt_handler(0x01 + int_manager.get_hardware_interrupt_offset(), int_manager),
  m_port_dta(0x60), m_port_cmd(0x64),
  m_handler(handler) {}

keyboard_driver::~keyboard_driver() {}

void keyboard_driver::activate() {
    while ((m_port_cmd.read() & 1) == 1)
        m_port_dta.read();

    m_port_cmd.write(0xAE); // activate keyboard

    m_port_cmd.write(0x20); // will read
    uint8_t status = (m_port_dta.read() | 0x01) & ~0x10;

    m_port_cmd.write(0x60); // will write
    m_port_dta.write(status);

    m_port_dta.write(0xF4);
}

uint8_t keyboard_driver::reset() {
    return 0;
}

void keyboard_driver::deactivate() {
}

void keyboard_driver::handle_interrupt() {

    if (m_handler == nullptr) return;

    uint8_t key = m_port_dta.read();

    static bool shift = false;

    switch (key) {
    case 0x02:
        if (shift)
            m_handler->key_pressed('!');
        else
            m_handler->key_pressed('1');
        break;
    case 0x03:
        if (shift)
            m_handler->key_pressed('@');
        else
            m_handler->key_pressed('2');
        break;
    case 0x04:
        if (shift)
            m_handler->key_pressed('#');
        else
            m_handler->key_pressed('3');
        break;
    case 0x05:
        if (shift)
            m_handler->key_pressed('$');
        else
            m_handler->key_pressed('4');
        break;
    case 0x06:
        if (shift)
            m_handler->key_pressed('%');
        else
            m_handler->key_pressed('5');
        break;
    case 0x07:
        if (shift)
            m_handler->key_pressed('^');
        else
            m_handler->key_pressed('6');
        break;
    case 0x08:
        if (shift)
            m_handler->key_pressed('&');
        else
            m_handler->key_pressed('7');
        break;
    case 0x09:
        if (shift)
            m_handler->key_pressed('*');
        else
            m_handler->key_pressed('8');
        break;
    case 0x0A:
        if (shift)
            m_handler->key_pressed('(');
        else
            m_handler->key_pressed('9');
        break;
    case 0x0B:
        if (shift)
            m_handler->key_pressed(')');
        else
            m_handler->key_pressed('0');
        break;

    case 0x10:
        if (shift)
            m_handler->key_pressed('Q');
        else
            m_handler->key_pressed('q');
        break;
    case 0x11:
        if (shift)
            m_handler->key_pressed('W');
        else
            m_handler->key_pressed('w');
        break;
    case 0x12:
        if (shift)
            m_handler->key_pressed('E');
        else
            m_handler->key_pressed('e');
        break;
    case 0x13:
        if (shift)
            m_handler->key_pressed('R');
        else
            m_handler->key_pressed('r');
        break;
    case 0x14:
        if (shift)
            m_handler->key_pressed('T');
        else
            m_handler->key_pressed('t');
        break;
    case 0x15:
        if (shift)
            m_handler->key_pressed('Y');
        else
            m_handler->key_pressed('y');
        break;
    case 0x16:
        if (shift)
            m_handler->key_pressed('U');
        else
            m_handler->key_pressed('u');
        break;
    case 0x17:
        if (shift)
            m_handler->key_pressed('I');
        else
            m_handler->key_pressed('i');
        break;
    case 0x18:
        if (shift)
            m_handler->key_pressed('O');
        else
            m_handler->key_pressed('o');
        break;
    case 0x19:
        if (shift)
            m_handler->key_pressed('P');
        else
            m_handler->key_pressed('p');
        break;

    case 0x1E:
        if (shift)
            m_handler->key_pressed('A');
        else
            m_handler->key_pressed('a');
        break;
    case 0x1F:
        if (shift)
            m_handler->key_pressed('S');
        else
            m_handler->key_pressed('s');
        break;
    case 0x20:
        if (shift)
            m_handler->key_pressed('D');
        else
            m_handler->key_pressed('d');
        break;
    case 0x21:
        if (shift)
            m_handler->key_pressed('F');
        else
            m_handler->key_pressed('f');
        break;
    case 0x22:
        if (shift)
            m_handler->key_pressed('G');
        else
            m_handler->key_pressed('g');
        break;
    case 0x23:
        if (shift)
            m_handler->key_pressed('H');
        else
            m_handler->key_pressed('h');
        break;
    case 0x24:
        if (shift)
            m_handler->key_pressed('J');
        else
            m_handler->key_pressed('j');
        break;
    case 0x25:
        if (shift)
            m_handler->key_pressed('K');
        else
            m_handler->key_pressed('k');
        break;
    case 0x26:
        if (shift)
            m_handler->key_pressed('L');
        else
            m_handler->key_pressed('l');
        break;

    case 0x2C:
        if (shift)
            m_handler->key_pressed('Z');
        else
            m_handler->key_pressed('z');
        break;
    case 0x2D:
        if (shift)
            m_handler->key_pressed('X');
        else
            m_handler->key_pressed('x');
        break;
    case 0x2E:
        if (shift)
            m_handler->key_pressed('C');
        else
            m_handler->key_pressed('c');
        break;
    case 0x2F:
        if (shift)
            m_handler->key_pressed('V');
        else
            m_handler->key_pressed('v');
        break;
    case 0x30:
        if (shift)
            m_handler->key_pressed('B');
        else
            m_handler->key_pressed('b');
        break;
    case 0x31:
        if (shift)
            m_handler->key_pressed('N');
        else
            m_handler->key_pressed('n');
        break;
    case 0x32:
        if (shift)
            m_handler->key_pressed('M');
        else
            m_handler->key_pressed('m');
        break;
    case 0x33:
        if (shift)
            m_handler->key_pressed('<');
        else
            m_handler->key_pressed(',');
        break;
    case 0x34:
        if (shift)
            m_handler->key_pressed('>');
        else
            m_handler->key_pressed('.');
        break;
    case 0x35:
        if (shift)
            m_handler->key_pressed('?');
        else
            m_handler->key_pressed('/');
        break;

    case 0x1C: m_handler->key_pressed('\n'); break;
    case 0x39: m_handler->key_pressed(' '); break;
    case 0x2A:
    case 0x36: shift = true; break;
    case 0xAA:
    case 0xB6: shift = false; break;

    case 0x45: break; // NumLock

    default:
        if (key < 0x80) {

            m_handler->key_pressed(key);

            LOG_DEBUG("KEYBOARD: ", key);
        }
    }
}

keyboard_event_handler::keyboard_event_handler() {}

} // namespace ventus::driver
