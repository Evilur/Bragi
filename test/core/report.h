#pragma once

#include "core/group.h"
#include <cstdint>
#include <cstdio>
#include <cxxabi.h>
#include <exception>
#include <source_location>

namespace test::detail {

inline uint64_t total_checks_failed = 0;

inline bool current_test_failed = false;
inline bool current_group_failed = false;

inline const char* color_red   = "";
inline const char* color_green = "";
inline const char* color_reset = "";

void set_color(bool color) noexcept;

void prereport_group(const Group* group) noexcept;

void report_group(const Group* group) noexcept;

void prereport_test(const TestCase* test) noexcept;

void report_test(const TestCase* test) noexcept;

void report_summary() noexcept;

void report_exception(const std::exception& e) noexcept;
void report_exception() noexcept;

void report_failed_expression(
    const char* macro_name,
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

inline void prereport_group(const Group* group)
noexcept { printf("%sRun group [%s]\n", color_reset, group->name); }

inline void report_group(const Group* const group) noexcept {
    printf(
        "%s[%s] %s\n%s----------------\n",
        current_group_failed ? color_red : color_green,
        current_group_failed ? "FAIL" : "PASS",
        group->name,
        color_reset
    );
    current_group_failed = false;
}

inline void prereport_test(const TestCase* test)
noexcept { printf("%s  Run test [%s]\n", color_reset, test->name); }

inline void report_test(const TestCase* const test) noexcept {
    printf(
        "%s  %s %s\n",
        current_test_failed ? color_red : color_green,
        current_test_failed ? "✗" : "✓" ,
        test->name
    );
    current_test_failed = false;
}

inline void report_summary() noexcept {
    /* Print the summary head */
    printf("%sSummary:\n", color_reset);

    /* Print total results */
    bool total_successful = total_checks_failed == 0;
    printf("%sTotal checks failed: %s%lu\n",
           color_reset,
           total_successful ? color_green : color_red,
           total_checks_failed);

    /* Print the total summary */
    printf("%sTest run is %s",
           total_successful ? color_green : color_red,
           total_successful ? "successful" : "failed");
}

inline void report_exception(const std::exception& e) noexcept {
    /* Set the current states */
    current_test_failed = true;
    current_group_failed = true;

    /* Update the counter */
    ++total_checks_failed;

    printf("%s  The exception '%s' has been handled\n",
           color_red, typeid(e).name());
}

inline void report_exception() noexcept {
    /* Set the current states */
    current_test_failed = true;
    current_group_failed = true;

    /* Update the counter */
    ++total_checks_failed;

    printf("%s  The unknown exception has been handled\n", color_red);
}

inline void report_failed_expression(
    const char* const macro_name,
    const char* const expression,
    const std::source_location& location
) noexcept {
    /* Set the current states */
    current_test_failed = true;
    current_group_failed = true;

    /* Update the counter */
    ++total_checks_failed;

    /* Print the message */
    printf("%s  [%s Failed]:\n",
           color_red,
           macro_name);
    printf("%s  - Expression: %s%s\n",
           color_red,
           color_reset,
           expression);
    printf("%s  - Location: %s%s:%u\n",
           color_red,
           color_reset,
           location.file_name(),
           location.line());
}

} // namespace test::detail
