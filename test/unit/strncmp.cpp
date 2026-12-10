#include "core/test.h"
#include "rune/string.h"

TEST(strncmp, equal_strings_consteval) {
    static constexpr char a[] = "hello";
    static constexpr char b[] = "hello";

    CHECK_EQ(rune::strncmp(a, b, 5), 0);
    CHECK_EQ(rune::strncmp(a, b, 3), 0);
    CHECK_EQ(rune::strncmp(a, a, 5), 0);
}

TEST(strncmp, equal_strings_runtime) {
    char a[] = "hello";
    char b[] = "hello";
    const char* volatile pa = a;
    const char* volatile pb = b;
    volatile size_t length = 5;

    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    CHECK_EQ(rune::strncmp(pa, pa, length), 0);
    length = 3;
    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
}

TEST(strncmp, zero_length_compares_nothing_consteval) {
    CHECK_EQ(rune::strncmp("abc", "xyz", 0), 0);
    CHECK_EQ(rune::strncmp("", "abc", 0), 0);
    CHECK_EQ(rune::strncmp("", "", 0), 0);
}

TEST(strncmp, zero_length_compares_nothing_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xyz = "xyz";
    const char* volatile empty = "";
    volatile size_t length = 0;

    CHECK_EQ(rune::strncmp(abc, xyz, length), 0);
    CHECK_EQ(rune::strncmp(empty, abc, length), 0);
    CHECK_EQ(rune::strncmp(empty, empty, length), 0);
}

TEST(strncmp, orders_by_first_difference_consteval) {
    CHECK_LT(rune::strncmp("abc", "abd", 3), 0);
    CHECK_LT(rune::strncmp("abc", "bbc", 3), 0);
    CHECK_LT(rune::strncmp("abc", "acc", 3), 0);
    CHECK_LT(rune::strncmp("az", "ba", 2), 0);
    CHECK_GT(rune::strncmp("abd", "abc", 3), 0);
    CHECK_GT(rune::strncmp("bbc", "abc", 3), 0);
    CHECK_GT(rune::strncmp("acc", "abc", 3), 0);
    CHECK_GT(rune::strncmp("ba", "az", 2), 0);
}

TEST(strncmp, orders_by_first_difference_runtime) {
    const char* volatile abc = "abc";
    const char* volatile abd = "abd";
    const char* volatile bbc = "bbc";
    const char* volatile acc = "acc";
    const char* volatile az = "az";
    const char* volatile ba = "ba";
    volatile size_t length = 3;

    CHECK_LT(rune::strncmp(abc, abd, length), 0);
    CHECK_LT(rune::strncmp(abc, bbc, length), 0);
    CHECK_LT(rune::strncmp(abc, acc, length), 0);
    CHECK_GT(rune::strncmp(abd, abc, length), 0);
    CHECK_GT(rune::strncmp(bbc, abc, length), 0);
    CHECK_GT(rune::strncmp(acc, abc, length), 0);
    length = 2;
    CHECK_LT(rune::strncmp(az, ba, length), 0);
    CHECK_GT(rune::strncmp(ba, az, length), 0);
}

TEST(strncmp, difference_after_length_is_ignored_consteval) {
    CHECK_EQ(rune::strncmp("abcX", "abcY", 3), 0);
    CHECK_EQ(rune::strncmp("abc", "abd", 2), 0);
    CHECK_EQ(rune::strncmp("abc", "abcd", 3), 0);
    CHECK_LT(rune::strncmp("abc", "abd", 3), 0);
    CHECK_LT(rune::strncmp("abcX", "abcY", 4), 0);
    CHECK_GT(rune::strncmp("abcY", "abcX", 4), 0);
    CHECK_LT(rune::strncmp("abc", "abcd", 4), 0);
}

TEST(strncmp, difference_after_length_is_ignored_runtime) {
    const char* volatile abc = "abc";
    const char* volatile abd = "abd";
    const char* volatile abcd = "abcd";
    const char* volatile abcX = "abcX";
    const char* volatile abcY = "abcY";
    volatile size_t length = 3;

    CHECK_EQ(rune::strncmp(abcX, abcY, length), 0);
    CHECK_EQ(rune::strncmp(abc, abcd, length), 0);
    CHECK_LT(rune::strncmp(abc, abd, length), 0);
    length = 2;
    CHECK_EQ(rune::strncmp(abc, abd, length), 0);
    length = 4;
    CHECK_LT(rune::strncmp(abcX, abcY, length), 0);
    CHECK_GT(rune::strncmp(abcY, abcX, length), 0);
    CHECK_LT(rune::strncmp(abc, abcd, length), 0);
}

TEST(strncmp, length_greater_than_strings_consteval) {
    CHECK_EQ(rune::strncmp("abc", "abc", 100), 0);
    CHECK_LT(rune::strncmp("abc", "abcd", 100), 0);
    CHECK_GT(rune::strncmp("abcd", "abc", 100), 0);
    CHECK_EQ(rune::strncmp("abc", "abc", ~size_t{0}), 0);
    CHECK_LT(rune::strncmp("abc", "abd", ~size_t{0}), 0);
}

TEST(strncmp, length_greater_than_strings_runtime) {
    char a[] = "abc";
    char b[] = "abc";
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile abcd = "abcd";
    const char* volatile abd = "abd";
    volatile size_t length = 100;

    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    CHECK_LT(rune::strncmp(pa, abcd, length), 0);
    CHECK_GT(rune::strncmp(abcd, pa, length), 0);
    length = ~size_t{0};
    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    CHECK_LT(rune::strncmp(pa, abd, length), 0);
}

TEST(strncmp, stops_at_terminator_consteval) {
    CHECK_EQ(rune::strncmp("abc\0X", "abc\0Y", 5), 0);
    CHECK_EQ(rune::strncmp("\0abc", "\0xyz", 4), 0);
}

TEST(strncmp, stops_at_terminator_runtime) {
    const char* volatile abc_nul_x = "abc\0X";
    const char* volatile abc_nul_y = "abc\0Y";
    const char* volatile nul_abc = "\0abc";
    const char* volatile nul_xyz = "\0xyz";
    volatile size_t length = 5;

    CHECK_EQ(rune::strncmp(abc_nul_x, abc_nul_y, length), 0);
    length = 4;
    CHECK_EQ(rune::strncmp(nul_abc, nul_xyz, length), 0);
}

TEST(strncmp, does_not_read_past_length_consteval) {
    static constexpr char a[3] = {'a', 'b', 'c'};
    static constexpr char b[3] = {'a', 'b', 'c'};
    static constexpr char c[3] = {'a', 'b', 'd'};

    CHECK_EQ(rune::strncmp(a, b, 3), 0);
    CHECK_LT(rune::strncmp(a, c, 3), 0);
    CHECK_GT(rune::strncmp(c, a, 3), 0);
}

TEST(strncmp, does_not_read_past_length_runtime) {
    char a[3] = {'a', 'b', 'c'};
    char b[3] = {'a', 'b', 'c'};
    char c[3] = {'a', 'b', 'd'};
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile pc = c;
    volatile size_t length = 3;

    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    CHECK_LT(rune::strncmp(pa, pc, length), 0);
    CHECK_GT(rune::strncmp(pc, pa, length), 0);
}

TEST(strncmp, is_case_sensitive_consteval) {
    CHECK_GT(rune::strncmp("a", "A", 1), 0);
    CHECK_LT(rune::strncmp("A", "a", 1), 0);
    CHECK_NE(rune::strncmp("hello", "HELLO", 5), 0);
}

TEST(strncmp, is_case_sensitive_runtime) {
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";
    const char* volatile hello = "hello";
    const char* volatile HELLO = "HELLO";
    volatile size_t length = 1;

    CHECK_GT(rune::strncmp(lower_a, upper_a, length), 0);
    CHECK_LT(rune::strncmp(upper_a, lower_a, length), 0);
    length = 5;
    CHECK_NE(rune::strncmp(hello, HELLO, length), 0);
}

TEST(strncmp, compares_chars_as_unsigned_consteval) {
    CHECK_LT(rune::strncmp("\x7F", "\x80", 1), 0);
    CHECK_GT(rune::strncmp("\xFF", "a", 1), 0);
}

TEST(strncmp, compares_chars_as_unsigned_runtime) {
    const char* volatile x7f = "\x7F";
    const char* volatile x80 = "\x80";
    const char* volatile xff = "\xFF";
    const char* volatile a = "a";
    volatile size_t length = 1;

    CHECK_LT(rune::strncmp(x7f, x80, length), 0);
    CHECK_GT(rune::strncmp(xff, a, length), 0);
}

TEST(strncmp, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto compare = [](size_t pos, char c, size_t length) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'a';
        }
        b[pos] = c;
        return rune::strncmp(a, b, length);
    };

    CHECK_EQ(compare(0, 'a', n), 0);
    CHECK_EQ(compare(0, 'a', ~size_t{0}), 0);
    CHECK_LT(compare(0, 'b', n), 0);
    CHECK_LT(compare(n / 2, 'b', n), 0);
    CHECK_LT(compare(n - 1, 'b', n), 0);
    CHECK_GT(compare(0, 'A', n), 0);
    CHECK_GT(compare(n / 2, 'A', n), 0);
    CHECK_GT(compare(n - 1, 'A', n), 0);
    CHECK_EQ(compare(0, 'b', 0), 0);
    CHECK_EQ(compare(n / 2, 'b', n / 2), 0);
    CHECK_EQ(compare(n - 1, 'b', n - 1), 0);
    CHECK_EQ(compare(n, 'a', n), 0);
    CHECK_LT(compare(n, 'a', n + 1), 0);
    CHECK_GT(compare(n - 1, '\0', n), 0);
}

TEST(strncmp, long_strings_runtime) {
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
    volatile size_t length = n;

    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    length = ~size_t{0};
    CHECK_EQ(rune::strncmp(pa, pb, length), 0);

    for (size_t pos : positions) {
        length = n;
        b[pos] = 'b';
        CHECK_LT(rune::strncmp(pa, pb, length), 0);
        b[pos] = 'A';
        CHECK_GT(rune::strncmp(pa, pb, length), 0);
        length = pos;
        CHECK_EQ(rune::strncmp(pa, pb, length), 0);
        b[pos] = 'a';
    }

    b[n] = 'a';
    length = n;
    CHECK_EQ(rune::strncmp(pa, pb, length), 0);
    length = n + 1;
    CHECK_LT(rune::strncmp(pa, pb, length), 0);
    b[n] = '\0';

    b[n - 1] = '\0';
    length = n;
    CHECK_GT(rune::strncmp(pa, pb, length), 0);
}
