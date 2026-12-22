#include "base/new.h"
#include "base/string.h"
#include "core/test.h"
#include "unit/helper.h"

static auto* volatile runtime_strcmp = &base::strcmp;

TEST(strcmp, EmptyStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_strcmp(X1, X2), 0);
}

TEST(strcmp, EmptyAndNotEmptyShortStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "a";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_LT(runtime_strcmp(X1, X2), 0);
    REQUIRE_GT(runtime_strcmp(X2, X1), 0);
}

TEST(strcmp, EmptyAndNotEmptyRegularStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "abc";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_LT(runtime_strcmp(X1, X2), 0);
    REQUIRE_GT(runtime_strcmp(X2, X1), 0);
}

TEST(strcmp, EmptyAndNotEmptyLongStrings) {
    constexpr const char X1[] = "";
    constexpr const char X2[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) < 0);
    static_assert(base::strcmp(X2, X1) > 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_LT(runtime_strcmp(X1, X2), 0);
    REQUIRE_GT(runtime_strcmp(X2, X1), 0);
}

TEST(strcmp, EqualShortStrings) {
    constexpr const char X1[] = "a";
    constexpr const char X2[] = "a";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_strcmp(X1, X2), 0);
}

TEST(strcmp, EqualReqularStrings) {
    constexpr const char X1[] = "abc";
    constexpr const char X2[] = "abc";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_strcmp(X1, X2), 0);
}

TEST(strcmp, EqualLongStrings) {
    constexpr const char X1[] = "abcdefghijklmnopqrstuvwxyz";
    constexpr const char X2[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(+X1 != +X2);
    static_assert(base::strcmp(X1, X2) == 0);

    REQUIRE_NE(+X1, +X2);
    REQUIRE_EQ(runtime_strcmp(X1, X2), 0);
}

TEST(strcmp, EqualStringPointer) {
    constexpr const char X[] = "abcdefghijklmnopqrstuvwxyz";

    static_assert(base::strcmp(X, X) == 0);
    REQUIRE_EQ(runtime_strcmp(X, X), 0);
}

TEST(strcmp, DifferentShortStrings) {
    static_assert(base::strcmp("a", "z") < 0);
    static_assert(base::strcmp("z", "a") > 0);

    static_assert(base::strcmp("A", "a") < 0);
    static_assert(base::strcmp("a", "A") > 0);

    static_assert(base::strcmp("0", "9") < 0);
    static_assert(base::strcmp("9", "0") > 0);

    CHECK_LT(runtime_strcmp("a", "z"), 0);
    CHECK_GT(runtime_strcmp("z", "a"), 0);

    CHECK_LT(runtime_strcmp("A", "a"), 0);
    CHECK_GT(runtime_strcmp("a", "A"), 0);

    CHECK_LT(runtime_strcmp("0", "9"), 0);
    CHECK_GT(runtime_strcmp("9", "0"), 0);
}

TEST(strcmp, DifferentRegularStrings) {
    static_assert(base::strcmp("abc", "bbc") < 0);
    static_assert(base::strcmp("bbc", "abc") > 0);

    static_assert(base::strcmp("abc", "acc") < 0);
    static_assert(base::strcmp("acc", "abc") > 0);

    static_assert(base::strcmp("abc", "abd") < 0);
    static_assert(base::strcmp("abd", "abc") > 0);

    CHECK_LT(runtime_strcmp("abc", "bbc"), 0);
    CHECK_GT(runtime_strcmp("bbc", "abc"), 0);

    CHECK_LT(runtime_strcmp("abc", "acc"), 0);
    CHECK_GT(runtime_strcmp("acc", "abc"), 0);

    CHECK_LT(runtime_strcmp("abc", "abd"), 0);
    CHECK_GT(runtime_strcmp("abd", "abc"), 0);
}

TEST(strcmp, DifferentLongStrings) {
    static_assert(base::strcmp("abcdefghijklmnopqrstuvwxyz",
                               "bbcdefghijklmnopqrstuvwxyz") < 0);
    static_assert(base::strcmp("bbcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxyz") > 0);

    static_assert(base::strcmp("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklnnopqrstuvwxyz") < 0);
    static_assert(base::strcmp("abcdefghijklnnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxyz") > 0);

    static_assert(base::strcmp("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklmnopqrstuvwxy{") < 0);
    static_assert(base::strcmp("abcdefghijklmnopqrstuvwxy{",
                               "abcdefghijklmnopqrstuvwxyz") > 0);

    CHECK_LT(runtime_strcmp("abcdefghijklmnopqrstuvwxyz",
                            "bbcdefghijklmnopqrstuvwxyz"), 0);
    CHECK_GT(runtime_strcmp("bbcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxyz"), 0);

    CHECK_LT(runtime_strcmp("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklnnopqrstuvwxyz"), 0);
    CHECK_GT(runtime_strcmp("abcdefghijklnnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxyz"), 0);

    CHECK_LT(runtime_strcmp("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklmnopqrstuvwxy{"), 0);
    CHECK_GT(runtime_strcmp("abcdefghijklmnopqrstuvwxy{",
                            "abcdefghijklmnopqrstuvwxyz"), 0);
}

TEST(strcmp, DifferentLengthStrings) {
    static_assert(base::strcmp("", "a") < 0);
    static_assert(base::strcmp("a", "") > 0);

    static_assert(base::strcmp("abc", "abcd") < 0);
    static_assert(base::strcmp("abcd", "abc") > 0);

    static_assert(base::strcmp("abcdefghijklm",
                               "abcdefghijklmnopqrstuvwxyz") < 0);

    static_assert(base::strcmp("abcdefghijklmnopqrstuvwxyz",
                               "abcdefghijklm") > 0);

    CHECK_LT(runtime_strcmp("", "a"), 0);
    CHECK_GT(runtime_strcmp("a", ""), 0);

    CHECK_LT(runtime_strcmp("abc", "abcd"), 0);
    CHECK_GT(runtime_strcmp("abcd", "abc"), 0);

    CHECK_LT(runtime_strcmp("abcdefghijklm",
                            "abcdefghijklmnopqrstuvwxyz"), 0);
    CHECK_GT(runtime_strcmp("abcdefghijklmnopqrstuvwxyz",
                            "abcdefghijklm"), 0);
}

TEST(strcmp, NotDefaultCharsInStrings) {
    constexpr const char ZERO1[]   = "\x00";
    constexpr const char ZERO2[]   = "\x00";
    constexpr const char MIDDLE1[] = "\x80";
    constexpr const char MIDDLE2[] = "\x80";
    constexpr const char END1[]    = "\xff";
    constexpr const char END2[]    = "\xff";

    static_assert(base::strcmp("\x7f", "\x80") < 0);
    static_assert(base::strcmp("\x80", "\x7f") > 0);

    static_assert(base::strcmp("\x80", "\xff") < 0);
    static_assert(base::strcmp("\xff", "\x80") > 0);

    static_assert(base::strcmp("\x00", "\xff") < 0);
    static_assert(base::strcmp("\xff", "\x00") > 0);

    static_assert(+ZERO1 != +ZERO2);
    static_assert(base::strcmp(ZERO1, ZERO2) == 0);

    static_assert(+MIDDLE1 != +MIDDLE2);
    static_assert(base::strcmp(MIDDLE1, MIDDLE2) == 0);

    static_assert(+END1 != +END2);
    static_assert(base::strcmp(END1, END2) == 0);

    CHECK_LT(runtime_strcmp("\x7f", "\x80"), 0);
    CHECK_GT(runtime_strcmp("\x80", "\x7f"), 0);

    CHECK_LT(runtime_strcmp("\x80", "\xff"), 0);
    CHECK_GT(runtime_strcmp("\xff", "\x80"), 0);

    CHECK_LT(runtime_strcmp("\x00", "\xff"), 0);
    CHECK_GT(runtime_strcmp("\xff", "\x00"), 0);

    REQUIRE_NE(+ZERO1, +ZERO2);
    CHECK_EQ(runtime_strcmp(ZERO1, ZERO2), 0);

    REQUIRE_NE(+MIDDLE1, +MIDDLE2);
    CHECK_EQ(runtime_strcmp(MIDDLE1, MIDDLE2), 0);

    REQUIRE_NE(+END1, +END2);
    CHECK_EQ(runtime_strcmp(END1, END2), 0);
}

TEST(strcmp, OverlappingEqualStrings) {
    constexpr const char X[] = "abc\0abc";

    static_assert(base::strcmp(X, X + 4) == 0);

    CHECK_EQ(runtime_strcmp(X, X + 4), 0);
}

TEST(strcmp, NullterminatorsInsideStrings) {
    static_assert(base::strcmp("\0abc", "\0xyz") == 0);
    static_assert(base::strcmp("a\0abc", "a\0xyz") == 0);

    static_assert(base::strcmp("a\0abc", "b\0abc") < 0);
    static_assert(base::strcmp("b\0abc", "a\0abc") > 0);

    static_assert(base::strcmp("a\0abc", "b\0abc") < 0);
    static_assert(base::strcmp("b\0abc", "a\0abc") > 0);

    static_assert(base::strcmp("a\0abc", "ab\0abc") < 0);
    static_assert(base::strcmp("ab\0abc", "a\0abc") > 0);

    CHECK_EQ(runtime_strcmp("\0abc", "\0xyz"), 0);
    CHECK_EQ(runtime_strcmp("a\0abc", "a\0xyz"), 0);

    CHECK_LT(runtime_strcmp("a\0abc", "b\0abc"), 0);
    CHECK_GT(runtime_strcmp("b\0abc", "a\0abc"), 0);

    CHECK_LT(runtime_strcmp("a\0abc", "b\0abc"), 0);
    CHECK_GT(runtime_strcmp("b\0abc", "a\0abc"), 0);

    CHECK_LT(runtime_strcmp("a\0abc", "ab\0abc"), 0);
    CHECK_GT(runtime_strcmp("ab\0abc", "a\0abc"), 0);
}

TEST(strcmp, VeryLongStrings) {
    constexpr size_t SIZE = 1'000'000;

    char* x1 = base::malloc<char[]>(SIZE);
    char* x2 = base::malloc<char[]>(SIZE);

    helper::generate_string(x1, SIZE);
    helper::generate_string(x2, SIZE);

    CHECK_EQ(runtime_strcmp(x1, x2), 0);

    base::free<char[]>(x1, SIZE);
    base::free<char[]>(x2, SIZE);
}
