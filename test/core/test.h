#pragma once

#include "core/group.h"
#include "core/options.h"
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

int32_t run(const int32_t argc, const char* argv[]) noexcept;

inline int32_t run(const int32_t argc, const char* const argv[]) noexcept {
    /* Parse the arguments */
    const detail::Options options = detail::parse_args(argc, argv);

    /* Handle the error */
    if (options.error != nullptr) {
        fprintf(stderr, "[Error] Invalid argument: %s", options.error);
        return -1;
    }

    /* Handle the help argument */
    if (options.help) return detail::print_help();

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

    /* Return the success code */
    return 0;
}

} // name test
