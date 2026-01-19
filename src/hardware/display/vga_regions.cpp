// vga_regions.cpp
#include "hardware/display/vga_regions.hpp"

namespace ventus::hardware::display {

using namespace common::types;

static screen user_area_instance;
static screen log_area_instance;
static bool regions_initialized = false;

void init_screen_regions() {
    if (regions_initialized) return;
    scr.clear();

    user_area_instance.set_region(0, 12);
    user_area_instance.clear_region(0, 12);

    scr.set_color(DARK_GRAY, BLACK);
    scr.set_region(12, 13);
    for (int i = 0; i < SCREEN_WIDTH; i++) {
        scr.print('=');
    }
    scr.reset_region();

    log_area_instance.set_region(13, 25);
    log_area_instance.clear_region(13, 25);

    regions_initialized = true;
}

screen& get_user_area() {
    if (!regions_initialized) {
        init_screen_regions();
    }
    return user_area_instance;
}

screen& get_log_area() {
    if (!regions_initialized) {
        init_screen_regions();
    }
    return log_area_instance;
}

} // namespace ventus::hardware::display
