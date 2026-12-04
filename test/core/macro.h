#pragma once

/* General macro for creating test functions */
#define TEST(GROUP, NAME)                                                     \
struct test_group_tag_##GROUP;                                                \
                                                                              \
static void test_fn_##GROUP##_##NAME();                                       \
                                                                              \
static ::test::detail::TestCase test_case_##GROUP##_##NAME {                  \
    .name = #NAME,                                                            \
    .file = __FILE__,                                                         \
    .line = __LINE__,                                                         \
    .func = &test_fn_##GROUP##_##NAME                                         \
};                                                                            \
                                                                              \
static ::test::detail::Registrar test_reg_##GROUP##_##NAME {                  \
    ::test::detail::Group::Get< test_group_tag_##GROUP>(#GROUP),              \
    test_case_##GROUP##_##NAME                                                \
};                                                                            \
                                                                              \
static void test_fn_##GROUP##_##NAME()

/* Macros for checking for result */
#define CHECK(EXPR) {                                                         \
    if (!(EXPR)) ::test::detail::report_failed_expression(                    \
        #EXPR,                                                                \
        std::source_location::current()                                       \
    );                                                                        \
}
#define CHECK_EQ(X1, X2) CHECK(X1 == X2)
#define CHECK_NE(X1, X2) CHECK(X1 != X2)
#define CHECK_GE(X1, X2) CHECK(X1 >= X2)
#define CHECK_LE(X1, X2) CHECK(X1 <= X2)
#define CHECK_GT(X1, X2) CHECK(X1 > X2)
#define CHECK_LT(X1, X2) CHECK(X1 < X2)
#define CHECK_NEAR(X1, X2, EPS) {                                             \
    if (X1 >= X2) CHECK((X1 - X2) < EPS)                                      \
    else CHECK((X2 - X1) < EPS)                                               \
}

/* Macros for requiring for result */
#define REQUIRE(EXPR) {                                                       \
    if (!(EXPR)) {                                                            \
        ::test::detail::report_failed_expression(                             \
            #EXPR,                                                            \
            std::source_location::current()                                   \
        );                                                                    \
        return;                                                               \
    }                                                                         \
}
#define REQUIRE_EQ(X1, X2) REQUIRE(X1 == X2)
#define REQUIRE_NE(X1, X2) REQUIRE(X1 != X2)
#define REQUIRE_GE(X1, X2) REQUIRE(X1 >= X2)
#define REQUIRE_LE(X1, X2) REQUIRE(X1 <= X2)
#define REQUIRE_GT(X1, X2) REQUIRE(X1 > X2)
#define REQUIRE_LT(X1, X2) REQUIRE(X1 < X2)
#define REQUIRE_NEAR(X1, X2, EPS) {                                           \
    if (X1 >= X2) REQUIRE((X1 - X2) < EPS)                                    \
    else REQUIRE((X2 - X1) < EPS)                                             \
}
