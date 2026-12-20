#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strncmp, EmptyStringsStatic) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = { '\0' };
    static_assert(base::strncmp(X1, X2, 0) == 0);
    static_assert(base::strncmp(X1, X2, 1) == 0);
    static_assert(base::strncmp(X1, X2, 2) == 0);
}

TEST(strncmp, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::strncmp(x1, x2, 0), 0);
    CHECK_EQ(base::strncmp(x1, x2, 1), 0);
    CHECK_EQ(base::strncmp(x1, x2, 2), 0);
}

TEST(strncmp, EqualStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    static_assert(+X1 != +X2);
    static_assert(base::strncmp(X1, X2, 3) == 0);
    static_assert(base::strncmp(X1, X2, 3) == 0);
    static_assert(base::strncmp(X1, X2, 4) == 0);
    static_assert(base::strncmp(X1, X2, 5) == 0);
}

TEST(strncmp, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strncmp(x1, x2, 0), 0);
    CHECK_EQ(base::strncmp(x1, x2, 1), 0);
    CHECK_EQ(base::strncmp(x1, x2, 2), 0);
}

TEST(strncmp, EqualPointersStatic) {
    constexpr const char X[] = "abc";
    static_assert(base::strncmp(X, X, 3) == 0);
    static_assert(base::strncmp(X, X, 4) == 0);
    static_assert(base::strncmp(X, X, 5) == 0);
}

TEST(strncmp, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strncmp(x, x, 3), 0);
    CHECK_EQ(base::strncmp(x, x, 4), 0);
    CHECK_EQ(base::strncmp(x, x, 5), 0);
}

TEST(strncmp, DifferentFirstCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "bbc";
    static_assert(base::strncmp(X1, X2, 3) < 0);
    static_assert(base::strncmp(X1, X2, 4) < 0);
    static_assert(base::strncmp(X1, X2, 5) < 0);
    static_assert(base::strncmp(X2, X1, 3) > 0);
    static_assert(base::strncmp(X2, X1, 4) > 0);
    static_assert(base::strncmp(X2, X1, 5) > 0);
}

TEST(strncmp, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_LT(base::strncmp(x1, x2, 3), 0);
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_LT(base::strncmp(x1, x2, 5), 0);
    CHECK_GT(base::strncmp(x2, x1, 3), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 5), 0);
}

TEST(strncmp, DifferentCenterCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "acc";
    static_assert(base::strncmp(X1, X2, 3) < 0);
    static_assert(base::strncmp(X1, X2, 4) < 0);
    static_assert(base::strncmp(X1, X2, 5) < 0);
    static_assert(base::strncmp(X2, X1, 3) > 0);
    static_assert(base::strncmp(X2, X1, 4) > 0);
    static_assert(base::strncmp(X2, X1, 5) > 0);
}

TEST(strncmp, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_LT(base::strncmp(x1, x2, 3), 0);
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_LT(base::strncmp(x1, x2, 5), 0);
    CHECK_GT(base::strncmp(x2, x1, 3), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 5), 0);
}

TEST(strncmp, DifferentLastCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abd";
    static_assert(base::strncmp(X1, X2, 3) < 0);
    static_assert(base::strncmp(X1, X2, 4) < 0);
    static_assert(base::strncmp(X1, X2, 5) < 0);
    static_assert(base::strncmp(X2, X1, 3) > 0);
    static_assert(base::strncmp(X2, X1, 4) > 0);
    static_assert(base::strncmp(X2, X1, 5) > 0);
}

TEST(strncmp, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_LT(base::strncmp(x1, x2, 3), 0);
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_LT(base::strncmp(x1, x2, 5), 0);
    CHECK_GT(base::strncmp(x2, x1, 3), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 5), 0);
}

TEST(strncmp, FirstNullTerminatorStatic) {
    constexpr const char X1[] = "\0abc";
    constexpr const char X2[] = "\0xyz";
    static_assert(base::strncmp(X1, X2, 4) == 0);
    static_assert(base::strncmp(X1, X2, 5) == 0);
    static_assert(base::strncmp(X1, X2, 6) == 0);
}

TEST(strncmp, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::strncmp(x1, x2, 4), 0);
    CHECK_EQ(base::strncmp(x1, x2, 5), 0);
    CHECK_EQ(base::strncmp(x1, x2, 6), 0);
}

TEST(strncmp, TailAfterNullTerminatorStatic) {
    constexpr const char X1[] = "0\0abc";
    constexpr const char X2[] = "0\0xyz";
    static_assert(base::strncmp(X1, X2, 5) == 0);
    static_assert(base::strncmp(X1, X2, 6) == 0);
    static_assert(base::strncmp(X1, X2, 7) == 0);
}

TEST(strncmp, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::strncmp(x1, x2, 5), 0);
    CHECK_EQ(base::strncmp(x1, x2, 6), 0);
    CHECK_EQ(base::strncmp(x1, x2, 7), 0);
}

TEST(strncmp, DifferentLengthStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abcd";
    static_assert(base::strncmp(X1, X2, 3) == 0);
    static_assert(base::strncmp(X2, X1, 3) == 0);
    static_assert(base::strncmp(X1, X2, 4) < 0);
    static_assert(base::strncmp(X1, X2, 5) < 0);
    static_assert(base::strncmp(X1, X2, 6) < 0);
    static_assert(base::strncmp(X2, X1, 4) > 0);
    static_assert(base::strncmp(X2, X1, 5) > 0);
    static_assert(base::strncmp(X2, X1, 6) > 0);
}

TEST(strncmp, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_EQ(base::strncmp(x1, x2, 3), 0);
    CHECK_EQ(base::strncmp(x2, x1, 3), 0);
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_LT(base::strncmp(x1, x2, 5), 0);
    CHECK_LT(base::strncmp(x1, x2, 6), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 5), 0);
    CHECK_GT(base::strncmp(x2, x1, 6), 0);
}

TEST(strncmp, DifferentCaseStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "ABC";
    static_assert(base::strncmp(X2, X1, 3) != 0);
    static_assert(base::strncmp(X2, X1, 4) != 0);
    static_assert(base::strncmp(X2, X1, 5) != 0);
}

TEST(strncmp, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_NE(base::strncmp(x1, x2, 3), 0);
    CHECK_NE(base::strncmp(x1, x2, 4), 0);
    CHECK_NE(base::strncmp(x1, x2, 5), 0);
}

TEST(strncmp, MoreThan7fCharsStatic) {
    constexpr const char X1[] = "\x80";
    constexpr const char X2[] = "\x7f";
    static_assert(base::strncmp(X1, X2, 1) > 0);
    static_assert(base::strncmp(X1, X2, 2) > 0);
    static_assert(base::strncmp(X1, X2, 3) > 0);
    static_assert(base::strncmp(X2, X1, 1) < 0);
    static_assert(base::strncmp(X2, X1, 2) < 0);
    static_assert(base::strncmp(X2, X1, 3) < 0);
}

TEST(strncmp, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_GT(base::strncmp(x1, x2, 1), 0);
    CHECK_GT(base::strncmp(x1, x2, 2), 0);
    CHECK_GT(base::strncmp(x1, x2, 3), 0);
    CHECK_LT(base::strncmp(x2, x1, 1), 0);
    CHECK_LT(base::strncmp(x2, x1, 2), 0);
    CHECK_LT(base::strncmp(x2, x1, 3), 0);
}

TEST(strncmp, BorderCharsStatic) {
    constexpr const char X1[] = "\xff";
    constexpr const char X2[] = "\x00";
    static_assert(base::strncmp(X1, X2, 1) > 0);
    static_assert(base::strncmp(X1, X2, 2) > 0);
    static_assert(base::strncmp(X1, X2, 3) > 0);
    static_assert(base::strncmp(X2, X1, 1) < 0);
    static_assert(base::strncmp(X2, X1, 2) < 0);
    static_assert(base::strncmp(X2, X1, 3) < 0);
}

TEST(strncmp, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_GT(base::strncmp(x1, x2, 1), 0);
    CHECK_GT(base::strncmp(x1, x2, 2), 0);
    CHECK_GT(base::strncmp(x1, x2, 3), 0);
    CHECK_LT(base::strncmp(x2, x1, 1), 0);
    CHECK_LT(base::strncmp(x2, x1, 2), 0);
    CHECK_LT(base::strncmp(x2, x1, 3), 0);
}

TEST(strncmp, LongStrings) {
    constexpr size_t SIZE = 10'000'000;

    char* const x1 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x1, SIZE);

    char* const x2 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x2, SIZE);

    CHECK_EQ(base::strncmp(x1, x2, SIZE / 2), 0);
    CHECK_EQ(base::strncmp(x1, x2, SIZE - 1), 0);
    CHECK_EQ(base::strncmp(x1, x2, SIZE    ), 0);
    CHECK_EQ(base::strncmp(x1, x2, SIZE + 1), 0);
    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}
