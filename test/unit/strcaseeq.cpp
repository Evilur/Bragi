#include "core/test.h"
#include "rune/string.h"

TEST(strcaseeq, equal_ignoring_case_consteval) {
    static constexpr char lower[] = "hello world";
    static constexpr char upper[] = "HELLO WORLD";
    static constexpr char mixed[] = "HeLlO wOrLd";
    static constexpr char same[] = "hello world";

    CHECK(rune::strcaseeq(lower, upper));
    CHECK(rune::strcaseeq(upper, lower));
    CHECK(rune::strcaseeq(lower, mixed));
    CHECK(rune::strcaseeq(mixed, upper));
    CHECK(rune::strcaseeq(lower, same));
    CHECK(rune::strcaseeq(lower, lower));
    CHECK(rune::strcaseeq("", ""));
}

TEST(strcaseeq, equal_ignoring_case_runtime) {
    char lower[] = "hello world";
    char upper[] = "HELLO WORLD";
    char mixed[] = "HeLlO wOrLd";
    char same[] = "hello world";
    const char* volatile plower = lower;
    const char* volatile pupper = upper;
    const char* volatile pmixed = mixed;
    const char* volatile psame = same;
    const char* volatile empty = "";

    CHECK(rune::strcaseeq(plower, pupper));
    CHECK(rune::strcaseeq(pupper, plower));
    CHECK(rune::strcaseeq(plower, pmixed));
    CHECK(rune::strcaseeq(pmixed, pupper));
    CHECK(rune::strcaseeq(plower, psame));
    CHECK(rune::strcaseeq(plower, plower));
    CHECK(rune::strcaseeq(empty, empty));
}

TEST(strcaseeq, all_letters_consteval) {
    static constexpr char lower[] = "abcdefghijklmnopqrstuvwxyz";
    static constexpr char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK(rune::strcaseeq(lower, upper));
    CHECK(rune::strcaseeq(upper, lower));
}

TEST(strcaseeq, all_letters_runtime) {
    const char* volatile lower = "abcdefghijklmnopqrstuvwxyz";
    const char* volatile upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    CHECK(rune::strcaseeq(lower, upper));
    CHECK(rune::strcaseeq(upper, lower));
}

TEST(strcaseeq, different_strings_consteval) {
    CHECK(!rune::strcaseeq("abc", "xbc"));
    CHECK(!rune::strcaseeq("ABC", "axc"));
    CHECK(!rune::strcaseeq("abc", "ABX"));
    CHECK(!rune::strcaseeq("a", "B"));
    CHECK(!rune::strcaseeq("B", "a"));
}

TEST(strcaseeq, different_strings_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xbc = "xbc";
    const char* volatile ABC = "ABC";
    const char* volatile axc = "axc";
    const char* volatile ABX = "ABX";
    const char* volatile lower_a = "a";
    const char* volatile upper_b = "B";

    CHECK(!rune::strcaseeq(abc, xbc));
    CHECK(!rune::strcaseeq(ABC, axc));
    CHECK(!rune::strcaseeq(abc, ABX));
    CHECK(!rune::strcaseeq(lower_a, upper_b));
    CHECK(!rune::strcaseeq(upper_b, lower_a));
}

TEST(strcaseeq, prefix_is_not_equal_consteval) {
    CHECK(!rune::strcaseeq("abc", "ABCD"));
    CHECK(!rune::strcaseeq("ABCD", "abc"));
    CHECK(!rune::strcaseeq("", "A"));
    CHECK(!rune::strcaseeq("A", ""));
}

TEST(strcaseeq, prefix_is_not_equal_runtime) {
    const char* volatile abc = "abc";
    const char* volatile ABCD = "ABCD";
    const char* volatile empty = "";
    const char* volatile upper_a = "A";

    CHECK(!rune::strcaseeq(abc, ABCD));
    CHECK(!rune::strcaseeq(ABCD, abc));
    CHECK(!rune::strcaseeq(empty, upper_a));
    CHECK(!rune::strcaseeq(upper_a, empty));
}

TEST(strcaseeq, only_letters_are_case_folded_consteval) {
    CHECK(!rune::strcaseeq("@", "`"));
    CHECK(!rune::strcaseeq("[", "{"));
    CHECK(!rune::strcaseeq("0", "\x10"));
    CHECK(!rune::strcaseeq("\xC0", "\xE0"));
    CHECK(!rune::strcaseeq("a1", "a2"));
    CHECK(rune::strcaseeq("a1-b2_c3", "A1-B2_C3"));
}

TEST(strcaseeq, only_letters_are_case_folded_runtime) {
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

    CHECK(!rune::strcaseeq(at, backtick));
    CHECK(!rune::strcaseeq(lbracket, lbrace));
    CHECK(!rune::strcaseeq(zero, x10));
    CHECK(!rune::strcaseeq(xc0, xe0));
    CHECK(!rune::strcaseeq(a1, a2));
    CHECK(rune::strcaseeq(lower_mixed, upper_mixed));
}

TEST(strcaseeq, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto equal = [](size_t pos, char c) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'A';
        }
        b[pos] = c;
        return rune::strcaseeq(a, b);
    };

    CHECK(equal(0, 'A'));
    CHECK(equal(0, 'a'));
    CHECK(equal(n / 2, 'a'));
    CHECK(equal(n - 1, 'a'));
    CHECK(!equal(0, 'B'));
    CHECK(!equal(n / 2, 'B'));
    CHECK(!equal(n - 1, 'B'));
    CHECK(!equal(n, 'A'));
    CHECK(!equal(n - 1, '\0'));
}

TEST(strcaseeq, long_strings_runtime) {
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

    CHECK(rune::strcaseeq(pa, pb));

    for (size_t pos : positions) {
        b[pos] = 'a';
        CHECK(rune::strcaseeq(pa, pb));
        b[pos] = 'B';
        CHECK(!rune::strcaseeq(pa, pb));
        b[pos] = 'A';
    }

    b[n] = 'A';
    CHECK(!rune::strcaseeq(pa, pb));
    b[n] = '\0';

    b[n - 1] = '\0';
    CHECK(!rune::strcaseeq(pa, pb));
}
