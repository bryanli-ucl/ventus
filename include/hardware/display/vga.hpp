// vga.hpp
#pragma once

#include "common/type_traits.hpp"
#include "common/types.hpp"

namespace ventus::hardware::display {

using namespace common::types;

static constexpr int16_t SCREEN_WIDTH  = 80;
static constexpr int16_t SCREEN_HEIGHT = 25;
static constexpr int16_t SCREEN_SIZE   = SCREEN_WIDTH * SCREEN_HEIGHT;

enum color : uint8_t {
    BLACK         = 0,
    BLUE          = 1,
    GREEN         = 2,
    CYAN          = 3,
    RED           = 4,
    MAGENTA       = 5,
    BROWN         = 6,
    LIGHT_GRAY    = 7,
    DARK_GRAY     = 8,
    LIGHT_BLUE    = 9,
    LIGHT_GREEN   = 10,
    LIGHT_CYAN    = 11,
    LIGHT_RED     = 12,
    LIGHT_MAGENTA = 13,
    YELLOW        = 14,
    WHITE         = 15
};

static constexpr uint8_t make_color(color fg, color bg) {
    return (static_cast<uint8_t>(bg) << 4) | (static_cast<uint8_t>(fg) << 0);
}

struct vga_char {
    uint8_t ch;
    uint8_t color;
    constexpr vga_char(uint8_t c = 0, uint8_t clr = make_color(WHITE, BLACK))
    : ch(c), color(clr) {}
} __attribute__((packed));
using vga_char_t = vga_char;

class screen {
    private:
    vga_char_t* m_vm;
    uint8_t m_color;
    int16_t m_x;
    int16_t m_y;

    // 分区相关
    int16_t m_top_line;    // 区域的顶部行
    int16_t m_bottom_line; // 区域的底部行（不包含）
    bool m_confined;       // 是否限制在区域内

    bool is_vaild_cursor_pos(int16_t x, int16_t y);
    uint16_t offset(int16_t x, int16_t y);
    void scroll();
    void adv_cursor();
    void mov_cursor(int16_t x, int16_t y);

    protected:
    void print_impl(char c);
    void print_impl(const char* str);
    void print_impl(void* ptr) {
        print_impl(reinterpret_cast<uint32_t>(ptr));
    }

    template <typename T>
    typename common::enable_if_t<common::is_integral<T>::value>
    print_impl(T num, uint8_t base = 16) {
        if (base < 2 || base > 36) base = 10;
        if (num == 0) {
            print_impl('0');
            return;
        }
        bool is_negative = false;
        if (num < 0 && base == 10) {
            is_negative = true;
            print_impl('-');
            num = -num;
        }
        (void)is_negative;
        char buffer[32];
        int i = 0;
        while (num > 0) {
            uint32_t digit = num % base;
            num /= base;
            buffer[i++] = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
        }
        while (i > 0) print_impl(buffer[--i]);
    }

    public:
    screen();
    ~screen();

    void clear(color bg = BLACK);

    // 清空指定区域
    void clear_region(int16_t top, int16_t bottom, color bg = BLACK);

    void set_color(color fg, color bg = BLACK);
    uint8_t get_color();

    // 设置工作区域
    void set_region(int16_t top, int16_t bottom);

    // 恢复全屏
    void reset_region();

    // 获取当前区域
    int16_t get_top_line() const { return m_top_line; }
    int16_t get_bottom_line() const { return m_bottom_line; }

    // 移动到区域开始
    void home();

    template <typename... Args>
    void println(Args... args) {
        (print_impl(args), ...);
        print_impl('\n');
    }

    template <typename... Args>
    void print(Args... args) {
        (print_impl(args), ...);
    }
};

extern screen scr;

} // namespace ventus::hardware::display