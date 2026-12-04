#pragma once

#include "core/global.h"
#include "core/report.h"

#include <source_location>

namespace test::detail {

bool check(
    bool result,
    const char* expression,
    const std::source_location& location
) noexcept;

inline bool check(
    const bool result,
    const char* const expression,
    const std::source_location& location
) noexcept {
    /* Check for the right result */
    if (result) { ++total_passed; return true; }

    /* Else this is the fail */
    ++total_failed;
    report_failed_expression(expression, location);
    return false;
}

} // namespace test::detail
