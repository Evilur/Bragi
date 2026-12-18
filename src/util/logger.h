#pragma once

#include <cstdint>
#include <cstdio>
#include <ctime>

#define LOG_LEVEL 0

#if LOG_LEVEL == 0
#  define TRACE_LOG(...) logger::detail::log(                                 \
    stdout, logger::detail::LogLevel::TRACE_LEVEL, __VA_ARGS__                \
)
#else
#  define TRACE_LOG(...)
#endif

#if LOG_LEVEL <= 1
#  define DEBUG_LOG(...) logger::detail::log(                                 \
    stdout, logger::detail::LogLevel::DEBUG_LEVEL, __VA_ARGS__                \
)
#else
#  define DEBUG_LOG(...)
#endif

#if LOG_LEVEL <= 2
#  define INFO_LOG(...) logger::detail::log(                                  \
    stdout, logger::detail::LogLevel::INFO_LEVEL, __VA_ARGS__                 \
)
#else
#  define INFO_LOG(...)
#endif

#if LOG_LEVEL <= 3
#  define WARN_LOG(...) logger::detail::log(                                  \
    stderr, logger::detail::LogLevel::WARN_LEVEL, __VA_ARGS__                 \
)
#else
#  define WARN_LOG(...)
#endif

#if LOG_LEVEL <= 4
#  define ERROR_LOG(...) logger::detail::log(                                 \
    stderr, logger::detail::LogLevel::ERROR_LEVEL, __VA_ARGS__                \
)
#else
#  define ERROR_LOG(...)
#endif

#if LOG_LEVEL <= 5
#  define FATAL_LOG(...) logger::detail::log(                                 \
    stderr, logger::detail::LogLevel::FATAL_LEVEL, __VA_ARGS__                \
)
#else
#  define FATAL_LOG(...)
#endif

namespace logger::detail {
enum class LogLevel : uint8_t {
    TRACE_LEVEL,
    DEBUG_LEVEL,
    INFO_LEVEL,
    WARN_LEVEL,
    ERROR_LEVEL,
    FATAL_LEVEL,
};

template <typename... Args>
#ifdef __clang__
__attribute__((format(printf, 3, 4)))
#endif
void log(
    FILE* stream, LogLevel log_level,
    const char* format, Args... args
) noexcept;

constexpr const char* const COLOR_CODE_STR[] = {
    "\033[0m", "\033[35m", "\033[34m", "\033[33m", "\033[31m", "\033[31m",
};

constexpr const char* const LOG_LEVEL_STR[] = {
    "Trace: ", "Debug: ", "Info:  ", "Warn:  ", "Error: ", "Fatal: ",
};

template <typename... Args>
inline void log(
    FILE* const stream, const LogLevel log_level,
    const char* format, Args... args
) noexcept {
    /* Get current time */
    constexpr int32_t time_buffer_size = 20;
    char time_buffer[time_buffer_size];
    const time_t current_time = time(nullptr);
    const tm* const time_info = localtime(&current_time);
    (void)strftime(time_buffer, sizeof(time_buffer),
                   "%Y.%m.%d %H:%M:%S", time_info);

    /* Print the prefix */
    (void)fprintf(stream, "%s[%s] %s",
                  COLOR_CODE_STR[(uint32_t)log_level],
                  time_buffer,
                  LOG_LEVEL_STR[(uint32_t)log_level]);

    /* Print the message */
#   pragma GCC diagnostic push
#   pragma GCC diagnostic ignored "-Wformat-nonliteral"
    if constexpr (sizeof...(Args) == 0)
        (void)fputs(format, stream);
    else
        (void)fprintf(stream, format, args...);
#   pragma GCC diagnostic pop

    /* Print a new line char */
    (void)fputc('\n', stream);
}

}  // namespace logger::detail
