#pragma once

#include <cstdint>

namespace test::detail {

inline uint64_t total_failed = 0;
inline uint64_t total_passed = 0;

inline const char* color_red   = "";
inline const char* color_green = "";
inline const char* color_reset = "";

} // namespace test::detail
