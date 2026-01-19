// source_location.hpp
#pragma once

#include "common/types.hpp"

namespace ventus::common {

using namespace ventus::common::types;

struct source_location {
    private:
    const char* m_file;
    const char* m_function;
    uint32_t m_line;
    uint32_t m_column;

    public:
    constexpr source_location(
    const char* file     = __builtin_FILE(),
    const char* function = __builtin_FUNCTION(),
    uint32_t line        = __builtin_LINE(),
    uint32_t column      = 0) : m_file(file), m_function(function), m_line(line), m_column(column) {}

    constexpr const char* file_name() const { return m_file; }
    constexpr const char* function_name() const { return m_function; }
    constexpr uint32_t line() const { return m_line; }
    constexpr uint32_t column() const { return m_column; }

    static constexpr source_location current(
    const char* file     = __builtin_FILE(),
    const char* function = __builtin_FUNCTION(),
    uint32_t line        = __builtin_LINE()) {
        return source_location(file, function, line, 0);
    }
};

} // namespace ventus::common
