#pragma once

#include "trait/class_traits.h"

#include <cstdint>

namespace test::detail {

struct TestCase final {
    PREVENT_COPY_AND_MOVE(TestCase);

    TestCase(
        const char* name, const char* file, uint32_t line, void (*func)()
    ) noexcept;
    ~TestCase() noexcept = default;

    const char *const name;
    const char *const file;
    const uint32_t line;
    void (*const func)();
    TestCase *next = nullptr;
};

inline TestCase::TestCase(
    const char* const test_name, const char* const test_file,
    const uint32_t test_line, void (*const test_func)()
) noexcept : name(test_name), file(test_file),
    line(test_line), func(test_func) { }

} // namespace test::detail
