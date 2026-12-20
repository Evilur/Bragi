#include "base/memory.h"
#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strcmp, EmptyStringsStatic) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = { '\0' };
    static_assert(base::strcmp(X1, X2) == 0);
}

TEST(strcmp, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(strcmp, EqualStringsStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);
}

TEST(strcmp, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(strcmp, EqualStringsDifferentPointersStatic) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);
}

TEST(strcmp, EqualStringsDifferentPointersRuntime) {
    const char x1[] = "abc";
    char x2[sizeof(x1)]; base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(strcmp, EqualPointersStatic) {
    constexpr const char* const X = "abc";
    CHECK_EQ(base::strcmp(X, X), 0);
}

TEST(strcmp, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strcmp(x, x), 0);
}

TEST(strcmp, DifferentFirstCharStatic) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "bbc";
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);
}

TEST(strcmp, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(strcmp, DifferentCenterCharStatic) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "acc";
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);
}

TEST(strcmp, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(strcmp, DifferentLastCharStatic) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abd";
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);
}

TEST(strcmp, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(strcmp, FirstNullTerminatorStatic) {
    constexpr const char* const X1 = "\0abc";
    constexpr const char* const X2 = "\0xyz";
    static_assert(base::strcmp(X1, X2) == 0);
}

TEST(strcmp, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(strcmp, TailAfterNullTerminatorStatic) {
    constexpr const char* const X1 = "0\0abc";
    constexpr const char* const X2 = "0\0xyz";
    static_assert(base::strcmp(X1, X2) == 0);
}

TEST(strcmp, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(strcmp, DifferentLengthStringsStatic) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abcd";
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);
}

TEST(strcmp, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(strcmp, DifferentCaseStringsStatic) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ABC";
    static_assert(base::strcmp(X2, X1) != 0);
}

TEST(strcmp, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_NE(base::strcmp(x1, x2), 0);
}

TEST(strcmp, MoreThan7fCharsStatic) {
    constexpr const char* const X1 = "\x80";
    constexpr const char* const X2 = "\x7f";
    static_assert(base::strcmp(X1, X2) > 0);
    static_assert(base::strcmp(X2, X1) < 0);
}

TEST(strcmp, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_GT(base::strcmp(x1, x2), 0);
    CHECK_LT(base::strcmp(x2, x1), 0);
}

TEST(strcmp, BorderCharsStatic) {
    constexpr const char* const X1 = "\xff";
    constexpr const char* const X2 = "\x00";
    static_assert(base::strcmp(X1, X2) > 0);
    static_assert(base::strcmp(X2, X1) < 0);
}

TEST(strcmp, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_GT(base::strcmp(x1, x2), 0);
    CHECK_LT(base::strcmp(x2, x1), 0);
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
