// logger.hpp
#pragma once

#include "common/source_location.hpp"
#include "common/type_traits.hpp"

#include "hardware/display/vga.hpp"

namespace ventus::hardware::display {

using namespace ventus::common::types;

enum class LogLevel : uint8_t {
    TRACE = 0,
    DEBUG = 1,
    INFO  = 2,
    WARN  = 3,
    ERROR = 4,
    FATAL = 5,
    OFF   = 6
};

inline static constexpr LogLevel COMPILE_TIME_LOG_LEVEL = LogLevel::DEBUG;

class Logger {
    private:
    bool m_show_level;
    bool m_show_location;
    bool m_colorize;
    ventus::hardware::display::screen* m_output; // 输出到哪个屏幕区域

    Logger();
    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    static constexpr ventus::hardware::display::color get_level_color(LogLevel level) {
        switch (level) {
        case LogLevel::TRACE: return ventus::hardware::display::DARK_GRAY;
        case LogLevel::DEBUG: return ventus::hardware::display::LIGHT_BLUE;
        case LogLevel::INFO: return ventus::hardware::display::LIGHT_GREEN;
        case LogLevel::WARN: return ventus::hardware::display::YELLOW;
        case LogLevel::ERROR: return ventus::hardware::display::LIGHT_RED;
        case LogLevel::FATAL: return ventus::hardware::display::RED;
        default: return ventus::hardware::display::WHITE;
        }
    }

    static constexpr const char* get_level_str(LogLevel level) {
        switch (level) {
        case LogLevel::TRACE: return "[TRACE]";
        case LogLevel::DEBUG: return "[DEBUG]";
        case LogLevel::INFO: return "[INFO ]";
        case LogLevel::WARN: return "[WARN ]";
        case LogLevel::ERROR: return "[ERROR]";
        case LogLevel::FATAL: return "[FATAL]";
        default: return "[?????]";
        }
    }

    static const char* get_filename(const char* path) {
        const char* filename = path;
        for (const char* p = path; *p; ++p) {
            if (*p == '/' || *p == '\\') {
                filename = p + 1;
            }
        }
        return filename;
    }

    public:
    static Logger& instance();

    void setShowLevel(bool show) { m_show_level = show; }
    void setShowLocation(bool show) { m_show_location = show; }
    void setColorize(bool colorize) { m_colorize = colorize; }

    // 设置输出区域
    void setOutput(ventus::hardware::display::screen* output) { m_output = output; }

    template <LogLevel Level, typename... Args>
    inline common::enable_if_t<(Level >= COMPILE_TIME_LOG_LEVEL), void>
    log_if(const ventus::common::source_location& loc, Args... args) {
        do_log(Level, loc, args...);
    }

    template <LogLevel Level, typename... Args>
    inline common::enable_if_t<(Level < COMPILE_TIME_LOG_LEVEL), void>
    log_if(const common::source_location&, Args...) {}

    template <typename... Args>
    inline void trace(const common::source_location& loc, Args... args) {
        log_if<LogLevel::TRACE>(loc, args...);
    }

    template <typename... Args>
    inline void debug(const common::source_location& loc, Args... args) {
        log_if<LogLevel::DEBUG>(loc, args...);
    }

    template <typename... Args>
    inline void info(const common::source_location& loc, Args... args) {
        log_if<LogLevel::INFO>(loc, args...);
    }

    template <typename... Args>
    inline void warn(const common::source_location& loc, Args... args) {
        log_if<LogLevel::WARN>(loc, args...);
    }

    template <typename... Args>
    inline void error(const common::source_location& loc, Args... args) {
        log_if<LogLevel::ERROR>(loc, args...);
    }

    template <typename... Args>
    inline void fatal(const common::source_location& loc, Args... args) {
        log_if<LogLevel::FATAL>(loc, args...);
    }

    void separator(char c = '=', int length = 60);
    void section(const char* title);

    private:
    template <typename... Args>
    void do_log(LogLevel level, const common::source_location& loc, Args... args) {
        if (!m_output) return;

        ventus::hardware::display::color old_fg = static_cast<ventus::hardware::display::color>(m_output->get_color() & 0x0F);
        ventus::hardware::display::color old_bg = static_cast<ventus::hardware::display::color>((m_output->get_color() >> 4) & 0x0F);

        if (m_show_level) {
            if (m_colorize) {
                m_output->set_color(get_level_color(level), old_bg);
            }
            m_output->print(get_level_str(level));

            if (m_colorize) {
                m_output->set_color(old_fg, old_bg);
            }
            m_output->print(" ");
        }

        if (m_show_location) {
            if (m_colorize) {
                m_output->set_color(ventus::hardware::display::DARK_GRAY, old_bg);
            }
            m_output->print("[", get_filename(loc.file_name()), ":", loc.line(), "]");

            if (m_colorize) {
                m_output->set_color(old_fg, old_bg);
            }
            m_output->print(" ");
        }

        m_output->println(args...);
        m_output->set_color(old_fg, old_bg);
    }
};

inline Logger& log() { return Logger::instance(); }

} // namespace ventus::hardware::display

#define LOG_TRACE(...)                                                                                                       \
    do {                                                                                                                     \
        if constexpr (::ventus::hardware::display::LogLevel::TRACE >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().trace(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                    \
    } while (0)

#define LOG_DEBUG(...)                                                                                                       \
    do {                                                                                                                     \
        if constexpr (::ventus::hardware::display::LogLevel::DEBUG >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().debug(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                    \
    } while (0)

#define LOG_INFO(...)                                                                                                       \
    do {                                                                                                                    \
        if constexpr (::ventus::hardware::display::LogLevel::INFO >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().info(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                   \
    } while (0)

#define LOG_WARN(...)                                                                                                       \
    do {                                                                                                                    \
        if constexpr (::ventus::hardware::display::LogLevel::WARN >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().warn(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                   \
    } while (0)

#define LOG_ERROR(...)                                                                                                       \
    do {                                                                                                                     \
        if constexpr (::ventus::hardware::display::LogLevel::ERROR >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().error(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                    \
    } while (0)

#define LOG_FATAL(...)                                                                                                       \
    do {                                                                                                                     \
        if constexpr (::ventus::hardware::display::LogLevel::FATAL >= ::ventus::hardware::display::COMPILE_TIME_LOG_LEVEL) { \
            ::ventus::hardware::display::log().fatal(::ventus::common::source_location::current(), __VA_ARGS__);             \
        }                                                                                                                    \
    } while (0)

#define LOG_SECTION(title) ::ventus::hardware::display::log().section(title)
#define LOG_SEPARATOR() ::ventus::hardware::display::log().separator()