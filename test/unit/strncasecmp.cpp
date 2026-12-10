#include "core/test.h"
#include "rune/string.h"

TEST(strncasecmp, equal_ignoring_case_consteval) {
    static constexpr char lower[] = "hello world";
    static constexpr char upper[] = "HELLO WORLD";
    static constexpr char mixed[] = "HeLlO wOrLd";
    static constexpr char same[] = "hello world";

    CHECK_EQ(rune::strncasecmp(lower, upper, 11), 0);
    CHECK_EQ(rune::strncasecmp(upper, lower, 11), 0);
    CHECK_EQ(rune::strncasecmp(lower, mixed, 11), 0);
    CHECK_EQ(rune::strncasecmp(lower, same, 11), 0);
    CHECK_EQ(rune::strncasecmp(lower, lower, 11), 0);
    CHECK_EQ(rune::strncasecmp(mixed, upper, 5), 0);
}

TEST(strncasecmp, equal_ignoring_case_runtime) {
    char lower[] = "hello world";
    char upper[] = "HELLO WORLD";
    char mixed[] = "HeLlO wOrLd";
    char same[] = "hello world";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile pmixed = mixed;
    const char* volatile psame = same;
    volatile size_t length = 11;

    CHECK_EQ(rune::strncasecmp(plower, pupper, length), 0);
    CHECK_EQ(rune::strncasecmp(pupper, plower, length), 0);
    CHECK_EQ(rune::strncasecmp(plower, pmixed, length), 0);
    CHECK_EQ(rune::strncasecmp(plower, psame, length), 0);
    CHECK_EQ(rune::strncasecmp(plower, plower, length), 0);
    length = 5;
    CHECK_EQ(rune::strncasecmp(pmixed, pupper, length), 0);
}

TEST(strncasecmp, all_letters_consteval) {
    static constexpr char lower[] = "abcdefghijklmnopqrstuvwxyz";
    static constexpr char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK_EQ(rune::strncasecmp(lower, upper, 26), 0);
    CHECK_EQ(rune::strncasecmp(upper, lower, 26), 0);
}

TEST(strncasecmp, all_letters_runtime) {
    const char* volatile lower = "abcdefghijklmnopqrstuvwxyz";
    const char* volatile upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    volatile size_t length = 26;

    CHECK_EQ(rune::strncasecmp(lower, upper, length), 0);
    CHECK_EQ(rune::strncasecmp(upper, lower, length), 0);
}

TEST(strncasecmp, zero_length_compares_nothing_consteval) {
    CHECK_EQ(rune::strncasecmp("abc", "xyz", 0), 0);
    CHECK_EQ(rune::strncasecmp("", "abc", 0), 0);
    CHECK_EQ(rune::strncasecmp("", "", 0), 0);
}

TEST(strncasecmp, zero_length_compares_nothing_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xyz = "xyz";
    const char* volatile empty = "";
    volatile size_t length = 0;

    CHECK_EQ(rune::strncasecmp(abc, xyz, length), 0);
    CHECK_EQ(rune::strncasecmp(empty, abc, length), 0);
    CHECK_EQ(rune::strncasecmp(empty, empty, length), 0);
}

TEST(strncasecmp, orders_ignoring_case_within_length_consteval) {
    CHECK_LT(rune::strncasecmp("abc", "ABD", 3), 0);
    CHECK_LT(rune::strncasecmp("ABC", "bbc", 3), 0);
    CHECK_LT(rune::strncasecmp("abc", "ACC", 3), 0);
    CHECK_LT(rune::strncasecmp("ABC", "ABD", 3), 0);
    CHECK_GT(rune::strncasecmp("ABD", "abc", 3), 0);
    CHECK_GT(rune::strncasecmp("bbc", "ABC", 3), 0);
    CHECK_GT(rune::strncasecmp("ACC", "abc", 3), 0);
    CHECK_GT(rune::strncasecmp("abd", "abc", 3), 0);
    CHECK_LT(rune::strncasecmp("a", "B", 1), 0);
    CHECK_GT(rune::strncasecmp("B", "a", 1), 0);
    CHECK_LT(rune::strncasecmp("aZ", "Ba", 2), 0);
    CHECK_GT(rune::strncasecmp("Ba", "aZ", 2), 0);
}

TEST(strncasecmp, orders_ignoring_case_within_length_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABC = "ABC";
    const char* volatile abd = "abd";
    const char* volatile ABD = "ABD";
    const char* volatile bbc = "bbc";
    const char* volatile ACC = "ACC";
    const char* volatile lower_a = "a";
    const char* volatile upper_b = "B";
    const char* volatile aZ = "aZ";
    const char* volatile Ba = "Ba";
    volatile size_t length = 3;

    CHECK_LT(rune::strncasecmp(abc, ABD, length), 0);
    CHECK_LT(rune::strncasecmp(ABC, bbc, length), 0);
    CHECK_LT(rune::strncasecmp(abc, ACC, length), 0);
    CHECK_LT(rune::strncasecmp(ABC, ABD, length), 0);
    CHECK_GT(rune::strncasecmp(ABD, abc, length), 0);
    CHECK_GT(rune::strncasecmp(bbc, ABC, length), 0);
    CHECK_GT(rune::strncasecmp(ACC, abc, length), 0);
    CHECK_GT(rune::strncasecmp(abd, abc, length), 0);
    length = 1;
    CHECK_LT(rune::strncasecmp(lower_a, upper_b, length), 0);
    CHECK_GT(rune::strncasecmp(upper_b, lower_a, length), 0);
    length = 2;
    CHECK_LT(rune::strncasecmp(aZ, Ba, length), 0);
    CHECK_GT(rune::strncasecmp(Ba, aZ, length), 0);
}

TEST(strncasecmp, difference_after_length_is_ignored_consteval) {
    CHECK_EQ(rune::strncasecmp("abcX", "ABCy", 3), 0);
    CHECK_EQ(rune::strncasecmp("abc", "ABD", 2), 0);
    CHECK_EQ(rune::strncasecmp("abc", "ABCD", 3), 0);
    CHECK_LT(rune::strncasecmp("abc", "ABD", 3), 0);
    CHECK_LT(rune::strncasecmp("abcX", "ABCy", 4), 0);
    CHECK_GT(rune::strncasecmp("abcY", "ABCx", 4), 0);
    CHECK_LT(rune::strncasecmp("abc", "ABCD", 4), 0);
}

TEST(strncasecmp, difference_after_length_is_ignored_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABD = "ABD";
    const char* volatile ABCD = "ABCD";
    const char* volatile abcX = "abcX";
    const char* volatile ABCy = "ABCy";
    const char* volatile abcY = "abcY";
    const char* volatile ABCx = "ABCx";
    volatile size_t length = 3;

    CHECK_EQ(rune::strncasecmp(abcX, ABCy, length), 0);
    CHECK_EQ(rune::strncasecmp(abc, ABCD, length), 0);
    CHECK_LT(rune::strncasecmp(abc, ABD, length), 0);
    length = 2;
    CHECK_EQ(rune::strncasecmp(abc, ABD, length), 0);
    length = 4;
    CHECK_LT(rune::strncasecmp(abcX, ABCy, length), 0);
    CHECK_GT(rune::strncasecmp(abcY, ABCx, length), 0);
    CHECK_LT(rune::strncasecmp(abc, ABCD, length), 0);
}

TEST(strncasecmp, length_greater_than_strings_consteval) {
    CHECK_EQ(rune::strncasecmp("abc", "ABC", 100), 0);
    CHECK_LT(rune::strncasecmp("abc", "ABCD", 100), 0);
    CHECK_GT(rune::strncasecmp("ABCD", "abc", 100), 0);
    CHECK_EQ(rune::strncasecmp("abc", "ABC", ~size_t{0}), 0);
    CHECK_LT(rune::strncasecmp("abc", "ABD", ~size_t{0}), 0);
}

TEST(strncasecmp, length_greater_than_strings_runtime) {
    char lower[] = "abc";
    char upper[] = "ABC";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile ABCD = "ABCD";
    const char* volatile ABD = "ABD";
    volatile size_t length = 100;

    CHECK_EQ(rune::strncasecmp(plower, pupper, length), 0);
    CHECK_LT(rune::strncasecmp(plower, ABCD, length), 0);
    CHECK_GT(rune::strncasecmp(ABCD, plower, length), 0);
    length = ~size_t{0};
    CHECK_EQ(rune::strncasecmp(plower, pupper, length), 0);
    CHECK_LT(rune::strncasecmp(plower, ABD, length), 0);
}

TEST(strncasecmp, stops_at_terminator_consteval) {
    CHECK_EQ(rune::strncasecmp("abc\0X", "ABC\0Y", 5), 0);
    CHECK_EQ(rune::strncasecmp("\0abc", "\0XYZ", 4), 0);
}

TEST(strncasecmp, stops_at_terminator_runtime) {
    const char* volatile abc_nul_x = "abc\0X";
    const char* volatile ABC_nul_y = "ABC\0Y";
    const char* volatile nul_abc = "\0abc";
    const char* volatile nul_XYZ = "\0XYZ";
    volatile size_t length = 5;

    CHECK_EQ(rune::strncasecmp(abc_nul_x, ABC_nul_y, length), 0);
    length = 4;
    CHECK_EQ(rune::strncasecmp(nul_abc, nul_XYZ, length), 0);
}

TEST(strncasecmp, does_not_read_past_length_consteval) {
    static constexpr char a[3] = {'a', 'b', 'c'};
    static constexpr char b[3] = {'A', 'B', 'C'};
    static constexpr char c[3] = {'A', 'B', 'D'};

    CHECK_EQ(rune::strncasecmp(a, b, 3), 0);
    CHECK_LT(rune::strncasecmp(a, c, 3), 0);
    CHECK_GT(rune::strncasecmp(c, a, 3), 0);
}

TEST(strncasecmp, does_not_read_past_length_runtime) {
    char a[3] = {'a', 'b', 'c'};
    char b[3] = {'A', 'B', 'C'};
    char c[3] = {'A', 'B', 'D'};
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile pc = c;
    volatile size_t length = 3;

    CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);
    CHECK_LT(rune::strncasecmp(pa, pc, length), 0);
    CHECK_GT(rune::strncasecmp(pc, pa, length), 0);
}

TEST(strncasecmp, compares_as_lowercase_consteval) {
    CHECK_LT(rune::strncasecmp("_", "a", 1), 0);
    CHECK_LT(rune::strncasecmp("_", "A", 1), 0);
    CHECK_GT(rune::strncasecmp("a", "_", 1), 0);
    CHECK_GT(rune::strncasecmp("A", "_", 1), 0);
}

TEST(strncasecmp, compares_as_lowercase_runtime) {
    const char* volatile underscore = "_";
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";
    volatile size_t length = 1;

    CHECK_LT(rune::strncasecmp(underscore, lower_a, length), 0);
    CHECK_LT(rune::strncasecmp(underscore, upper_a, length), 0);
    CHECK_GT(rune::strncasecmp(lower_a, underscore, length), 0);
    CHECK_GT(rune::strncasecmp(upper_a, underscore, length), 0);
}

TEST(strncasecmp, only_letters_are_case_folded_consteval) {
    CHECK_NE(rune::strncasecmp("@", "`", 1), 0);
    CHECK_NE(rune::strncasecmp("[", "{", 1), 0);
    CHECK_NE(rune::strncasecmp("0", "\x10", 1), 0);
    CHECK_NE(rune::strncasecmp("\xC0", "\xE0", 1), 0);
    CHECK_NE(rune::strncasecmp("a1", "a2", 2), 0);
    CHECK_EQ(rune::strncasecmp("a1-b2_c3", "A1-B2_C3", 8), 0);
}

TEST(strncasecmp, only_letters_are_case_folded_runtime) {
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

    CHECK_NE(rune::strncasecmp(at, backtick, length), 0);
    CHECK_NE(rune::strncasecmp(lbracket, lbrace, length), 0);
    CHECK_NE(rune::strncasecmp(zero, x10, length), 0);
    CHECK_NE(rune::strncasecmp(xc0, xe0, length), 0);
    length = 2;
    CHECK_NE(rune::strncasecmp(a1, a2, length), 0);
    length = 8;
    CHECK_EQ(rune::strncasecmp(lower_mixed, upper_mixed, length), 0);
}

TEST(strncasecmp, compares_chars_as_unsigned_consteval) {
    CHECK_LT(rune::strncasecmp("\x7F", "\x80", 1), 0);
    CHECK_GT(rune::strncasecmp("\xFF", "a", 1), 0);
}

TEST(strncasecmp, compares_chars_as_unsigned_runtime) {
    const char* volatile x7f = "\x7F";
    const char* volatile x80 = "\x80";
    const char* volatile xff = "\xFF";
    const char* volatile lower_a = "a";
    volatile size_t length = 1;

    CHECK_LT(rune::strncasecmp(x7f, x80, length), 0);
    CHECK_GT(rune::strncasecmp(xff, lower_a, length), 0);
}

TEST(strncasecmp, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto compare = [](size_t pos, char c, size_t length) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'A';
        }
        b[pos] = c;
        return rune::strncasecmp(a, b, length);
    };

    CHECK_EQ(compare(0, 'A', n), 0);
    CHECK_EQ(compare(0, 'A', ~size_t{0}), 0);
    CHECK_EQ(compare(n / 2, 'a', n), 0);
    CHECK_LT(compare(0, 'B', n), 0);
    CHECK_LT(compare(n / 2, 'B', n), 0);
    CHECK_LT(compare(n - 1, 'B', n), 0);
    CHECK_GT(compare(0, '0', n), 0);
    CHECK_GT(compare(n / 2, '0', n), 0);
    CHECK_GT(compare(n - 1, '0', n), 0);
    CHECK_EQ(compare(0, 'B', 0), 0);
    CHECK_EQ(compare(n / 2, 'B', n / 2), 0);
    CHECK_EQ(compare(n - 1, 'B', n - 1), 0);
    CHECK_EQ(compare(n, 'A', n), 0);
    CHECK_LT(compare(n, 'A', n + 1), 0);
    CHECK_GT(compare(n - 1, '\0', n), 0);
}

TEST(strncasecmp, long_strings_runtime) {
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

    CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);
    length = ~size_t{0};
    CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);

    for (size_t pos : positions) {
        length = n;
        b[pos] = 'a';
        CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);
        b[pos] = 'B';
        CHECK_LT(rune::strncasecmp(pa, pb, length), 0);
        b[pos] = '0';
        CHECK_GT(rune::strncasecmp(pa, pb, length), 0);
        b[pos] = 'B';
        length = pos;
        CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);
        b[pos] = 'A';
    }

    b[n] = 'A';
    length = n;
    CHECK_EQ(rune::strncasecmp(pa, pb, length), 0);
    length = n + 1;
    CHECK_LT(rune::strncasecmp(pa, pb, length), 0);
    b[n] = '\0';

    b[n - 1] = '\0';
    length = n;
    CHECK_GT(rune::strncasecmp(pa, pb, length), 0);
}
