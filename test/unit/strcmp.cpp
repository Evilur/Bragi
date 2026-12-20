#include "base/memory.h"
#include "base/string.h"
#include "core/test.h"

TEST(StrCmp, EmptyStringsConsteval) {
    CHECK_EQ(base::strcmp("", ""), 0);
}

TEST(StrCmp, EmptyStringsRuntime) {
    const char* volatile const x1 = "";
    const char * volatile const x2 = "";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, EqualStringsConsteval) {
    CHECK_EQ(base::strcmp("abc", "abc"), 0);
}

TEST(StrCmp, EqualStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abc";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, EqualStringsDifferentPointersConsteval) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[sizeof(X1)] = { 'a', 'b', 'c', '\0' };
    REQUIRE_NE(+X1, +X2);
    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(StrCmp, EqualStringsDifferentPointersRuntime) {
    const char x1[] = "abc";
    char x2[sizeof(x1)];
    base::memcpy(x2, x1, sizeof(x1));
    REQUIRE_NE(+x1, +x2);
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, EqualPointersConsteval) {
    constexpr const char* const X = "abc";
    CHECK_EQ(base::strcmp(X, X), 0);
}

TEST(StrCmp, EqualPointersRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strcmp(x, x), 0);
}

TEST(StrCmp, DifferentFirstCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "bbc";
    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, DifferentFirstCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "bbc";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(StrCmp, DifferentCenterCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "acc";
    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, DifferentCenterCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "acc";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(StrCmp, DifferentLastCharConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abd";
    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, DifferentLastCharRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abd";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(StrCmp, FirstNullTerminatorConsteval) {
    constexpr const char* const X1 = "\0abc";
    constexpr const char* const X2 = "\0xyz";
    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(StrCmp, FirstNullTerminatorRuntime) {
    const char* volatile const x1 = "\0abc";
    const char* volatile const x2 = "\0xyz";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, TailAfterNullTerminatorConsteval) {
    constexpr const char* const X1 = "0\0abc";
    constexpr const char* const X2 = "0\0xyz";
    CHECK_EQ(base::strcmp(X1, X2), 0);
}

TEST(StrCmp, TailAfterNullTerminatorRuntime) {
    const char* volatile const x1 = "0\0abc";
    const char* volatile const x2 = "0\0xyz";
    CHECK_EQ(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, DifferentLengthStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "abcd";
    CHECK_LT(base::strcmp(X1, X2), 0);
    CHECK_GT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, DifferentLengthStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "abcd";
    CHECK_LT(base::strcmp(x1, x2), 0);
    CHECK_GT(base::strcmp(x2, x1), 0);
}

TEST(StrCmp, DifferentCaseStringsConsteval) {
    constexpr const char* const X1 = "abc";
    constexpr const char* const X2 = "ABC";
    CHECK_NE(base::strcmp(X1, X2), 0);
}

TEST(StrCmp, DifferentCaseStringsRuntime) {
    const char* volatile const x1 = "abc";
    const char* volatile const x2 = "ABC";
    CHECK_NE(base::strcmp(x1, x2), 0);
}

TEST(StrCmp, MoreThan7fCharsConstexpr) {
    constexpr const char* const X1 = "\x80";
    constexpr const char* const X2 = "\x7f";
    CHECK_GT(base::strcmp(X1, X2), 0);
    CHECK_LT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, MoreThan7fCharsRuntime) {
    const char* volatile const x1 = "\x80";
    const char* volatile const x2 = "\x7f";
    CHECK_GT(base::strcmp(x1, x2), 0);
    CHECK_LT(base::strcmp(x2, x1), 0);
}

TEST(StrCmp, BorderCharsConstexpr) {
    constexpr const char* const X1 = "\xff";
    constexpr const char* const X2 = "\x00";
    CHECK_GT(base::strcmp(X1, X2), 0);
    CHECK_LT(base::strcmp(X2, X1), 0);
}

TEST(StrCmp, BorderCharsRuntime) {
    const char* volatile const x1 = "\xff";
    const char* volatile const x2 = "\x00";
    CHECK_GT(base::strcmp(x1, x2), 0);
    CHECK_LT(base::strcmp(x2, x1), 0);
}
