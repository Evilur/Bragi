#pragma once

#include "core/test_case.h"

#include <cassert>
#include <cstring>

namespace test::detail {

class Group final {
public:
    void PushTest(TestCase& test) noexcept;

private:
    explicit Group(const char* name) noexcept;

    const char* const _name;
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
    while (*test_ptr && (*test_ptr)->name < test.name)
        test_ptr = &(*test_ptr)->next;
    test.next = *test_ptr;
    *test_ptr = &test;
}

inline Group::Group(const char* const name) noexcept : _name(name) {
    /* Push the group to the list in the alphabetical order */
    Group** group_ptr = &Head();
    while (*group_ptr && std::strcmp((*group_ptr)->_name, name) < 0)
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
    assert(std::strcmp(name, group._name) == 0);
    return group;
}

} // namespace test::detail
