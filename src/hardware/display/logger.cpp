// logger.cpp
#include "hardware/display/logger.hpp"
#include "hardware/display/vga_regions.hpp"

namespace ventus::hardware::display {

using namespace ventus::common::types;

Logger::Logger()
: m_show_level(true), m_show_location(true), m_colorize(true), m_output(nullptr) {
    // 初始化屏幕分区
    ventus::hardware::display::init_screen_regions();

    // 设置输出到日志区域
    m_output = &ventus::hardware::display::get_log_area();
}

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

void Logger::separator(char c, int length) {
    if (!m_output) return;

    ventus::hardware::display::color old_fg = static_cast<ventus::hardware::display::color>(m_output->get_color() & 0x0F);
    ventus::hardware::display::color old_bg = static_cast<ventus::hardware::display::color>((m_output->get_color() >> 4) & 0x0F);

    m_output->set_color(ventus::hardware::display::DARK_GRAY, old_bg);
    for (int i = 0; i < length; i++) {
        m_output->print(c);
    }
    m_output->println();

    m_output->set_color(old_fg, old_bg);
}

void Logger::section(const char* title) {
    if (!m_output) return;

    m_output->println();
    separator('=');

    ventus::hardware::display::color old_fg = static_cast<ventus::hardware::display::color>(m_output->get_color() & 0x0F);
    ventus::hardware::display::color old_bg = static_cast<ventus::hardware::display::color>((m_output->get_color() >> 4) & 0x0F);

    m_output->set_color(ventus::hardware::display::WHITE, old_bg);
    m_output->println("  ", title);
    m_output->set_color(old_fg, old_bg);

    separator('=');
}

} // namespace ventus::hardware::display