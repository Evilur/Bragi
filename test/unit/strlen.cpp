#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strlen, EmptyStringConstexpr) {
    CHECK_EQ(base::strlen(""), 0);
}

TEST(strlen, EmptyStringRuntime) {
    const char* volatile const x = "";
    CHECK_EQ(base::strlen(x), 0);
}

TEST(strlen, ShortStringConstexpr) {
    CHECK_EQ(base::strlen("a"), 1);
}

TEST(strlen, ShortStringRuntime) {
    const char* volatile const x = "a";
    CHECK_EQ(base::strlen(x), 1);
}

TEST(strlen, DefaultStringConstexpr) {
    CHECK_EQ(base::strlen("Hello"), 5);
}

TEST(strlen, DefaultStringRuntime) {
    const char* volatile const x = "Hello";
    CHECK_EQ(base::strlen(x), 5);
}

TEST(strlen, WithSpacesConstexpr) {
    CHECK_EQ(base::strlen("Hello, World!"), 13);
}

TEST(strlen, WithSpacesRuntime) {
    const char* volatile const x = "Hello, World!";
    CHECK_EQ(base::strlen(x), 13);
}

TEST(strlen, SpacesOnlyConstexpr) {
    CHECK_EQ(base::strlen("     "), 5);
}

TEST(strlen, SpacesOnlyRuntime) {
    const char* volatile const x = "     ";
    CHECK_EQ(base::strlen(x), 5);
}

TEST(strlen, SpecialCharsConstexpr) {
    CHECK_EQ(base::strlen("a\nb"), 3);
    CHECK_EQ(base::strlen("a\tb"), 3);
}

TEST(strlen, SpecialCharsRuntime) {
    const char* volatile const x1 = "a\nb";
    const char* volatile const x2 = "a\tb";
    CHECK_EQ(base::strlen(x1), 3);
    CHECK_EQ(base::strlen(x2), 3);
}

TEST(strlen, StartWithNullTerminatorConstexpr) {
    CHECK_EQ(base::strlen("\0abc"), 0);
}

TEST(strlen, StartWithNullTerminatorRuntime) {
    const char* volatile const x = "\0abc";
    CHECK_EQ(base::strlen(x), 0);
}

TEST(strlen, NullTerminatorInCenterConstexpr) {
    CHECK_EQ(base::strlen("ab\0cd"), 2);
}

TEST(strlen, NullTerminatorInCenterRuntime) {
    const char* volatile const x = "ab\0cd";
    CHECK_EQ(base::strlen(x), 2);
}

TEST(strlen, MoreThat7fCharsConstexpr) {
    CHECK_EQ(base::strlen("\x80\x81\x82"), 3);
}

TEST(strlen, MoreThat7fCharsRuntime) {
    const char* volatile const x = "\x80\x81\x82";
    CHECK_EQ(base::strlen(x), 3);
}

TEST(strlen, BorderCharsConstexpr) {
    CHECK_EQ(base::strlen("\xff\xff\xff"), 3);
}

TEST(strlen, BorderCharsRuntime) {
    const char* volatile const x = "\xff\xff\xff";
    CHECK_EQ(base::strlen(x), 3);
}

TEST(strlen, LongString) {
    constexpr size_t SIZE = 10'000'000;

    char* const x = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x, SIZE);

    CHECK_EQ(base::strlen(x), SIZE - 1);
    base::free<char[]>(x, SIZE);
}
