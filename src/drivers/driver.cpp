// driver.cpp
#include "drivers/driver.hpp"
namespace ventus::driver {

driver::driver() {
}

driver::~driver() {
}

driver_manager::driver_manager()
: m_drivers{}, m_drivers_cnt(0) {
}

driver_manager::~driver_manager() {
}

void driver_manager::add_driver(driver* d) {
    m_drivers[m_drivers_cnt++] = d;
}

void driver_manager::activate_all() {
    for (const auto* drv = m_drivers; drv != m_drivers + m_drivers_cnt; drv++) {
        (*drv)->activate();
    }
}

} // namespace ventus::driver
