#pragma once

#include "core/global.h"

#include <cstdio>
#include <source_location>

namespace test::detail {

void set_color(bool color) noexcept;

void report_group(const char* name, bool passed) noexcept;

void report_test(const char* name, bool passed) noexcept;

void report_summary() noexcept;

void report_failed_expression(
    const char* expression,
    const std::source_location& location
) noexcept;

inline void set_color(bool color) noexcept {
    if (color) {
        color_red   = "\033[31m";
        color_green = "\033[32m";
        color_reset = "\033[0m";
    }
}

inline void report_group(const char* const name, const bool passed) noexcept {
    printf(
        "%s[%s] %s\n%s----------------\n",
        passed ? color_green : color_red,
        passed ? "PASS" : "FAIL",
        name,
        color_reset
    );
}

inline void report_test(const char* const name, const bool passed) noexcept {
    printf(
        "%s  %s %s\n",
        passed ? color_green : color_red,
        passed ? "✓" : "✗",
        name
    );
}

inline void report_summary() noexcept {
    /* Print the summary head */
    printf("%sSummary:\n", color_reset);

    /* Print total results */
    printf("%sPassed: %s%lu\n",
           color_reset,
           color_green,
           total_passed);
    printf("%sFailed: %s%lu\n",
           color_reset,
           color_red,
           total_failed);

    /* Print the total summary */
    bool total_successful = total_failed == 0;
    printf("%sTest run is %s",
           total_successful ? color_green : color_red,
           total_successful ? "successful" : "failed");
}

inline void report_failed_expression(
    const char* const expression,
    const std::source_location& location
) noexcept {
    printf("%s  [Failed]:\n", color_red);
    printf("%s  - Expression: %s%s\n",
           color_red,
           color_reset,
           expression);
    printf("%s  - Location: %s%s:%u\n",
           color_red,
           color_reset,
           location.file_name(),
           (uint32_t)location.line());
}

} // namespace test::detail
