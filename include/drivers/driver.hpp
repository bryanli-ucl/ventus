// driver.hpp
#pragma once

#include "common/types.hpp"

namespace ventus::driver {

using namespace common::types;

class driver {
    public:
    driver();
    ~driver();

    virtual void activate()   = 0;
    virtual uint8_t reset()   = 0;
    virtual void deactivate() = 0;
};

class driver_manager {
    public:
    driver_manager();
    ~driver_manager();

    void add_driver(driver* d);
    void activate_all();

    private:
    driver* m_drivers[256];
    int m_drivers_cnt;
};
} // namespace ventus::driver
