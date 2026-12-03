#pragma once

#define TEST(group, name)                                                     \
namespace test::detail { struct group_tag_##group; }                          \
                                                                              \
static void test_fn_##group##_##name();                                       \
                                                                              \
static test::detail::TestCase test_##group##_##name {                         \
    .name = #name,                                                            \
    .file = __FILE__,                                                         \
    .line = __LINE__,                                                         \
    .func = &mt_fn_##group##_##name                                           \
};                                                                            \
                                                                              \
static test::detail::Registrar mt_reg_##group##_##name {                      \
    test::get_group<mt_group_tag_##group>(#group),                            \
    mt_test_##group##_##name                                                  \
};                                                                            \
                                                                              \
static void mt_fn_##group##_##name()
