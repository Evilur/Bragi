#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strneq, EmptyStringsStatic) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = { '\0' };
    static_assert(base::strneq(X1, X2, 0));
    static_assert(base::strneq(X1, X2, 1));
    static_assert(base::strneq(X1, X2, 2));
}

TEST(strneq, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::strneq(x1, x2, 0), true);
    CHECK_EQ(base::strneq(x1, x2, 1), true);
    CHECK_EQ(base::strneq(x1, x2, 2), true);
}

TEST(strneq, EqualStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    static_assert(+X1 != +X2);
    static_assert(base::strneq(X1, X2, 3));
    static_assert(base::strneq(X1, X2, 4));
    static_assert(base::strneq(X1, X2, 5));
}

TEST(strneq, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strneq(x1, x2, 3), true);
    CHECK_EQ(base::strneq(x1, x2, 4), true);
    CHECK_EQ(base::strneq(x1, x2, 5), true);
}

TEST(strneq, EqualPointersStatic) {
    constexpr const char X[] = "abc";
    static_assert(base::strneq(X, X, 3));
    static_assert(base::strneq(X, X, 4));
    static_assert(base::strneq(X, X, 5));
}

TEST(strneq, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strneq(x, x, 3), true);
    CHECK_EQ(base::strneq(x, x, 4), true);
    CHECK_EQ(base::strneq(x, x, 5), true);
}

TEST(strneq, DifferentFirstCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "bbc";
    static_assert(!base::strneq(X1, X2, 3));
    static_assert(!base::strneq(X1, X2, 4));
    static_assert(!base::strneq(X1, X2, 5));
    static_assert(!base::strneq(X2, X1, 3));
    static_assert(!base::strneq(X2, X1, 4));
    static_assert(!base::strneq(X2, X1, 5));
}

TEST(strneq, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x1, x2, 4), false);
    CHECK_EQ(base::strneq(x1, x2, 5), false);
    CHECK_EQ(base::strneq(x2, x1, 3), false);
    CHECK_EQ(base::strneq(x2, x1, 4), false);
    CHECK_EQ(base::strneq(x2, x1, 5), false);
}

TEST(strneq, DifferentCenterCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "acc";
    static_assert(!base::strneq(X1, X2, 3));
    static_assert(!base::strneq(X1, X2, 4));
    static_assert(!base::strneq(X1, X2, 5));
    static_assert(!base::strneq(X2, X1, 3));
    static_assert(!base::strneq(X2, X1, 4));
    static_assert(!base::strneq(X2, X1, 5));
}

TEST(strneq, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x1, x2, 4), false);
    CHECK_EQ(base::strneq(x1, x2, 5), false);
    CHECK_EQ(base::strneq(x2, x1, 3), false);
    CHECK_EQ(base::strneq(x2, x1, 4), false);
    CHECK_EQ(base::strneq(x2, x1, 5), false);
}

TEST(strneq, DifferentLastCharStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abd";
    static_assert(!base::strneq(X1, X2, 3));
    static_assert(!base::strneq(X1, X2, 4));
    static_assert(!base::strneq(X1, X2, 5));
    static_assert(!base::strneq(X2, X1, 3));
    static_assert(!base::strneq(X2, X1, 4));
    static_assert(!base::strneq(X2, X1, 5));
}

TEST(strneq, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x1, x2, 4), false);
    CHECK_EQ(base::strneq(x1, x2, 5), false);
    CHECK_EQ(base::strneq(x2, x1, 3), false);
    CHECK_EQ(base::strneq(x2, x1, 4), false);
    CHECK_EQ(base::strneq(x2, x1, 5), false);
}

TEST(strneq, FirstNullTerminatorStatic) {
    constexpr const char X1[] = "\0abc";
    constexpr const char X2[] = "\0xyz";
    static_assert(base::strneq(X1, X2, 4));
    static_assert(base::strneq(X1, X2, 5));
    static_assert(base::strneq(X1, X2, 6));
}

TEST(strneq, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::strneq(x1, x2, 4), true);
    CHECK_EQ(base::strneq(x1, x2, 5), true);
    CHECK_EQ(base::strneq(x1, x2, 6), true);
}

TEST(strneq, TailAfterNullTerminatorStatic) {
    constexpr const char X1[] = "0\0abc";
    constexpr const char X2[] = "0\0xyz";
    static_assert(base::strneq(X1, X2, 5));
    static_assert(base::strneq(X1, X2, 6));
    static_assert(base::strneq(X1, X2, 7));
}

TEST(strneq, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::strneq(x1, x2, 5), true);
    CHECK_EQ(base::strneq(x1, x2, 6), true);
    CHECK_EQ(base::strneq(x1, x2, 7), true);
}

TEST(strneq, DifferentLengthStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abcd";
    static_assert(base::strneq(X1, X2, 3));
    static_assert(base::strneq(X2, X1, 3));
    static_assert(!base::strneq(X1, X2, 4));
    static_assert(!base::strneq(X2, X1, 4));
    static_assert(!base::strneq(X2, X1, 5));
    static_assert(!base::strneq(X1, X2, 5));
    static_assert(!base::strneq(X2, X1, 6));
    static_assert(!base::strneq(X1, X2, 6));
}

TEST(strneq, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_EQ(base::strneq(x1, x2, 3), true);
    CHECK_EQ(base::strneq(x2, x1, 3), true);
    CHECK_EQ(base::strneq(x1, x2, 4), false);
    CHECK_EQ(base::strneq(x2, x1, 4), false);
    CHECK_EQ(base::strneq(x2, x1, 5), false);
    CHECK_EQ(base::strneq(x1, x2, 5), false);
    CHECK_EQ(base::strneq(x2, x1, 6), false);
    CHECK_EQ(base::strneq(x1, x2, 6), false);
}

TEST(strneq, DifferentCaseStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "ABC";
    static_assert(!base::strneq(X2, X1, 3));
    static_assert(!base::strneq(X2, X1, 4));
    static_assert(!base::strneq(X2, X1, 5));
}

TEST(strneq, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x1, x2, 4), false);
    CHECK_EQ(base::strneq(x1, x2, 5), false);
}

TEST(strneq, MoreThan7fCharsStatic) {
    constexpr const char X1[] = "\x80";
    constexpr const char X2[] = "\x7f";
    static_assert(!base::strneq(X1, X2, 1));
    static_assert(!base::strneq(X1, X2, 2));
    static_assert(!base::strneq(X1, X2, 3));
    static_assert(!base::strneq(X2, X1, 1));
    static_assert(!base::strneq(X2, X1, 2));
    static_assert(!base::strneq(X2, X1, 3));
}

TEST(strneq, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_EQ(base::strneq(x1, x2, 1), false);
    CHECK_EQ(base::strneq(x1, x2, 2), false);
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x2, x1, 1), false);
    CHECK_EQ(base::strneq(x2, x1, 2), false);
    CHECK_EQ(base::strneq(x2, x1, 3), false);
}

TEST(strneq, BorderCharsStatic) {
    constexpr const char X1[] = "\xff";
    constexpr const char X2[] = "\x00";
    static_assert(!base::strneq(X1, X2, 1));
    static_assert(!base::strneq(X1, X2, 2));
    static_assert(!base::strneq(X1, X2, 3));
    static_assert(!base::strneq(X2, X1, 1));
    static_assert(!base::strneq(X2, X1, 2));
    static_assert(!base::strneq(X2, X1, 3));
}

TEST(strneq, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_EQ(base::strneq(x1, x2, 1), false);
    CHECK_EQ(base::strneq(x1, x2, 2), false);
    CHECK_EQ(base::strneq(x1, x2, 3), false);
    CHECK_EQ(base::strneq(x2, x1, 1), false);
    CHECK_EQ(base::strneq(x2, x1, 2), false);
    CHECK_EQ(base::strneq(x2, x1, 3), false);
}

TEST(strneq, LongStrings) {
    constexpr size_t SIZE = 10'000'000;

    char* const x1 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x1, SIZE);

    char* const x2 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x2, SIZE);

    CHECK_EQ(base::strneq(x1, x2, SIZE / 2), true);
    CHECK_EQ(base::strneq(x1, x2, SIZE - 1), true);
    CHECK_EQ(base::strneq(x1, x2, SIZE    ), true);
    CHECK_EQ(base::strneq(x1, x2, SIZE + 1), true);
    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}
