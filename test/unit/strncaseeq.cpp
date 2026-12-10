#include "core/test.h"
#include "rune/string.h"

TEST(strncaseeq, equal_ignoring_case_consteval) {
    static constexpr char lower[] = "hello world";
    static constexpr char upper[] = "HELLO WORLD";
    static constexpr char mixed[] = "HeLlO wOrLd";
    static constexpr char same[] = "hello world";

    CHECK(rune::strncaseeq(lower, upper, 11));
    CHECK(rune::strncaseeq(upper, lower, 11));
    CHECK(rune::strncaseeq(lower, mixed, 11));
    CHECK(rune::strncaseeq(lower, same, 11));
    CHECK(rune::strncaseeq(lower, lower, 11));
    CHECK(rune::strncaseeq(mixed, upper, 5));
}

TEST(strncaseeq, equal_ignoring_case_runtime) {
    char lower[] = "hello world";
    char upper[] = "HELLO WORLD";
    char mixed[] = "HeLlO wOrLd";
    char same[] = "hello world";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile pmixed = mixed;
    const char* volatile psame = same;
    volatile size_t length = 11;

    CHECK(rune::strncaseeq(plower, pupper, length));
    CHECK(rune::strncaseeq(pupper, plower, length));
    CHECK(rune::strncaseeq(plower, pmixed, length));
    CHECK(rune::strncaseeq(plower, psame, length));
    CHECK(rune::strncaseeq(plower, plower, length));
    length = 5;
    CHECK(rune::strncaseeq(pmixed, pupper, length));
}

TEST(strncaseeq, all_letters_consteval) {
    static constexpr char lower[] = "abcdefghijklmnopqrstuvwxyz";
    static constexpr char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK(rune::strncaseeq(lower, upper, 26));
    CHECK(rune::strncaseeq(upper, lower, 26));
}

TEST(strncaseeq, all_letters_runtime) {
    const char* volatile lower = "abcdefghijklmnopqrstuvwxyz";
    const char* volatile upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    volatile size_t length = 26;

    CHECK(rune::strncaseeq(lower, upper, length));
    CHECK(rune::strncaseeq(upper, lower, length));
}

TEST(strncaseeq, zero_length_compares_nothing_consteval) {
    CHECK(rune::strncaseeq("abc", "xyz", 0));
    CHECK(rune::strncaseeq("", "abc", 0));
    CHECK(rune::strncaseeq("", "", 0));
}

TEST(strncaseeq, zero_length_compares_nothing_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xyz = "xyz";
    const char* volatile empty = "";
    volatile size_t length = 0;

    CHECK(rune::strncaseeq(abc, xyz, length));
    CHECK(rune::strncaseeq(empty, abc, length));
    CHECK(rune::strncaseeq(empty, empty, length));
}

TEST(strncaseeq, difference_within_length_consteval) {
    CHECK(!rune::strncaseeq("abc", "XBC", 3));
    CHECK(!rune::strncaseeq("ABC", "axc", 3));
    CHECK(!rune::strncaseeq("abc", "ABX", 3));
    CHECK(!rune::strncaseeq("abc", "XBC", 1));
    CHECK(!rune::strncaseeq("a", "B", 1));
}

TEST(strncaseeq, difference_within_length_runtime) {
    const char* volatile abc = "abc";
    const char* volatile XBC = "XBC";
    const char* volatile ABC = "ABC";
    const char* volatile axc = "axc";
    const char* volatile ABX = "ABX";
    const char* volatile lower_a = "a";
    const char* volatile upper_b = "B";
    volatile size_t length = 3;

    CHECK(!rune::strncaseeq(abc, XBC, length));
    CHECK(!rune::strncaseeq(ABC, axc, length));
    CHECK(!rune::strncaseeq(abc, ABX, length));
    length = 1;
    CHECK(!rune::strncaseeq(abc, XBC, length));
    CHECK(!rune::strncaseeq(lower_a, upper_b, length));
}

TEST(strncaseeq, difference_after_length_is_ignored_consteval) {
    CHECK(rune::strncaseeq("abcX", "ABCy", 3));
    CHECK(rune::strncaseeq("abc", "ABD", 2));
    CHECK(rune::strncaseeq("abc", "ABCD", 3));
    CHECK(!rune::strncaseeq("abc", "ABD", 3));
    CHECK(!rune::strncaseeq("abcX", "ABCy", 4));
    CHECK(!rune::strncaseeq("abc", "ABCD", 4));
    CHECK(!rune::strncaseeq("ABCD", "abc", 4));
}

TEST(strncaseeq, difference_after_length_is_ignored_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABD = "ABD";
    const char* volatile ABCD = "ABCD";
    const char* volatile abcX = "abcX";
    const char* volatile ABCy = "ABCy";
    volatile size_t length = 3;

    CHECK(rune::strncaseeq(abcX, ABCy, length));
    CHECK(rune::strncaseeq(abc, ABCD, length));
    CHECK(!rune::strncaseeq(abc, ABD, length));
    length = 2;
    CHECK(rune::strncaseeq(abc, ABD, length));
    length = 4;
    CHECK(!rune::strncaseeq(abcX, ABCy, length));
    CHECK(!rune::strncaseeq(abc, ABCD, length));
    CHECK(!rune::strncaseeq(ABCD, abc, length));
}

TEST(strncaseeq, length_greater_than_strings_consteval) {
    CHECK(rune::strncaseeq("abc", "ABC", 100));
    CHECK(!rune::strncaseeq("abc", "ABCD", 100));
    CHECK(!rune::strncaseeq("ABCD", "abc", 100));
    CHECK(rune::strncaseeq("abc", "ABC", ~size_t{0}));
    CHECK(!rune::strncaseeq("abc", "ABD", ~size_t{0}));
}

TEST(strncaseeq, length_greater_than_strings_runtime) {
    char lower[] = "abc";
    char upper[] = "ABC";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile ABCD = "ABCD";
    const char* volatile ABD = "ABD";
    volatile size_t length = 100;

    CHECK(rune::strncaseeq(plower, pupper, length));
    CHECK(!rune::strncaseeq(plower, ABCD, length));
    CHECK(!rune::strncaseeq(ABCD, plower, length));
    length = ~size_t{0};
    CHECK(rune::strncaseeq(plower, pupper, length));
    CHECK(!rune::strncaseeq(plower, ABD, length));
}

TEST(strncaseeq, stops_at_terminator_consteval) {
    CHECK(rune::strncaseeq("abc\0X", "ABC\0Y", 5));
    CHECK(rune::strncaseeq("\0abc", "\0XYZ", 4));
}

TEST(strncaseeq, stops_at_terminator_runtime) {
    const char* volatile abc_nul_x = "abc\0X";
    const char* volatile ABC_nul_y = "ABC\0Y";
    const char* volatile nul_abc = "\0abc";
    const char* volatile nul_XYZ = "\0XYZ";
    volatile size_t length = 5;

    CHECK(rune::strncaseeq(abc_nul_x, ABC_nul_y, length));
    length = 4;
    CHECK(rune::strncaseeq(nul_abc, nul_XYZ, length));
}

TEST(strncaseeq, does_not_read_past_length_consteval) {
    static constexpr char a[3] = {'a', 'b', 'c'};
    static constexpr char b[3] = {'A', 'B', 'C'};
    static constexpr char c[3] = {'A', 'B', 'D'};

    CHECK(rune::strncaseeq(a, b, 3));
    CHECK(!rune::strncaseeq(a, c, 3));
    CHECK(rune::strncaseeq(a, c, 2));
}

TEST(strncaseeq, does_not_read_past_length_runtime) {
    char a[3] = {'a', 'b', 'c'};
    char b[3] = {'A', 'B', 'C'};
    char c[3] = {'A', 'B', 'D'};
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile pc = c;
    volatile size_t length = 3;

    CHECK(rune::strncaseeq(pa, pb, length));
    CHECK(!rune::strncaseeq(pa, pc, length));
    length = 2;
    CHECK(rune::strncaseeq(pa, pc, length));
}

TEST(strncaseeq, only_letters_are_case_folded_consteval) {
    CHECK(!rune::strncaseeq("@", "`", 1));
    CHECK(!rune::strncaseeq("[", "{", 1));
    CHECK(!rune::strncaseeq("0", "\x10", 1));
    CHECK(!rune::strncaseeq("\xC0", "\xE0", 1));
    CHECK(!rune::strncaseeq("a1", "a2", 2));
    CHECK(rune::strncaseeq("a1-b2_c3", "A1-B2_C3", 8));
}

TEST(strncaseeq, only_letters_are_case_folded_runtime) {
    const char* volatile at = "@";
    const char* volatile backtick = "`";
    const char* volatile lbracket = "[";
    const char* volatile lbrace = "{";
    const char* volatile zero = "0";
    const char* volatile x10 = "\x10";
    const char* volatile xc0 = "\xC0";
    const char* volatile xe0 = "\xE0";
    const char* volatile a1 = "a1";
    const char* volatile a2 = "a2";
    const char* volatile lower_mixed = "a1-b2_c3";
    const char* volatile upper_mixed = "A1-B2_C3";
    volatile size_t length = 1;

    CHECK(!rune::strncaseeq(at, backtick, length));
    CHECK(!rune::strncaseeq(lbracket, lbrace, length));
    CHECK(!rune::strncaseeq(zero, x10, length));
    CHECK(!rune::strncaseeq(xc0, xe0, length));
    length = 2;
    CHECK(!rune::strncaseeq(a1, a2, length));
    length = 8;
    CHECK(rune::strncaseeq(lower_mixed, upper_mixed, length));
}

TEST(strncaseeq, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto equal = [](size_t pos, char c, size_t length) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'A';
        }
        b[pos] = c;
        return rune::strncaseeq(a, b, length);
    };

    CHECK(equal(0, 'A', n));
    CHECK(equal(0, 'A', ~size_t{0}));
    CHECK(equal(n / 2, 'a', n));
    CHECK(!equal(0, 'B', n));
    CHECK(!equal(n / 2, 'B', n));
    CHECK(!equal(n - 1, 'B', n));
    CHECK(equal(0, 'B', 0));
    CHECK(equal(n / 2, 'B', n / 2));
    CHECK(equal(n - 1, 'B', n - 1));
    CHECK(equal(n, 'A', n));
    CHECK(!equal(n, 'A', n + 1));
    CHECK(!equal(n - 1, '\0', n));
}

TEST(strncaseeq, long_strings_runtime) {
    constexpr size_t n = 1'000'003;
    static char a[n + 2];
    static char b[n + 2];
    for (size_t i = 0; i < n; ++i) {
        a[i] = 'a';
        b[i] = 'A';
    }
    const char* volatile pa = a;
    const char* volatile pb = b;
    const size_t positions[] = {0, n / 2, n - 1};
    volatile size_t length = n;

    CHECK(rune::strncaseeq(pa, pb, length));
    length = ~size_t{0};
    CHECK(rune::strncaseeq(pa, pb, length));

    for (size_t pos : positions) {
        length = n;
        b[pos] = 'a';
        CHECK(rune::strncaseeq(pa, pb, length));
        b[pos] = 'B';
        CHECK(!rune::strncaseeq(pa, pb, length));
        length = pos;
        CHECK(rune::strncaseeq(pa, pb, length));
        b[pos] = 'A';
    }

    b[n] = 'A';
    length = n;
    CHECK(rune::strncaseeq(pa, pb, length));
    length = n + 1;
    CHECK(!rune::strncaseeq(pa, pb, length));
    b[n] = '\0';

    b[n - 1] = '\0';
    length = n;
    CHECK(!rune::strncaseeq(pa, pb, length));
}
