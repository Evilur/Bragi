#pragma once

#include "util/class_traits.h"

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
} __attribute__((aligned(64)));

inline TestCase::TestCase(
    const char* const name_, const char* const file_,
    const uint32_t line_, void (*const func_)()
) noexcept : name(name_), file(file_), line(line_), func(func_) { }

} // namespace test::detail
