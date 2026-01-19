// vga_regions.hpp
#pragma once

#include "vga.hpp"

namespace ventus::hardware::display {

using namespace common::types;

screen& get_user_area();

screen& get_log_area();

void init_screen_regions();

} // namespace ventus::hardware::display
