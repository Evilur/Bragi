#pragma once

#include <cstdint>

namespace test::detail {

struct TestCase final {
    const char* const name;
    const char* const file;
    const uint32_t line;
    void (* const func)();
    TestCase* next = nullptr;
};

} // namespace test::detail
