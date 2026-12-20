#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strnlen, EmptyStringConstexpr) {
    CHECK_EQ(base::strnlen("", 1), 0);
    CHECK_EQ(base::strnlen("", 16), 0);
}

TEST(strnlen, EmptyStringRuntime) {
    const char* volatile const x = "";
    CHECK_EQ(base::strnlen(x, 1), 0);
    CHECK_EQ(base::strnlen(x, 16), 0);
}

TEST(strnlen, ShortStringConstexpr) {
    CHECK_EQ(base::strnlen("a", 2), 1);
    CHECK_EQ(base::strnlen("a", 16), 1);
}

TEST(strnlen, ShortStringRuntime) {
    const char* volatile const x = "a";
    CHECK_EQ(base::strnlen(x, 2), 1);
    CHECK_EQ(base::strnlen(x, 16), 1);
}

TEST(strnlen, DefaultStringConstexpr) {
    CHECK_EQ(base::strnlen("Hello", 6), 5);
    CHECK_EQ(base::strnlen("Hello", 16), 5);
}

TEST(strnlen, DefaultStringRuntime) {
    const char* volatile const x = "Hello";
    CHECK_EQ(base::strnlen(x, 6), 5);
    CHECK_EQ(base::strnlen(x, 16), 5);
}

TEST(strnlen, WithSpacesConstexpr) {
    CHECK_EQ(base::strnlen("Hello, World!", 14), 13);
    CHECK_EQ(base::strnlen("Hello, World!", 16), 13);
}

TEST(strnlen, WithSpacesRuntime) {
    const char* volatile const x = "Hello, World!";
    CHECK_EQ(base::strnlen(x, 14), 13);
    CHECK_EQ(base::strnlen(x, 16), 13);
}

TEST(strnlen, SpacesOnlyConstexpr) {
    CHECK_EQ(base::strnlen("     ", 6), 5);
    CHECK_EQ(base::strnlen("     ", 16), 5);
}

TEST(strnlen, SpacesOnlyRuntime) {
    const char* volatile const x = "     ";
    CHECK_EQ(base::strnlen(x, 6), 5);
    CHECK_EQ(base::strnlen(x, 16), 5);
}

TEST(strnlen, SpecialCharsConstexpr) {
    CHECK_EQ(base::strnlen("a\nb", 4), 3);
    CHECK_EQ(base::strnlen("a\nb", 16), 3);
    CHECK_EQ(base::strnlen("a\tb", 4), 3);
    CHECK_EQ(base::strnlen("a\tb", 16), 3);
}

TEST(strnlen, SpecialCharsRuntime) {
    const char* volatile const x1 = "a\nb";
    const char* volatile const x2 = "a\tb";
    CHECK_EQ(base::strnlen(x1, 4), 3);
    CHECK_EQ(base::strnlen(x1, 16), 3);
    CHECK_EQ(base::strnlen(x2, 4), 3);
    CHECK_EQ(base::strnlen(x2, 16), 3);
}

TEST(strnlen, StartWithNullTerminatorConstexpr) {
    CHECK_EQ(base::strnlen("\0abc", 5), 0);
    CHECK_EQ(base::strnlen("\0abc", 16), 0);
}

TEST(strnlen, StartWithNullTerminatorRuntime) {
    const char* volatile const x = "\0abc";
    CHECK_EQ(base::strnlen(x, 5), 0);
    CHECK_EQ(base::strnlen(x, 16), 0);
}

TEST(strnlen, NullTerminatorInCenterConstexpr) {
    CHECK_EQ(base::strnlen("ab\0cd", 6), 2);
    CHECK_EQ(base::strnlen("ab\0cd", 16), 2);
}

TEST(strnlen, NullTerminatorInCenterRuntime) {
    const char* volatile const x = "ab\0cd";
    CHECK_EQ(base::strnlen(x, 6), 2);
    CHECK_EQ(base::strnlen(x, 16), 2);
}

TEST(strnlen, MoreThat7fCharsConstexpr) {
    CHECK_EQ(base::strnlen("\x80\x81\x82", 4), 3);
    CHECK_EQ(base::strnlen("\x80\x81\x82", 16), 3);
}

TEST(strnlen, MoreThat7fCharsRuntime) {
    const char* volatile const x = "\x80\x81\x82";
    CHECK_EQ(base::strnlen(x, 4), 3);
    CHECK_EQ(base::strnlen(x, 16), 3);
}

TEST(strnlen, BorderCharsConstexpr) {
    CHECK_EQ(base::strnlen("\xff\xff\xff", 4), 3);
    CHECK_EQ(base::strnlen("\xff\xff\xff", 16), 3);
}

TEST(strnlen, BorderCharsRuntime) {
    const char* volatile const x = "\xff\xff\xff";
    CHECK_EQ(base::strnlen(x, 4), 3);
    CHECK_EQ(base::strnlen(x, 16), 3);
}

TEST(strnlen, LongString) {
    constexpr size_t SIZE = 10'000'000;

    char* const x = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x, SIZE);

    CHECK_EQ(base::strnlen(x, SIZE), SIZE - 1);
    base::free<char[]>(x, SIZE);
}

TEST(strnlen, ZeroLengthConstexpr) {
    CHECK_EQ(base::strnlen("abc", 0), 0);
}

TEST(strnlen, ZeroLengthRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strnlen(x, 0), 0);
}

TEST(strnlen, ShortLengthConstexpr) {
    CHECK_EQ(base::strnlen("abc", 1), 1);
}

TEST(strnlen, ShortLengthRuntime) {
    const char* volatile const x = "abc";
    CHECK_EQ(base::strnlen(x, 1), 1);
}
