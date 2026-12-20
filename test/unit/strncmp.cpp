#include "base/memory.h"
#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strncmp, EmptyStringsConsteval) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = { '\0' };
    CHECK_EQ(base::strncmp(X1, X2, 1), 0);
}

TEST(strncmp, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::strncmp(x1, x2, 1), 0);
}

TEST(strncmp, EqualStringsConsteval) {
    CHECK_EQ(base::strncmp("abc", "abc", 4), 0);
}

TEST(strncmp, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strncmp(x1, x2, 4), 0);
}

TEST(strncmp, EqualStringsDifferentPointersConsteval) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strncmp(X1, X2, 4), 0);
}

TEST(strncmp, EqualStringsDifferentPointersRuntime) {
    const char x1[] = "abc";
    char x2[sizeof(x1)]; base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::strncmp(x1, x2, 4), 0);
}

TEST(strncmp, EqualPointersConsteval) {
    constexpr const char* const X = "abc";
    CHECK_EQ(base::strncmp(X, X, 4), 0);
}

TEST(strncmp, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strncmp(x, x, 4), 0);
}

TEST(strncmp, DifferentFirstCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "bbc";
    CHECK_LT(base::strncmp(X1, X2, 4), 0);
    CHECK_GT(base::strncmp(X2, X1, 4), 0);
}

TEST(strncmp, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
}

TEST(strncmp, DifferentCenterCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "acc";
    CHECK_LT(base::strncmp(X1, X2, 4), 0);
    CHECK_GT(base::strncmp(X2, X1, 4), 0);
}

TEST(strncmp, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
}

TEST(strncmp, DifferentLastCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abd";
    CHECK_LT(base::strncmp(X1, X2, 4), 0);
    CHECK_GT(base::strncmp(X2, X1, 4), 0);
}

TEST(strncmp, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_LT(base::strncmp(x1, x2, 4), 0);
    CHECK_GT(base::strncmp(x2, x1, 4), 0);
}

TEST(strncmp, FirstNullTerminatorConsteval) {
    constexpr const char* const X1 = "\0abc";
    constexpr const char* const X2 = "\0xyz";
    CHECK_EQ(base::strncmp(X1, X2, 5), 0);
}

TEST(strncmp, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::strncmp(x1, x2, 5), 0);
}

TEST(strncmp, TailAfterNullTerminatorConsteval) {
    constexpr const char* const X1 = "0\0abc";
    constexpr const char* const X2 = "0\0xyz";
    CHECK_EQ(base::strncmp(X1, X2, 6), 0);
}

TEST(strncmp, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::strncmp(x1, x2, 6), 0);
}

TEST(strncmp, DifferentLengthStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abcd";
    CHECK_LT(base::strncmp(X1, X2, 5), 0);
    CHECK_GT(base::strncmp(X2, X1, 5), 0);
}

TEST(strncmp, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_LT(base::strncmp(x1, x2, 5), 0);
    CHECK_GT(base::strncmp(x2, x1, 5), 0);
}

TEST(strncmp, DifferentCaseStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ABC";
    CHECK_NE(base::strncmp(X1, X2, 4), 0);
}

TEST(strncmp, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_NE(base::strncmp(x1, x2, 4), 0);
}

TEST(strncmp, MoreThan7fCharsConstexpr) {
    constexpr const char* const X1 = "\x80";
    constexpr const char* const X2 = "\x7f";
    CHECK_GT(base::strncmp(X1, X2, 2), 0);
    CHECK_LT(base::strncmp(X2, X1, 2), 0);
}

TEST(strncmp, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_GT(base::strncmp(x1, x2, 2), 0);
    CHECK_LT(base::strncmp(x2, x1, 2), 0);
}

TEST(strncmp, BorderCharsConstexpr) {
    constexpr const char* const X1 = "\xff";
    constexpr const char* const X2 = "\x00";
    CHECK_GT(base::strncmp(X1, X2, 2), 0);
    CHECK_LT(base::strncmp(X2, X1, 2), 0);
}

TEST(strncmp, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_GT(base::strncmp(x1, x2, 2), 0);
    CHECK_LT(base::strncmp(x2, x1, 2), 0);
}

TEST(strncmp, LongStrings) {
    constexpr size_t SIZE = 10'000'000;

    char* const x1 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x1, SIZE);

    char* const x2 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x2, SIZE);

    CHECK_EQ(base::strncmp(x1, x2, SIZE), 0);
    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}

TEST(strncmp, ZeroLenghtConsteval) {
    CHECK_EQ(base::strncmp("abc", "xyz", 0), 0);
}

TEST(strncmp, ZeroLenghtRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "xyz";
    CHECK_EQ(base::strncmp(x1, x2, 0), 0);
}

TEST(strncmp, ZeroLenghtEqualStringsConsteval) {
    CHECK_EQ(base::strncmp("abc", "abc", 0), 0);
}

TEST(strncmp, ZeroLenghtEqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strncmp(x1, x2, 0), 0);
}

TEST(strncmp, EqualNonStringBuffersConsteval) {
    constexpr const char X1[] = { 'a', 'b', 'c' };
    constexpr const char X2[] = { 'a', 'b', 'c' };
    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strncmp(X1, X2, 3), 0);
}

TEST(strncmp, EqualNonStringBuffersRuntime) {
    const char x1[] = { 'a', 'b', 'c' };
    char x2[sizeof(x1)]; base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::strncmp(x1, x2, 3), 0);
}

TEST(strncmp, DiffAfterBorderConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "axc";
    CHECK_EQ(base::strncmp(X1, X2, 1), 0);
}

TEST(strncmp, DiffAfterBorderRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "axc";
    CHECK_EQ(base::strncmp(x1, x2, 1), 0);
}

TEST(strncmp, DiffOnBorderConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "axc";
    CHECK_NE(base::strncmp(X1, X2, 2), 0);
}

TEST(strncmp, DiffOnBorderRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "axc";
    CHECK_NE(base::strncmp(x1, x2, 2), 0);
}

TEST(strncmp, TooLittleLengthConsteval) {
    constexpr const char* const X1 = "abcdef";
    constexpr const char* const X2 = "abcxyz";
    CHECK_EQ(base::strncmp(X1, X2, 3), 0);
}

TEST(strncmp, TooLittleLengthRuntime) {
    const char* volatile const x1 = "abcdef";
    const char* volatile const x2 = "abcxyz";
    CHECK_EQ(base::strncmp(x1, x2, 3), 0);
}

TEST(strncmp, TooLargeLengthConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abc";
    CHECK_EQ(base::strncmp(X1, X2, 16), 0);
}

TEST(strncmp, TooLargeLengthRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strncmp(x1, x2, 16), 0);
}

TEST(strncmp, DifferentStringLengthConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ab";
    CHECK_EQ(base::strncmp(X1, X2, 2), 0);
    CHECK_NE(base::strncmp(X1, X2, 3), 0);
}

TEST(strncmp, DifferentStringLengthRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ab";
    CHECK_EQ(base::strncmp(x1, x2, 2), 0);
    CHECK_NE(base::strncmp(x1, x2, 3), 0);
}
