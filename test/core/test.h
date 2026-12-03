#pragma once

#include "core/group.h"
#include "core/registrar.h"
#include "core/test_case.h"

#define TEST(GROUP, NAME)                                                     \
namespace test::detail { struct test_group_tag_##GROUP; }                     \
                                                                              \
static void test_fn_##GROUP##_##NAME();                                       \
                                                                              \
static ::test::detail::TestCase test_##GROUP##_##NAME {                       \
    .name = #NAME,                                                            \
    .file = __FILE__,                                                         \
    .line = __LINE__,                                                         \
    .func = &test_fn_##GROUP##_##NAME                                         \
};                                                                            \
                                                                              \
static ::test::detail::Registrar test_reg_##GROUP##_##NAME {                  \
    ::test::detail::Group::Get<                                               \
        ::test::detail::test_group_tag_##GROUP                                \
    >(#GROUP),                                                                \
    test_##GROUP##_##NAME                                                     \
};                                                                            \
                                                                              \
static void test_fn_##GROUP##_##NAME()

namespace test {

void run(const int32_t argc, char* argv[]) noexcept;

inline void run(const int32_t argc, char* argv[]) noexcept {
    /* Loop through the groups */
    for (const detail::Group* group = detail::Group::Head();
         group != nullptr;
         group = group->Next()) {

        /* Loop through the tests in this group */
        for (const detail::TestCase* test = group->Tests();
             test != nullptr;
             test = test->next) {
            /* Run the test */
            test->func();
        }
    }
}

} // name test
