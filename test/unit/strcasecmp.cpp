#include "core/test.h"
#include "rune/string.h"

TEST(strcasecmp, equal_ignoring_case_consteval) {
    static constexpr char lower[] = "hello world";
    static constexpr char upper[] = "HELLO WORLD";
    static constexpr char mixed[] = "HeLlO wOrLd";
    static constexpr char same[] = "hello world";

    CHECK_EQ(rune::strcasecmp(lower, upper), 0);
    CHECK_EQ(rune::strcasecmp(upper, lower), 0);
    CHECK_EQ(rune::strcasecmp(lower, mixed), 0);
    CHECK_EQ(rune::strcasecmp(mixed, upper), 0);
    CHECK_EQ(rune::strcasecmp(lower, same), 0);
    CHECK_EQ(rune::strcasecmp(lower, lower), 0);
}

TEST(strcasecmp, equal_ignoring_case_runtime) {
    char lower[] = "hello world";
    char upper[] = "HELLO WORLD";
    char mixed[] = "HeLlO wOrLd";
    char same[] = "hello world";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile pmixed = mixed;
    const char* volatile psame = same;

    CHECK_EQ(rune::strcasecmp(plower, pupper), 0);
    CHECK_EQ(rune::strcasecmp(pupper, plower), 0);
    CHECK_EQ(rune::strcasecmp(plower, pmixed), 0);
    CHECK_EQ(rune::strcasecmp(pmixed, pupper), 0);
    CHECK_EQ(rune::strcasecmp(plower, psame), 0);
    CHECK_EQ(rune::strcasecmp(plower, plower), 0);
}

TEST(strcasecmp, all_letters_consteval) {
    static constexpr char lower[] = "abcdefghijklmnopqrstuvwxyz";
    static constexpr char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK_EQ(rune::strcasecmp(lower, upper), 0);
    CHECK_EQ(rune::strcasecmp(upper, lower), 0);
}

TEST(strcasecmp, all_letters_runtime) {
    const char* volatile lower = "abcdefghijklmnopqrstuvwxyz";
    const char* volatile upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK_EQ(rune::strcasecmp(lower, upper), 0);
    CHECK_EQ(rune::strcasecmp(upper, lower), 0);
}

TEST(strcasecmp, orders_ignoring_case_consteval) {
    CHECK_LT(rune::strcasecmp("abc", "abd"), 0);
    CHECK_LT(rune::strcasecmp("ABC", "abd"), 0);
    CHECK_LT(rune::strcasecmp("abc", "ABD"), 0);
    CHECK_LT(rune::strcasecmp("ABC", "ABD"), 0);
    CHECK_GT(rune::strcasecmp("abd", "abc"), 0);
    CHECK_GT(rune::strcasecmp("ABD", "abc"), 0);
    CHECK_GT(rune::strcasecmp("abd", "ABC"), 0);
    CHECK_GT(rune::strcasecmp("ABD", "ABC"), 0);
    CHECK_LT(rune::strcasecmp("a", "B"), 0);
    CHECK_GT(rune::strcasecmp("B", "a"), 0);
    CHECK_LT(rune::strcasecmp("aZ", "Ba"), 0);
    CHECK_GT(rune::strcasecmp("Ba", "aZ"), 0);
}

TEST(strcasecmp, orders_ignoring_case_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABC = "ABC";
    const char* volatile abd = "abd";
    const char* volatile ABD = "ABD";
    const char* volatile lower_a = "a";
    const char* volatile upper_b = "B";
    const char* volatile aZ = "aZ";
    const char* volatile Ba = "Ba";

    CHECK_LT(rune::strcasecmp(abc, abd), 0);
    CHECK_LT(rune::strcasecmp(ABC, abd), 0);
    CHECK_LT(rune::strcasecmp(abc, ABD), 0);
    CHECK_LT(rune::strcasecmp(ABC, ABD), 0);
    CHECK_GT(rune::strcasecmp(abd, abc), 0);
    CHECK_GT(rune::strcasecmp(ABD, abc), 0);
    CHECK_GT(rune::strcasecmp(abd, ABC), 0);
    CHECK_GT(rune::strcasecmp(ABD, ABC), 0);
    CHECK_LT(rune::strcasecmp(lower_a, upper_b), 0);
    CHECK_GT(rune::strcasecmp(upper_b, lower_a), 0);
    CHECK_LT(rune::strcasecmp(aZ, Ba), 0);
    CHECK_GT(rune::strcasecmp(Ba, aZ), 0);
}

TEST(strcasecmp, shorter_string_is_less_consteval) {
    CHECK_LT(rune::strcasecmp("abc", "ABCD"), 0);
    CHECK_GT(rune::strcasecmp("ABCD", "abc"), 0);
    CHECK_EQ(rune::strcasecmp("", ""), 0);
    CHECK_LT(rune::strcasecmp("", "A"), 0);
    CHECK_GT(rune::strcasecmp("A", ""), 0);
}

TEST(strcasecmp, shorter_string_is_less_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABCD = "ABCD";
    const char* volatile empty = "";
    const char* volatile upper_a = "A";

    CHECK_LT(rune::strcasecmp(abc, ABCD), 0);
    CHECK_GT(rune::strcasecmp(ABCD, abc), 0);
    CHECK_EQ(rune::strcasecmp(empty, empty), 0);
    CHECK_LT(rune::strcasecmp(empty, upper_a), 0);
    CHECK_GT(rune::strcasecmp(upper_a, empty), 0);
}

TEST(strcasecmp, compares_as_lowercase_consteval) {
    CHECK_LT(rune::strcasecmp("_", "a"), 0);
    CHECK_LT(rune::strcasecmp("_", "A"), 0);
    CHECK_GT(rune::strcasecmp("a", "_"), 0);
    CHECK_GT(rune::strcasecmp("A", "_"), 0);
}

TEST(strcasecmp, compares_as_lowercase_runtime) {
    const char* volatile underscore = "_";
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";

    CHECK_LT(rune::strcasecmp(underscore, lower_a), 0);
    CHECK_LT(rune::strcasecmp(underscore, upper_a), 0);
    CHECK_GT(rune::strcasecmp(lower_a, underscore), 0);
    CHECK_GT(rune::strcasecmp(upper_a, underscore), 0);
}

TEST(strcasecmp, only_letters_are_case_folded_consteval) {
    CHECK_NE(rune::strcasecmp("@", "`"), 0);
    CHECK_NE(rune::strcasecmp("[", "{"), 0);
    CHECK_NE(rune::strcasecmp("0", "\x10"), 0);
    CHECK_NE(rune::strcasecmp("\xC0", "\xE0"), 0);
    CHECK_NE(rune::strcasecmp("a1", "a2"), 0);
    CHECK_EQ(rune::strcasecmp("a1-b2_c3", "A1-B2_C3"), 0);
}

TEST(strcasecmp, only_letters_are_case_folded_runtime) {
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

    CHECK_NE(rune::strcasecmp(at, backtick), 0);
    CHECK_NE(rune::strcasecmp(lbracket, lbrace), 0);
    CHECK_NE(rune::strcasecmp(zero, x10), 0);
    CHECK_NE(rune::strcasecmp(xc0, xe0), 0);
    CHECK_NE(rune::strcasecmp(a1, a2), 0);
    CHECK_EQ(rune::strcasecmp(lower_mixed, upper_mixed), 0);
}

TEST(strcasecmp, compares_chars_as_unsigned_consteval) {
    CHECK_LT(rune::strcasecmp("\x7F", "\x80"), 0);
    CHECK_GT(rune::strcasecmp("\xFF", "a"), 0);
}

TEST(strcasecmp, compares_chars_as_unsigned_runtime) {
    const char* volatile x7f = "\x7F";
    const char* volatile x80 = "\x80";
    const char* volatile xff = "\xFF";
    const char* volatile lower_a = "a";

    CHECK_LT(rune::strcasecmp(x7f, x80), 0);
    CHECK_GT(rune::strcasecmp(xff, lower_a), 0);
}

TEST(strcasecmp, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto compare = [](size_t pos, char c) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'A';
        }
        b[pos] = c;
        return rune::strcasecmp(a, b);
    };

    CHECK_EQ(compare(0, 'A'), 0);
    CHECK_EQ(compare(0, 'a'), 0);
    CHECK_EQ(compare(n / 2, 'a'), 0);
    CHECK_EQ(compare(n - 1, 'a'), 0);
    CHECK_LT(compare(0, 'B'), 0);
    CHECK_LT(compare(n / 2, 'B'), 0);
    CHECK_LT(compare(n - 1, 'B'), 0);
    CHECK_GT(compare(0, '0'), 0);
    CHECK_GT(compare(n / 2, '0'), 0);
    CHECK_GT(compare(n - 1, '0'), 0);
    CHECK_LT(compare(n, 'A'), 0);
    CHECK_GT(compare(n - 1, '\0'), 0);
}

TEST(strcasecmp, long_strings_runtime) {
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

    CHECK_EQ(rune::strcasecmp(pa, pb), 0);

    for (size_t pos : positions) {
        b[pos] = 'a';
        CHECK_EQ(rune::strcasecmp(pa, pb), 0);
        b[pos] = 'B';
        CHECK_LT(rune::strcasecmp(pa, pb), 0);
        b[pos] = '0';
        CHECK_GT(rune::strcasecmp(pa, pb), 0);
        b[pos] = 'A';
    }

    b[n] = 'A';
    CHECK_LT(rune::strcasecmp(pa, pb), 0);
    b[n] = '\0';

    b[n - 1] = '\0';
    CHECK_GT(rune::strcasecmp(pa, pb), 0);
}
