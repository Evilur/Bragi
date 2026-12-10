#include "core/test.h"
#include "rune/string.h"

TEST(strcmp, equal_strings_consteval) {
    static constexpr char a[] = "hello";
    static constexpr char b[] = "hello";

    CHECK_EQ(rune::strcmp(a, b), 0);
    CHECK_EQ(rune::strcmp(a, a), 0);
    CHECK_EQ(rune::strcmp("", ""), 0);
}

TEST(strcmp, equal_strings_runtime) {
    char a[] = "hello";
    char b[] = "hello";
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile empty = "";

    CHECK_EQ(rune::strcmp(pa, pb), 0);
    CHECK_EQ(rune::strcmp(pa, pa), 0);
    CHECK_EQ(rune::strcmp(empty, empty), 0);
}

TEST(strcmp, orders_by_first_difference_consteval) {
    CHECK_LT(rune::strcmp("abc", "bbc"), 0);
    CHECK_LT(rune::strcmp("abc", "acc"), 0);
    CHECK_LT(rune::strcmp("abc", "abd"), 0);
    CHECK_LT(rune::strcmp("az", "ba"), 0);
    CHECK_GT(rune::strcmp("bbc", "abc"), 0);
    CHECK_GT(rune::strcmp("acc", "abc"), 0);
    CHECK_GT(rune::strcmp("abd", "abc"), 0);
    CHECK_GT(rune::strcmp("ba", "az"), 0);
}

TEST(strcmp, orders_by_first_difference_runtime) {
    const char* volatile abc = "abc";
    const char* volatile bbc = "bbc";
    const char* volatile acc = "acc";
    const char* volatile abd = "abd";
    const char* volatile az = "az";
    const char* volatile ba = "ba";

    CHECK_LT(rune::strcmp(abc, bbc), 0);
    CHECK_LT(rune::strcmp(abc, acc), 0);
    CHECK_LT(rune::strcmp(abc, abd), 0);
    CHECK_LT(rune::strcmp(az, ba), 0);
    CHECK_GT(rune::strcmp(bbc, abc), 0);
    CHECK_GT(rune::strcmp(acc, abc), 0);
    CHECK_GT(rune::strcmp(abd, abc), 0);
    CHECK_GT(rune::strcmp(ba, az), 0);
}

TEST(strcmp, shorter_string_is_less_consteval) {
    CHECK_LT(rune::strcmp("abc", "abcd"), 0);
    CHECK_LT(rune::strcmp("", "a"), 0);
    CHECK_GT(rune::strcmp("abcd", "abc"), 0);
    CHECK_GT(rune::strcmp("a", ""), 0);
}

TEST(strcmp, shorter_string_is_less_runtime) {
    const char* volatile abc = "abc";
    const char* volatile abcd = "abcd";
    const char* volatile empty = "";
    const char* volatile a = "a";

    CHECK_LT(rune::strcmp(abc, abcd), 0);
    CHECK_LT(rune::strcmp(empty, a), 0);
    CHECK_GT(rune::strcmp(abcd, abc), 0);
    CHECK_GT(rune::strcmp(a, empty), 0);
}

TEST(strcmp, is_case_sensitive_consteval) {
    CHECK_GT(rune::strcmp("a", "A"), 0);
    CHECK_LT(rune::strcmp("A", "a"), 0);
    CHECK_NE(rune::strcmp("hello", "HELLO"), 0);
}

TEST(strcmp, is_case_sensitive_runtime) {
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";
    const char* volatile hello = "hello";
    const char* volatile HELLO = "HELLO";

    CHECK_GT(rune::strcmp(lower_a, upper_a), 0);
    CHECK_LT(rune::strcmp(upper_a, lower_a), 0);
    CHECK_NE(rune::strcmp(hello, HELLO), 0);
}

TEST(strcmp, compares_chars_as_unsigned_consteval) {
    CHECK_LT(rune::strcmp("\x7F", "\x80"), 0);
    CHECK_GT(rune::strcmp("\xFF", "a"), 0);
}

TEST(strcmp, compares_chars_as_unsigned_runtime) {
    const char* volatile x7f = "\x7F";
    const char* volatile x80 = "\x80";
    const char* volatile xff = "\xFF";
    const char* volatile a = "a";

    CHECK_LT(rune::strcmp(x7f, x80), 0);
    CHECK_GT(rune::strcmp(xff, a), 0);
}

TEST(strcmp, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto compare = [](size_t pos, char c) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'a';
        }
        b[pos] = c;
        return rune::strcmp(a, b);
    };

    CHECK_EQ(compare(0, 'a'), 0);
    CHECK_LT(compare(0, 'b'), 0);
    CHECK_LT(compare(n / 2, 'b'), 0);
    CHECK_LT(compare(n - 1, 'b'), 0);
    CHECK_GT(compare(0, 'A'), 0);
    CHECK_GT(compare(n / 2, 'A'), 0);
    CHECK_GT(compare(n - 1, 'A'), 0);
    CHECK_LT(compare(n, 'a'), 0);
    CHECK_GT(compare(n - 1, '\0'), 0);
}

TEST(strcmp, long_strings_runtime) {
    constexpr size_t n = 1'000'003;
    static char a[n + 2];
    static char b[n + 2];
    for (size_t i = 0; i < n; ++i) {
        a[i] = 'a';
        b[i] = 'a';
    }
    const char* volatile pa = a;
    const char* volatile pb = b;
    const size_t positions[] = {0, n / 2, n - 1};

    CHECK_EQ(rune::strcmp(pa, pb), 0);

    for (size_t pos : positions) {
        b[pos] = 'b';
        CHECK_LT(rune::strcmp(pa, pb), 0);
        b[pos] = 'A';
        CHECK_GT(rune::strcmp(pa, pb), 0);
        b[pos] = 'a';
    }

    b[n] = 'a';
    CHECK_LT(rune::strcmp(pa, pb), 0);
    b[n] = '\0';

    b[n - 1] = '\0';
    CHECK_GT(rune::strcmp(pa, pb), 0);
}
