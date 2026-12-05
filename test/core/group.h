#pragma once

#include "core/test_case.h"

#include <cassert>
#include <cstring>

namespace test::detail {

class Group final {
public:
    const char* const name;

    void PushTest(TestCase& test) noexcept;

    [[nodiscard]] const Group* Next() const noexcept;

    [[nodiscard]] const TestCase* Tests() const noexcept;

private:
    explicit Group(const char* name) noexcept;

    Group* _next = nullptr;
    TestCase* _tests = nullptr;

public:
    static Group*& Head() noexcept;

    template <typename Tag>
    static Group& Get(const char* name) noexcept;
};

inline void Group::PushTest(TestCase& test) noexcept {
    /* Push the test to the list in the line num order */
    TestCase** test_ptr = &_tests;
    while (*test_ptr != nullptr && (*test_ptr)->line < test.line)
        test_ptr = &(*test_ptr)->next;
    test.next = *test_ptr;
    *test_ptr = &test;
}

inline const Group* Group::Next() const
noexcept { return _next; }

inline const TestCase* Group::Tests() const
noexcept { return _tests; }

inline Group::Group(const char* const name_) noexcept : name(name_) {
    /* Push the group to the list in the alphabetical order */
    Group** group_ptr = &Head();
    while (*group_ptr != nullptr &&
           std::strcmp((*group_ptr)->name, name_) < 0)
        group_ptr = &(*group_ptr)->_next;
    _next = *group_ptr;
    *group_ptr = this;
}

inline Group*& Group::Head() noexcept {
    static Group* head = nullptr;
    return head;
}

template <typename Tag>
inline Group& Group::Get(const char* const name) noexcept {
    static Group group(name);
    assert(strcmp(name, group.name) == 0);
    return group;
}

} // namespace test::detail
