#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strcmp, EmptyStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(strcmp, EqualStrings) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abc";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(strcmp, EqualPointers) {
    constexpr const char X[] = "abc";

    static_assert(base::strcmp(X, X) == 0);

    CHECK_EQ(base::strcmp(X, X), 0);
}

TEST(strcmp, DifferentFirstChar) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "bbc";

    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, DifferentCenterChar) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "acc";

    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, DifferentLastChar) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abd";

    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, FirstNullTerminator) {
    constexpr const char X1[] = "\0abc";
    constexpr const char X2[] = "\0xyz";

    static_assert(base::strcmp(X1, X2) == 0);

    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(strcmp, TailAfterNullTerminator) {
    constexpr const char X1[] = "0\0abc";
    constexpr const char X2[] = "0\0xyz";

    static_assert(base::strcmp(X1, X2) == 0);

    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(strcmp, DifferentLengthStrings) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abcd";

    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, DifferentCaseStrings) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "ABC";

    static_assert(base::strcmp(X2, X1) != 0);

    CHECK_NE(base::strcmp(X1, X2), 0);
}

TEST(strcmp, MoreThan7fChars) {
    constexpr const char X1[] = "\x80";
    constexpr const char X2[] = "\x7f";

    static_assert(base::strcmp(X1, X2) > 0);
    static_assert(base::strcmp(X2, X1) < 0);

    CHECK_GT(base::strcmp(X1, X2), 0);
    CHECK_LT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, BorderChars) {
    constexpr const char X1[] = "\xff";
    constexpr const char X2[] = "\x00";

    static_assert(base::strcmp(X1, X2) > 0);
    static_assert(base::strcmp(X2, X1) < 0);

    CHECK_GT(base::strcmp(X1, X2), 0);
    CHECK_LT(base::strcmp(X2, X1), 0);
}

TEST(strcmp, LongStrings) {
    constexpr size_t SIZE = 10'000'000;

    char* const x1 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x1, SIZE);

    char* const x2 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x2, SIZE);

    CHECK_EQ(base::strcmp(x1, x2), 0);
    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}
