#pragma once

/* General macro for creating test functions */
#define TEST(GROUP, NAME)                                                     \
struct test_group_tag_##GROUP;                                                \
                                                                              \
static void test_fn_##GROUP##_##NAME();                                       \
                                                                              \
/* NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables) */      \
static ::test::detail::TestCase test_case_##GROUP##_##NAME (                  \
    #NAME, __FILE__, __LINE__, &test_fn_##GROUP##_##NAME                      \
);                                                                            \
                                                                              \
static const ::test::detail::Registrar test_reg_##GROUP##_##NAME {            \
    ::test::detail::Group::Get<test_group_tag_##GROUP>(#GROUP),               \
    test_case_##GROUP##_##NAME                                                \
};                                                                            \
                                                                              \
static void test_fn_##GROUP##_##NAME()

/* Macro to report the error */
#define SOFT_REPORT(MACRO_NAME, EXPR) {                                       \
    ::test::detail::report_failed_expression(                                 \
        MACRO_NAME,                                                           \
        #EXPR,                                                                \
        std::source_location::current()                                       \
    );                                                                        \
}
#define HARD_REPORT(MACRO_NAME, EXPR) {                                       \
    ::test::detail::report_failed_expression(                                 \
        MACRO_NAME,                                                           \
        #EXPR,                                                                \
        std::source_location::current()                                       \
    );                                                                        \
    return;                                                                   \
}

/* Macro to create a consteval value runtime */
#define RUNTIME_IMPL(EXPR) ::test::detail::runtime(EXPR)

/* Public macros implementations */
#define COMPARE_IMPL(EXPR, MACRO_NAME, REPORT_MACRO) {                        \
    if (!(EXPR)) REPORT_MACRO(MACRO_NAME, EXPR)                               \
}
#define NEAR_IMPL(X1, X2, EPS, MACRO_NAME, REPORT_MACRO) {                    \
    if (X1 >= X2)                                                             \
        COMPARE_IMPL((X1) - (X2) < (EPS), MACRO_NAME, REPORT_MACRO)           \
    else                                                                      \
        COMPARE_IMPL((X2) - (X1) < (EPS), MACRO_NAME, REPORT_MACRO)           \
}
#define THROWS_IMPL(EXPR, MACRO_NAME, REPORT_MACRO) {                         \
    bool throws = false;                                                      \
    _Pragma("GCC diagnostic push")                                            \
    _Pragma("GCC diagnostic ignored \"-Wuseless-cast\"")                      \
    try { (void)(EXPR); }                                                     \
    catch (...) { throws = true; }                                            \
    if (!throws) REPORT_MACRO(MACRO_NAME, EXPR)                               \
    _Pragma("GCC diagnostic pop")                                             \
}
#define THROWS_AS_IMPL(EXPR, TYPE, MACRO_NAME, REPORT_MACRO) {                \
    bool throws = false;                                                      \
    _Pragma("GCC diagnostic push")                                            \
    _Pragma("GCC diagnostic ignored \"-Wuseless-cast\"")                      \
    try { (void)(EXPR); }                                                     \
    catch (const TYPE& e) { throws = true; }                                  \
    catch (...) { }                                                           \
    if (!throws) REPORT_MACRO(MACRO_NAME, EXPR)                               \
    _Pragma("GCC diagnostic pop")                                             \
}
#define NOTHROW_IMPL(EXPR, MACRO_NAME, REPORT_MACRO) {                        \
    bool throws = false;                                                      \
    _Pragma("GCC diagnostic push")                                            \
    _Pragma("GCC diagnostic ignored \"-Wuseless-cast\"")                      \
    try { (void)(EXPR); }                                                     \
    catch (...) { throws = true; }                                            \
    if (throws) REPORT_MACRO(MACRO_NAME, EXPR)                                \
    _Pragma("GCC diagnostic pop")                                             \
}

/* Macros for checking for result */
#define CHECK(EXPR) COMPARE_IMPL(EXPR, "CHECK", SOFT_REPORT)
#define CHECK_EQ(X1, X2) COMPARE_IMPL((X1) == (X2), "CHECK_EQ", SOFT_REPORT)
#define CHECK_NE(X1, X2) COMPARE_IMPL((X1) != (X2), "CHECK_NE", SOFT_REPORT)
#define CHECK_GE(X1, X2) COMPARE_IMPL((X1) >= (X2), "CHECK_GE", SOFT_REPORT)
#define CHECK_LE(X1, X2) COMPARE_IMPL((X1) <= (X2), "CHECK_LE", SOFT_REPORT)
#define CHECK_GT(X1, X2) COMPARE_IMPL((X1) > (X2), "CHECK_GT", SOFT_REPORT)
#define CHECK_LT(X1, X2) COMPARE_IMPL((X1) < (X2), "CHECK_LT", SOFT_REPORT)
#define CHECK_NEAR(X1, X2, EPS) \
    NEAR_IMPL(X1, X2, EPS, "CHECK_NEAR", SOFT_REPORT)
#define CHECK_THROWS(EXPR) \
    THROWS_IMPL(EXPR, "CHECK_THROWS", SOFT_REPORT)
#define CHECK_THROWS_AS(EXPR, TYPE) \
    THROWS_AS_IMPL(EXPR, TYPE, "CHECK_THROWS_AS", SOFT_REPORT)
#define CHECK_NOTHROW(EXPR) \
    NOTHROW_IMPL(EXPR, "CHECK_NOTHROW", SOFT_REPORT)

/* Macros for requiring for result */
#define REQUIRE(EXPR) COMPARE_IMPL(EXPR, "REQUIRE", HARD_REPORT)
#define REQUIRE_EQ(X1, X2) COMPARE_IMPL((X1) == (X2), "REQUIRE_EQ", HARD_REPORT)
#define REQUIRE_NE(X1, X2) COMPARE_IMPL((X1) != (X2), "REQUIRE_NE", HARD_REPORT)
#define REQUIRE_GE(X1, X2) COMPARE_IMPL((X1) >= (X2), "REQUIRE_GE", HARD_REPORT)
#define REQUIRE_LE(X1, X2) COMPARE_IMPL((X1) <= (X2), "REQUIRE_LE", HARD_REPORT)
#define REQUIRE_GT(X1, X2) COMPARE_IMPL((X1) > (X2), "REQUIRE_GT", HARD_REPORT)
#define REQUIRE_LT(X1, X2) COMPARE_IMPL((X1) < (X2), "REQUIRE_LT", HARD_REPORT)
#define REQUIRE_NEAR(X1, X2, EPS) \
    NEAR_IMPL(X1, X2, EPS, "REQUIRE_NEAR", HARD_REPORT)
#define REQUIRE_THROWS(EXPR) \
    THROWS_IMPL(EXPR, "REQUIRE_THROWS", HARD_REPORT)
#define REQUIRE_THROWS_AS(EXPR, TYPE) \
    THROWS_AS_IMPL(EXPR, TYPE, "REQUIRE_THROWS_AS", HARD_REPORT)
#define REQUIRE_NOTHROW(EXPR) \
    NOTHROW_IMPL(EXPR, "REQUIRE_NOTHROW", HARD_REPORT)

/* Consteval require */
#define TOSTRING_IMPL(X) #X
#define TOSTRING(X) TOSTRING_IMPL(X)
#define CONSTEVAL_COMPARE_IMPL(EXPR, MACRO_NAME) {                            \
    static_assert(                                                            \
        (EXPR),                                                               \
        "[" MACRO_NAME " Failed]:\n"                                          \
        " - Expression: " #EXPR "\n"                                          \
        " - Location: " __FILE__ ":" TOSTRING(__LINE__)                       \
    );                                                                        \
}
#define CONSTEVAL_NEAR_IMPL(X1, X2, EPS, MACRO_NAME) {                        \
    if constexpr (X1 >= X2)                                                   \
        CONSTEVAL_COMPARE_IMPL((X1) - (X2) < (EPS), MACRO_NAME)               \
    else                                                                      \
        CONSTEVAL_COMPARE_IMPL((X2) - (X1) < (EPS), MACRO_NAME)               \
}
#define CONSTEVAL_REQUIRE(EXPR) \
    CONSTEVAL_COMPARE_IMPL(EXPR, "CONSTEVAL_REQUIRE")
#define CONSTEVAL_REQUIRE_EQ(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) == (X2), "CONSTEVAL_REQUIRE_EQ")
#define CONSTEVAL_REQUIRE_NE(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) != (X2), "CONSTEVAL_REQUIRE_NE")
#define CONSTEVAL_REQUIRE_GE(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) >= (X2), "CONSTEVAL_REQUIRE_GE")
#define CONSTEVAL_REQUIRE_LE(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) <= (X2), "CONSTEVAL_REQUIRE_LE")
#define CONSTEVAL_REQUIRE_GT(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) > (X2), "CONSTEVAL_REQUIRE_GT")
#define CONSTEVAL_REQUIRE_LT(X1, X2) \
    CONSTEVAL_COMPARE_IMPL((X1) < (X2), "CONSTEVAL_REQUIRE_LT")
#define CONSTEVAL_REQUIRE_NEAR(X1, X2, EPS) \
    CONSTEVAL_NEAR_IMPL(X1, X2, EPS, "CONSTEVAL_REQUIRE_NEAR")
