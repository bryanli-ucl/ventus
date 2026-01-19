// vga.cpp
#include "hardware/display/vga.hpp"

namespace ventus::hardware::display {

bool screen::is_vaild_cursor_pos(int16_t x, int16_t y) {
    if (x < 0 || x >= SCREEN_WIDTH) return false;
    if (m_confined) {
        if (y < m_top_line || y >= m_bottom_line) return false;
    } else {
        if (y < 0 || y >= SCREEN_HEIGHT) return false;
    }
    return true;
}

uint16_t screen::offset(int16_t x, int16_t y) {
    return y * SCREEN_WIDTH + x;
}

void screen::scroll() {
    // 只在当前区域内滚动
    for (int16_t y = m_top_line + 1; y < m_bottom_line; y++) {
        for (int16_t x = 0; x < SCREEN_WIDTH; x++) {
            m_vm[offset(x, y - 1)] = m_vm[offset(x, y)];
        }
    }

    // 清空区域的最后一行
    for (int16_t x = 0; x < SCREEN_WIDTH; x++) {
        m_vm[offset(x, m_bottom_line - 1)] = vga_char(' ', m_color);
    }

    // 将光标移动到区域最后一行的开头
    m_x = 0;
    m_y = m_bottom_line - 1;
}

void screen::adv_cursor() {
    m_x += 1;
    if (m_x < SCREEN_WIDTH) return;

    m_x = 0;
    m_y += 1;

    if (m_y >= m_bottom_line) {
        scroll();
    }
}

void screen::mov_cursor(int16_t x, int16_t y) {
    if (!is_vaild_cursor_pos(x, y)) return;
    m_x = x;
    m_y = y;
}

screen::screen()
: m_vm((vga_char_t*)0xB8000),
  m_color(make_color(WHITE, BLACK)),
  m_x(0), m_y(0),
  m_top_line(0), m_bottom_line(SCREEN_HEIGHT),
  m_confined(false) {
}

screen::~screen() {}

void screen::set_color(color fg, color bg) {
    m_color = make_color(fg, bg);
}

uint8_t screen::get_color() {
    return m_color;
}

void screen::set_region(int16_t top, int16_t bottom) {
    if (top < 0) top = 0;
    if (bottom > SCREEN_HEIGHT) bottom = SCREEN_HEIGHT;
    if (top >= bottom) return;

    m_top_line    = top;
    m_bottom_line = bottom;
    m_confined    = true;

    // 移动光标到区域开始
    m_x = 0;
    m_y = m_top_line;
}

void screen::reset_region() {
    m_top_line    = 0;
    m_bottom_line = SCREEN_HEIGHT;
    m_confined    = false;
    m_x           = 0;
    m_y           = 0;
}

void screen::home() {
    m_x = 0;
    m_y = m_top_line;
}

void screen::print_impl(char c) {
    switch (c) {
    case '\n':
        m_x = 0;
        m_y += 1;
        if (m_y >= m_bottom_line)
            scroll();
        break;
    case '\r':
        m_x = 0;
        break;

    default:
        if (is_vaild_cursor_pos(m_x, m_y)) {
            m_vm[offset(m_x, m_y)] = vga_char(c, m_color);
        }
        adv_cursor();
    }
}

void screen::print_impl(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++)
        print_impl(str[i]);
}

void screen::clear(color bg) {
    for (size_t i = 0; i < SCREEN_SIZE; i++)
        m_vm[i] = vga_char(' ', make_color(WHITE, bg));
    mov_cursor(0, 0);
}

void screen::clear_region(int16_t top, int16_t bottom, color bg) {
    if (top < 0) top = 0;
    if (bottom > SCREEN_HEIGHT) bottom = SCREEN_HEIGHT;

    for (int16_t y = top; y < bottom; y++) {
        for (int16_t x = 0; x < SCREEN_WIDTH; x++) {
            m_vm[offset(x, y)] = vga_char(' ', make_color(WHITE, bg));
        }
    }

    // 如果清空的是当前区域，重置光标
    if (top <= m_y && m_y < bottom) {
        m_x = 0;
        m_y = (m_confined && m_top_line >= top) ? m_top_line : top;
    }
}

screen scr;

} // namespace ventus::hardware::display