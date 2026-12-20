#include "base/memory.h"
#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(streq, EmptyStringsConsteval) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = { '\0' };
    CHECK_EQ(base::streq(X1, X2), true);
}

TEST(streq, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::streq(x1, x2), true);
}

TEST(streq, EqualStringsConsteval) {
    CHECK_EQ(base::streq("abc", "abc"), true);
}

TEST(streq, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::streq(x1, x2), true);
}

TEST(streq, EqualStringsDifferentPointersConsteval) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = { 'a', 'b', 'c', '\0' };
    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::streq(X1, X2), true);
}

TEST(streq, EqualStringsDifferentPointersRuntime) {
    const char x1[] = "abc";
    char x2[sizeof(x1)]; base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::streq(x1, x2), true);
}

TEST(streq, EqualPointersConsteval) {
    constexpr const char* const X = "abc";
    CHECK_EQ(base::streq(X, X), true);
}

TEST(streq, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::streq(x, x), true);
}

TEST(streq, DifferentFirstCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "bbc";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, DifferentCenterCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "acc";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, DifferentLastCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abd";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, FirstNullTerminatorConsteval) {
    constexpr const char* const X1 = "\0abc";
    constexpr const char* const X2 = "\0xyz";
    CHECK_EQ(base::streq(X1, X2), true);
}

TEST(streq, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::streq(x1, x2), true);
}

TEST(streq, TailAfterNullTerminatorConsteval) {
    constexpr const char* const X1 = "0\0abc";
    constexpr const char* const X2 = "0\0xyz";
    CHECK_EQ(base::streq(X1, X2), true);
}

TEST(streq, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::streq(x1, x2), true);
}

TEST(streq, DifferentLengthStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abcd";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, DifferentCaseStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ABC";
    CHECK_EQ(base::streq(X1, X2), false);
}

TEST(streq, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_EQ(base::streq(x1, x2), false);
}

TEST(streq, MoreThan7fCharsConstexpr) {
    constexpr const char* const X1 = "\x80";
    constexpr const char* const X2 = "\x7f";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, BorderCharsConstexpr) {
    constexpr const char* const X1 = "\xff";
    constexpr const char* const X2 = "\x00";
    CHECK_EQ(base::streq(X1, X2), false);
    CHECK_EQ(base::streq(X2, X1), false);
}

TEST(streq, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_EQ(base::streq(x1, x2), false);
    CHECK_EQ(base::streq(x2, x1), false);
}

TEST(streq, LongStrings) {
    constexpr size_t SIZE = 10'000'000;

    char* const x1 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x1, SIZE);

    char* const x2 = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x2, SIZE);

    CHECK_EQ(base::streq(x1, x2), true);
    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}

TEST(strneq, ZeroLenghtConsteval) {
    CHECK_EQ(base::strneq("abc", "xyz", 0), true);
}

TEST(strneq, ZeroLenghtRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "xyz";
    CHECK_EQ(base::strneq(x1, x2, 0), true);
}

TEST(strneq, ZeroLenghtEqualStringsConsteval) {
    CHECK_EQ(base::strneq("abc", "abc", 0), true);
}

TEST(strneq, ZeroLenghtEqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strneq(x1, x2, 0), true);
}

TEST(strneq, EqualNonStringBuffersConsteval) {
    constexpr const char X1[] = { 'a', 'b', 'c' };
    constexpr const char X2[] = { 'a', 'b', 'c' };
    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strneq(X1, X2, 3), true);
}

TEST(strneq, EqualNonStringBuffersRuntime) {
    const char x1[] = { 'a', 'b', 'c' };
    char x2[sizeof(x1)]; base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::strneq(x1, x2, 3), true);
}

TEST(strneq, DiffAfterBorderConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "axc";
    CHECK_EQ(base::strneq(X1, X2, 1), true);
}

TEST(strneq, DiffAfterBorderRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "axc";
    CHECK_EQ(base::strneq(x1, x2, 1), true);
}

TEST(strneq, DiffOnBorderConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "axc";
    CHECK_EQ(base::strneq(X1, X2, 2), false);
}

TEST(strneq, DiffOnBorderRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "axc";
    CHECK_EQ(base::strneq(x1, x2, 2), false);
}

TEST(strneq, TooLittleLengthConsteval) {
    constexpr const char* const X1 = "abcdef";
    constexpr const char* const X2 = "abcxyz";
    CHECK_EQ(base::strneq(X1, X2, 3), true);
}

TEST(strneq, TooLittleLengthRuntime) {
    const char* volatile const x1 = "abcdef";
    const char* volatile const x2 = "abcxyz";
    CHECK_EQ(base::strneq(x1, x2, 3), true);
}

TEST(strneq, TooLargeLengthConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abc";
    CHECK_EQ(base::strneq(X1, X2, 16), true);
}

TEST(strneq, TooLargeLengthRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strneq(x1, x2, 16), true);
}

TEST(strneq, DifferentStringLengthConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ab";
    CHECK_EQ(base::strneq(X1, X2, 2), true);
    CHECK_EQ(base::strneq(X1, X2, 3), false);
}

TEST(strneq, DifferentStringLengthRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ab";
    CHECK_EQ(base::strneq(x1, x2, 2), true);
    CHECK_EQ(base::strneq(x1, x2, 3), false);
}
