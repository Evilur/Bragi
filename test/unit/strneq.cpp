#include "core/test.h"
#include "rune/string.h"

TEST(strneq, equal_strings_consteval) {
    static constexpr char a[] = "hello";
    static constexpr char b[] = "hello";

    CHECK(rune::strneq(a, b, 5));
    CHECK(rune::strneq(a, b, 3));
    CHECK(rune::strneq(a, a, 5));
}

TEST(strneq, equal_strings_runtime) {
    char a[] = "hello";
    char b[] = "hello";
    const char* volatile pa = a;
    const char* volatile pb = b;
    volatile size_t length = 5;

    CHECK(rune::strneq(pa, pb, length));
    CHECK(rune::strneq(pa, pa, length));
    length = 3;
    CHECK(rune::strneq(pa, pb, length));
}

TEST(strneq, zero_length_compares_nothing_consteval) {
    CHECK(rune::strneq("abc", "xyz", 0));
    CHECK(rune::strneq("", "abc", 0));
    CHECK(rune::strneq("", "", 0));
}

TEST(strneq, zero_length_compares_nothing_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xyz = "xyz";
    const char* volatile empty = "";
    volatile size_t length = 0;

    CHECK(rune::strneq(abc, xyz, length));
    CHECK(rune::strneq(empty, abc, length));
    CHECK(rune::strneq(empty, empty, length));
}

TEST(strneq, difference_within_length_consteval) {
    CHECK(!rune::strneq("abc", "xbc", 3));
    CHECK(!rune::strneq("abc", "axc", 3));
    CHECK(!rune::strneq("abc", "abx", 3));
    CHECK(!rune::strneq("abc", "xbc", 1));
}

TEST(strneq, difference_within_length_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xbc = "xbc";
    const char* volatile axc = "axc";
    const char* volatile abx = "abx";
    volatile size_t length = 3;

    CHECK(!rune::strneq(abc, xbc, length));
    CHECK(!rune::strneq(abc, axc, length));
    CHECK(!rune::strneq(abc, abx, length));
    length = 1;
    CHECK(!rune::strneq(abc, xbc, length));
}

TEST(strneq, difference_after_length_is_ignored_consteval) {
    CHECK(rune::strneq("abcX", "abcY", 3));
    CHECK(rune::strneq("abc", "abd", 2));
    CHECK(rune::strneq("abc", "abcd", 3));
    CHECK(!rune::strneq("abc", "abd", 3));
    CHECK(!rune::strneq("abcX", "abcY", 4));
    CHECK(!rune::strneq("abc", "abcd", 4));
    CHECK(!rune::strneq("abcd", "abc", 4));
}

TEST(strneq, difference_after_length_is_ignored_runtime) {
    const char* volatile abc = "abc";
    const char* volatile abd = "abd";
    const char* volatile abcd = "abcd";
    const char* volatile abcX = "abcX";
    const char* volatile abcY = "abcY";
    volatile size_t length = 3;

    CHECK(rune::strneq(abcX, abcY, length));
    CHECK(rune::strneq(abc, abcd, length));
    CHECK(!rune::strneq(abc, abd, length));
    length = 2;
    CHECK(rune::strneq(abc, abd, length));
    length = 4;
    CHECK(!rune::strneq(abcX, abcY, length));
    CHECK(!rune::strneq(abc, abcd, length));
    CHECK(!rune::strneq(abcd, abc, length));
}

TEST(strneq, length_greater_than_strings_consteval) {
    CHECK(rune::strneq("abc", "abc", 100));
    CHECK(!rune::strneq("abc", "abcd", 100));
    CHECK(!rune::strneq("abcd", "abc", 100));
    CHECK(rune::strneq("abc", "abc", ~size_t{0}));
    CHECK(!rune::strneq("abc", "abd", ~size_t{0}));
}

TEST(strneq, length_greater_than_strings_runtime) {
    char a[] = "abc";
    char b[] = "abc";
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile abcd = "abcd";
    const char* volatile abd = "abd";
    volatile size_t length = 100;

    CHECK(rune::strneq(pa, pb, length));
    CHECK(!rune::strneq(pa, abcd, length));
    CHECK(!rune::strneq(abcd, pa, length));
    length = ~size_t{0};
    CHECK(rune::strneq(pa, pb, length));
    CHECK(!rune::strneq(pa, abd, length));
}

TEST(strneq, stops_at_terminator_consteval) {
    CHECK(rune::strneq("abc\0X", "abc\0Y", 5));
    CHECK(rune::strneq("\0abc", "\0xyz", 4));
}

TEST(strneq, stops_at_terminator_runtime) {
    const char* volatile abc_nul_x = "abc\0X";
    const char* volatile abc_nul_y = "abc\0Y";
    const char* volatile nul_abc = "\0abc";
    const char* volatile nul_xyz = "\0xyz";
    volatile size_t length = 5;

    CHECK(rune::strneq(abc_nul_x, abc_nul_y, length));
    length = 4;
    CHECK(rune::strneq(nul_abc, nul_xyz, length));
}

TEST(strneq, does_not_read_past_length_consteval) {
    static constexpr char a[3] = {'a', 'b', 'c'};
    static constexpr char b[3] = {'a', 'b', 'c'};
    static constexpr char c[3] = {'a', 'b', 'd'};

    CHECK(rune::strneq(a, b, 3));
    CHECK(!rune::strneq(a, c, 3));
    CHECK(rune::strneq(a, c, 2));
}

TEST(strneq, does_not_read_past_length_runtime) {
    char a[3] = {'a', 'b', 'c'};
    char b[3] = {'a', 'b', 'c'};
    char c[3] = {'a', 'b', 'd'};
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile pc = c;
    volatile size_t length = 3;

    CHECK(rune::strneq(pa, pb, length));
    CHECK(!rune::strneq(pa, pc, length));
    length = 2;
    CHECK(rune::strneq(pa, pc, length));
}

TEST(strneq, is_case_sensitive_consteval) {
    CHECK(!rune::strneq("a", "A", 1));
    CHECK(!rune::strneq("hello", "HELLO", 5));
}

TEST(strneq, is_case_sensitive_runtime) {
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";
    const char* volatile hello = "hello";
    const char* volatile HELLO = "HELLO";
    volatile size_t length = 1;

    CHECK(!rune::strneq(lower_a, upper_a, length));
    length = 5;
    CHECK(!rune::strneq(hello, HELLO, length));
}

TEST(strneq, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto equal = [](size_t pos, char c, size_t length) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'a';
        }
        b[pos] = c;
        return rune::strneq(a, b, length);
    };

    CHECK(equal(0, 'a', n));
    CHECK(equal(0, 'a', ~size_t{0}));
    CHECK(!equal(0, 'b', n));
    CHECK(!equal(n / 2, 'b', n));
    CHECK(!equal(n - 1, 'b', n));
    CHECK(equal(0, 'b', 0));
    CHECK(equal(n / 2, 'b', n / 2));
    CHECK(equal(n - 1, 'b', n - 1));
    CHECK(equal(n, 'a', n));
    CHECK(!equal(n, 'a', n + 1));
    CHECK(!equal(n - 1, '\0', n));
}

TEST(strneq, long_strings_runtime) {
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

    CHECK(rune::strneq(pa, pb, length));
    length = ~size_t{0};
    CHECK(rune::strneq(pa, pb, length));

    for (size_t pos : positions) {
        length = n;
        b[pos] = 'b';
        CHECK(!rune::strneq(pa, pb, length));
        length = pos;
        CHECK(rune::strneq(pa, pb, length));
        b[pos] = 'a';
    }

    b[n] = 'a';
    length = n;
    CHECK(rune::strneq(pa, pb, length));
    length = n + 1;
    CHECK(!rune::strneq(pa, pb, length));
    b[n] = '\0';

    b[n - 1] = '\0';
    length = n;
    CHECK(!rune::strneq(pa, pb, length));
}
