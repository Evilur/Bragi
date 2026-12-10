#include "core/test.h"
#include "rune/string.h"

TEST(streq, equal_strings_consteval) {
    static constexpr char a[] = "hello";
    static constexpr char b[] = "hello";

    CHECK(rune::streq(a, b));
    CHECK(rune::streq(a, a));
    CHECK(rune::streq("", ""));
}

TEST(streq, equal_strings_runtime) {
    char a[] = "hello";
    char b[] = "hello";
    const char* volatile pa = a;
    const char* volatile pb = b;
    const char* volatile empty = "";

    CHECK(rune::streq(pa, pb));
    CHECK(rune::streq(pa, pa));
    CHECK(rune::streq(empty, empty));
}

TEST(streq, different_strings_consteval) {
    CHECK(!rune::streq("abc", "xbc"));
    CHECK(!rune::streq("abc", "axc"));
    CHECK(!rune::streq("abc", "abx"));
    CHECK(!rune::streq("a", "b"));
}

TEST(streq, different_strings_runtime) {
    const char* volatile abc = "abc";
    const char* volatile xbc = "xbc";
    const char* volatile axc = "axc";
    const char* volatile abx = "abx";
    const char* volatile a = "a";
    const char* volatile b = "b";

    CHECK(!rune::streq(abc, xbc));
    CHECK(!rune::streq(abc, axc));
    CHECK(!rune::streq(abc, abx));
    CHECK(!rune::streq(a, b));
}

TEST(streq, prefix_is_not_equal_consteval) {
    CHECK(!rune::streq("abc", "abcd"));
    CHECK(!rune::streq("abcd", "abc"));
    CHECK(!rune::streq("", "a"));
    CHECK(!rune::streq("a", ""));
}

TEST(streq, prefix_is_not_equal_runtime) {
    const char* volatile abc = "abc";
    const char* volatile abcd = "abcd";
    const char* volatile empty = "";
    const char* volatile a = "a";

    CHECK(!rune::streq(abc, abcd));
    CHECK(!rune::streq(abcd, abc));
    CHECK(!rune::streq(empty, a));
    CHECK(!rune::streq(a, empty));
}

TEST(streq, is_case_sensitive_consteval) {
    CHECK(!rune::streq("a", "A"));
    CHECK(!rune::streq("hello", "HELLO"));
    CHECK(!rune::streq("hello", "Hello"));
}

TEST(streq, is_case_sensitive_runtime) {
    const char* volatile lower_a = "a";
    const char* volatile upper_a = "A";
    const char* volatile hello = "hello";
    const char* volatile HELLO = "HELLO";
    const char* volatile Hello = "Hello";

    CHECK(!rune::streq(lower_a, upper_a));
    CHECK(!rune::streq(hello, HELLO));
    CHECK(!rune::streq(hello, Hello));
}

TEST(streq, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto equal = [](size_t pos, char c) {
        char a[n + 2] = {};
        char b[n + 2] = {};
        for (size_t i = 0; i < n; ++i) {
            a[i] = 'a';
            b[i] = 'a';
        }
        b[pos] = c;
        return rune::streq(a, b);
    };

    CHECK(equal(0, 'a'));
    CHECK(!equal(0, 'b'));
    CHECK(!equal(n / 2, 'b'));
    CHECK(!equal(n - 1, 'b'));
    CHECK(!equal(n, 'a'));
    CHECK(!equal(n - 1, '\0'));
}

TEST(streq, long_strings_runtime) {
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

    CHECK(rune::streq(pa, pb));

    for (size_t pos : positions) {
        b[pos] = 'b';
        CHECK(!rune::streq(pa, pb));
        b[pos] = 'a';
    }

    b[n] = 'a';
    CHECK(!rune::streq(pa, pb));
    b[n] = '\0';

    b[n - 1] = '\0';
    CHECK(!rune::streq(pa, pb));
}
