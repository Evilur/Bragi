#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/helper.h"

static auto* volatile runtime_streq = &base::streq;

TEST(streq, EmptyStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "";

    static_assert(+X1 != +X2);
    static_assert(base::streq(X1, X2));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_streq(X1, X2), true);
}

TEST(streq, EmptyAndNotEmptyShortStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "a";

    static_assert(+X1 != +X2);
    static_assert(!base::streq(X1, X2));
    static_assert(!base::streq(X2, X1));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_NE(runtime_streq(X1, X2), true);
    REQUIRE_NE(runtime_streq(X2, X1), true);
}

TEST(streq, EmptyAndNotEmptyRegularStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "abc";

    static_assert(+X1 != +X2);
    static_assert(!base::streq(X1, X2));
    static_assert(!base::streq(X2, X1));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_NE(runtime_streq(X1, X2), true);
    REQUIRE_NE(runtime_streq(X2, X1), true);
}

TEST(streq, EmptyAndNotEmptyLongStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(+X1 != +X2);
    static_assert(!base::streq(X1, X2));
    static_assert(!base::streq(X2, X1));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_NE(runtime_streq(X1, X2), true);
    REQUIRE_NE(runtime_streq(X2, X1), true);
}

TEST(streq, EqualShortStrings) {
    constexpr const char X1[] = "a";
    constexpr const char X2[] = "a";

    static_assert(+X1 != +X2);
    static_assert(base::streq(X1, X2));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_streq(X1, X2), true);
}

TEST(streq, EqualReqularStrings) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abc";

    static_assert(+X1 != +X2);
    static_assert(base::streq(X1, X2));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_streq(X1, X2), true);
}

TEST(streq, EqualLongStrings) {
    constexpr const char X1[] = "abcdefghijklmnopqrstuvwxyz";
    constexpr const char X2[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(+X1 != +X2);
    static_assert(base::streq(X1, X2));

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_streq(X1, X2), true);
}

TEST(streq, EqualStringPointer) {
    constexpr const char X[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(base::streq(X, X));
    REQUIRE_EQ(runtime_streq(X, X), true);
}

TEST(streq, DifferentShortStrings) {
    static_assert(!base::streq("a", "z"));
    static_assert(!base::streq("z", "a"));

    static_assert(!base::streq("A", "a"));
    static_assert(!base::streq("a", "A"));

    static_assert(!base::streq("0", "9"));
    static_assert(!base::streq("9", "0"));

    CHECK_NE(runtime_streq("a", "z"), true);
    CHECK_NE(runtime_streq("z", "a"), true);

    CHECK_NE(runtime_streq("A", "a"), true);
    CHECK_NE(runtime_streq("a", "A"), true);

    CHECK_NE(runtime_streq("0", "9"), true);
    CHECK_NE(runtime_streq("9", "0"), true);
}

TEST(streq, DifferentRegularStrings) {
    static_assert(!base::streq("abc", "bbc"));
    static_assert(!base::streq("bbc", "abc"));

    static_assert(!base::streq("abc", "acc"));
    static_assert(!base::streq("acc", "abc"));

    static_assert(!base::streq("abc", "abd"));
    static_assert(!base::streq("abd", "abc"));

    CHECK_NE(runtime_streq("abc", "bbc"), true);
    CHECK_NE(runtime_streq("bbc", "abc"), true);

    CHECK_NE(runtime_streq("abc", "acc"), true);
    CHECK_NE(runtime_streq("acc", "abc"), true);

    CHECK_NE(runtime_streq("abc", "abd"), true);
    CHECK_NE(runtime_streq("abd", "abc"), true);
}

TEST(streq, DifferentLongStrings) {
    static_assert(!base::streq("abcdefghijklmnopqrstuvwxyz",
                               "bbcdefghijklmnopqrstuvwxyz"));
    static_assert(!base::streq("bbcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxyz"));

    static_assert(!base::streq("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklnnopqrstuvwxyz"));
    static_assert(!base::streq("abcdefghijklnnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxyz"));

    static_assert(!base::streq("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxy{"));
    static_assert(!base::streq("abcdefghijklmnopqrstuvwxy{",
                               "abcdefghijklmnopqrstuvwxyz"));

    CHECK_NE(runtime_streq("abcdefghijklmnopqrstuvwxyz",
                            "bbcdefghijklmnopqrstuvwxyz"), true);
    CHECK_NE(runtime_streq("bbcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxyz"), true);

    CHECK_NE(runtime_streq("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklnnopqrstuvwxyz"), true);
    CHECK_NE(runtime_streq("abcdefghijklnnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxyz"), true);

    CHECK_NE(runtime_streq("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxy{"), true);
    CHECK_NE(runtime_streq("abcdefghijklmnopqrstuvwxy{",
                            "abcdefghijklmnopqrstuvwxyz"), true);
}

TEST(streq, DifferentLengthStrings) {
    static_assert(!base::streq("", "a"));
    static_assert(!base::streq("a", ""));

    static_assert(!base::streq("abc", "abcd"));
    static_assert(!base::streq("abcd", "abc"));

    static_assert(!base::streq("abcdefghijklm",
                               "abcdefghijklmnopqrstuvwxyz"));

    static_assert(!base::streq("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklm"));

    CHECK_NE(runtime_streq("", "a"), true);
    CHECK_NE(runtime_streq("a", ""), true);

    CHECK_NE(runtime_streq("abc", "abcd"), true);
    CHECK_NE(runtime_streq("abcd", "abc"), true);

    CHECK_NE(runtime_streq("abcdefghijklm",
                            "abcdefghijklmnopqrstuvwxyz"), true);
    CHECK_NE(runtime_streq("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklm"), true);
}

TEST(streq, NotDefaultCharsInStrings) {
    constexpr const char ZERO1[]   = "\x00";
    constexpr const char ZERO2[]   = "\x00";
    constexpr const char MIDDLE1[] = "\x80";
    constexpr const char MIDDLE2[] = "\x80";
    constexpr const char END1[]    = "\xff";
    constexpr const char END2[]    = "\xff";

    static_assert(!base::streq("\x7f", "\x80"));
    static_assert(!base::streq("\x80", "\x7f"));

    static_assert(!base::streq("\x80", "\xff"));
    static_assert(!base::streq("\xff", "\x80"));

    static_assert(!base::streq("\x00", "\xff"));
    static_assert(!base::streq("\xff", "\x00"));

    static_assert(+ZERO1 != +ZERO2);
    static_assert(base::streq(ZERO1, ZERO2));

    static_assert(+MIDDLE1 != +MIDDLE2);
    static_assert(base::streq(MIDDLE1, MIDDLE2));

    static_assert(+END1 != +END2);
    static_assert(base::streq(END1, END2));

    CHECK_NE(runtime_streq("\x7f", "\x80"), true);
    CHECK_NE(runtime_streq("\x80", "\x7f"), true);

    CHECK_NE(runtime_streq("\x80", "\xff"), true);
    CHECK_NE(runtime_streq("\xff", "\x80"), true);

    CHECK_NE(runtime_streq("\x00", "\xff"), true);
    CHECK_NE(runtime_streq("\xff", "\x00"), true);

    REQUIRE_NE(+ZERO1, +ZERO2);
    CHECK_EQ(runtime_streq(ZERO1, ZERO2), true);

    REQUIRE_NE(+MIDDLE1, +MIDDLE2);
    CHECK_EQ(runtime_streq(MIDDLE1, MIDDLE2), true);

    REQUIRE_NE(+END1, +END2);
    CHECK_EQ(runtime_streq(END1, END2), true);
}

TEST(streq, OverlappingEqualStrings) {
    constexpr const char X[] = "abc\0abc";

    static_assert(base::streq(X, X + 4));

    CHECK_EQ(runtime_streq(X, X + 4), true);
}

TEST(streq, NullterminatorsInsideStrings) {
    static_assert(base::streq("\0abc", "\0xyz"));
    static_assert(base::streq("a\0abc", "a\0xyz"));

    static_assert(!base::streq("a\0abc", "b\0abc"));
    static_assert(!base::streq("b\0abc", "a\0abc"));

    static_assert(!base::streq("a\0abc", "b\0abc"));
    static_assert(!base::streq("b\0abc", "a\0abc"));

    static_assert(!base::streq("a\0abc", "ab\0abc"));
    static_assert(!base::streq("ab\0abc", "a\0abc"));

    CHECK_EQ(runtime_streq("\0abc", "\0xyz"), true);
    CHECK_EQ(runtime_streq("a\0abc", "a\0xyz"), true);

    CHECK_NE(runtime_streq("a\0abc", "b\0abc"), true);
    CHECK_NE(runtime_streq("b\0abc", "a\0abc"), true);

    CHECK_NE(runtime_streq("a\0abc", "b\0abc"), true);
    CHECK_NE(runtime_streq("b\0abc", "a\0abc"), true);

    CHECK_NE(runtime_streq("a\0abc", "ab\0abc"), true);
    CHECK_NE(runtime_streq("ab\0abc", "a\0abc"), true);
}

TEST(streq, VeryLongStrings) {
    constexpr size_t SIZE = 1'000'000;

    char* x1 = base::malloc<char[]>(SIZE);
    char* x2 = base::malloc<char[]>(SIZE);

    helper::generate_string(x1, SIZE);
    helper::generate_string(x2, SIZE);

    CHECK_EQ(runtime_streq(x1, x2), true);

    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}
