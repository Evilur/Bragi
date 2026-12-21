#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/strhelper.h"

TEST(strnlen, EmptyStringStatic) {
    static_assert(base::strnlen("", 0) == 0);
    static_assert(base::strnlen("", 1) == 0);
    static_assert(base::strnlen("", 2) == 0);
}

TEST(strnlen, EmptyStringRuntime) {
    const char* volatile const x = "";
    CHECK_EQ(base::strnlen(x, 0), 0);
    CHECK_EQ(base::strnlen(x, 1), 0);
    CHECK_EQ(base::strnlen(x, 2), 0);
}

TEST(strnlen, ShortStringStatic) {
    static_assert(base::strnlen("a", 1) == 1);
    static_assert(base::strnlen("a", 2) == 1);
    static_assert(base::strnlen("a", 3) == 1);
}

TEST(strnlen, ShortStringRuntime) {
    const char* volatile const x = "a";
    CHECK_EQ(base::strnlen(x, 1), 1);
    CHECK_EQ(base::strnlen(x, 2), 1);
    CHECK_EQ(base::strnlen(x, 3), 1);
}

TEST(strnlen, DefaultStringStatic) {
    static_assert(base::strnlen("Hello", 5) == 5);
    static_assert(base::strnlen("Hello", 6) == 5);
    static_assert(base::strnlen("Hello", 7) == 5);
}

TEST(strnlen, DefaultStringRuntime) {
    const char* volatile const x = "Hello";
    CHECK_EQ(base::strnlen(x, 5), 5);
    CHECK_EQ(base::strnlen(x, 6), 5);
    CHECK_EQ(base::strnlen(x, 7), 5);
}

TEST(strnlen, WithSpacesStatic) {
    static_assert(base::strnlen("Hello, World!", 13) == 13);
    static_assert(base::strnlen("Hello, World!", 14) == 13);
    static_assert(base::strnlen("Hello, World!", 15) == 13);
}

TEST(strnlen, WithSpacesRuntime) {
    const char* volatile const x = "Hello, World!";
    CHECK_EQ(base::strnlen(x, 13), 13);
    CHECK_EQ(base::strnlen(x, 14), 13);
    CHECK_EQ(base::strnlen(x, 15), 13);
}

TEST(strnlen, SpacesOnlyStatic) {
    static_assert(base::strnlen("     ", 5) == 5);
    static_assert(base::strnlen("     ", 6) == 5);
    static_assert(base::strnlen("     ", 7) == 5);
}

TEST(strnlen, SpacesOnlyRuntime) {
    const char* volatile const x = "     ";
    CHECK_EQ(base::strnlen(x, 5), 5);
    CHECK_EQ(base::strnlen(x, 6), 5);
    CHECK_EQ(base::strnlen(x, 7), 5);
}

TEST(strnlen, SpecialCharsStatic) {
    static_assert(base::strnlen("a\nb", 3) == 3);
    static_assert(base::strnlen("a\nb", 4) == 3);
    static_assert(base::strnlen("a\nb", 5) == 3);
    static_assert(base::strnlen("a\tb", 3) == 3);
    static_assert(base::strnlen("a\tb", 4) == 3);
    static_assert(base::strnlen("a\tb", 5) == 3);
}

TEST(strnlen, SpecialCharsRuntime) {
    const char* volatile const x1 = "a\nb";
    const char* volatile const x2 = "a\tb";
    CHECK_EQ(base::strnlen(x1, 3), 3);
    CHECK_EQ(base::strnlen(x1, 4), 3);
    CHECK_EQ(base::strnlen(x1, 5), 3);
    CHECK_EQ(base::strnlen(x2, 3), 3);
    CHECK_EQ(base::strnlen(x2, 4), 3);
    CHECK_EQ(base::strnlen(x2, 5), 3);
}

TEST(strnlen, StartWithNullTerminatorStatic) {
    static_assert(base::strnlen("\0abc", 4) == 0);
    static_assert(base::strnlen("\0abc", 5) == 0);
    static_assert(base::strnlen("\0abc", 6) == 0);
}

TEST(strnlen, StartWithNullTerminatorRuntime) {
    const char* volatile const x = "\0abc";
    CHECK_EQ(base::strnlen(x, 4), 0);
    CHECK_EQ(base::strnlen(x, 5), 0);
    CHECK_EQ(base::strnlen(x, 6), 0);
}

TEST(strnlen, NullTerminatorInCenterStatic) {
    static_assert(base::strnlen("ab\0cd", 5) == 2);
    static_assert(base::strnlen("ab\0cd", 6) == 2);
    static_assert(base::strnlen("ab\0cd", 7) == 2);
}

TEST(strnlen, NullTerminatorInCenterRuntime) {
    const char* volatile const x = "ab\0cd";
    CHECK_EQ(base::strnlen(x, 5), 2);
    CHECK_EQ(base::strnlen(x, 6), 2);
    CHECK_EQ(base::strnlen(x, 7), 2);
}

TEST(strnlen, MoreThat7fCharsStatic) {
    static_assert(base::strnlen("\x80\x81\x82", 3) == 3);
    static_assert(base::strnlen("\x80\x81\x82", 4) == 3);
    static_assert(base::strnlen("\x80\x81\x82", 5) == 3);
}

TEST(strnlen, MoreThat7fCharsRuntime) {
    const char* volatile const x = "\x80\x81\x82";
    CHECK_EQ(base::strnlen(x, 3), 3);
    CHECK_EQ(base::strnlen(x, 4), 3);
    CHECK_EQ(base::strnlen(x, 5), 3);
}

TEST(strnlen, BorderCharsStatic) {
    static_assert(base::strnlen("\xff\xff\xff", 3) == 3);
    static_assert(base::strnlen("\xff\xff\xff", 4) == 3);
    static_assert(base::strnlen("\xff\xff\xff", 5) == 3);
}

TEST(strnlen, BorderCharsRuntime) {
    const char* volatile const x = "\xff\xff\xff";
    CHECK_EQ(base::strnlen(x, 3), 3);
    CHECK_EQ(base::strnlen(x, 4), 3);
    CHECK_EQ(base::strnlen(x, 5), 3);
}

TEST(strnlen, LongString) {
    constexpr size_t SIZE = 10'000'000;

    char* const x = base::malloc<char[]>(SIZE);
    strhelper::generate_string(x, SIZE);

    CHECK_EQ(base::strnlen(x, SIZE / 2), SIZE / 2);
    CHECK_EQ(base::strnlen(x, SIZE - 1), SIZE - 1);
    CHECK_EQ(base::strnlen(x, SIZE    ), SIZE - 1);
    CHECK_EQ(base::strnlen(x, SIZE + 1), SIZE - 1);
    base::free<char[]>(x, SIZE);
}
