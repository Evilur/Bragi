#include "core/test.h"
#include "rune/string.h"

TEST(strnlen, empty_string_consteval) {
    CHECK_EQ(rune::strnlen("", 0), 0);
    CHECK_EQ(rune::strnlen("", 5), 0);
}

TEST(strnlen, empty_string_runtime) {
    const char* volatile empty = "";
    volatile size_t length = 0;

    CHECK_EQ(rune::strnlen(empty, length), 0);
    length = 5;
    CHECK_EQ(rune::strnlen(empty, length), 0);
}

TEST(strnlen, length_limits_the_result_consteval) {
    CHECK_EQ(rune::strnlen("abcdef", 0), 0);
    CHECK_EQ(rune::strnlen("abcdef", 1), 1);
    CHECK_EQ(rune::strnlen("abcdef", 5), 5);
}

TEST(strnlen, length_limits_the_result_runtime) {
    const char* volatile abcdef = "abcdef";
    volatile size_t length = 0;

    CHECK_EQ(rune::strnlen(abcdef, length), 0);
    length = 1;
    CHECK_EQ(rune::strnlen(abcdef, length), 1);
    length = 5;
    CHECK_EQ(rune::strnlen(abcdef, length), 5);
}

TEST(strnlen, string_is_not_longer_than_length_consteval) {
    CHECK_EQ(rune::strnlen("abcdef", 6), 6);
    CHECK_EQ(rune::strnlen("abcdef", 7), 6);
    CHECK_EQ(rune::strnlen("abcdef", 100), 6);
    CHECK_EQ(rune::strnlen("abcdef", ~size_t{0}), 6);
}

TEST(strnlen, string_is_not_longer_than_length_runtime) {
    const char* volatile abcdef = "abcdef";
    volatile size_t length = 6;

    CHECK_EQ(rune::strnlen(abcdef, length), 6);
    length = 7;
    CHECK_EQ(rune::strnlen(abcdef, length), 6);
    length = 100;
    CHECK_EQ(rune::strnlen(abcdef, length), 6);
    length = ~size_t{0};
    CHECK_EQ(rune::strnlen(abcdef, length), 6);
}

TEST(strnlen, stops_at_nul_consteval) {
    CHECK_EQ(rune::strnlen("ab\0cd", 5), 2);
    CHECK_EQ(rune::strnlen("\0abc", 4), 0);
}

TEST(strnlen, stops_at_nul_runtime) {
    const char* volatile ab_nul_cd = "ab\0cd";
    const char* volatile nul_abc = "\0abc";
    volatile size_t length = 5;

    CHECK_EQ(rune::strnlen(ab_nul_cd, length), 2);
    length = 4;
    CHECK_EQ(rune::strnlen(nul_abc, length), 0);
}

TEST(strnlen, does_not_read_past_length_consteval) {
    static constexpr char buffer[4] = {'a', 'b', 'c', 'd'};

    CHECK_EQ(rune::strnlen(buffer, 4), 4);
    CHECK_EQ(rune::strnlen(buffer, 2), 2);
}

TEST(strnlen, does_not_read_past_length_runtime) {
    char buffer[4] = {'a', 'b', 'c', 'd'};
    const char* volatile p = buffer;
    volatile size_t length = 4;

    CHECK_EQ(rune::strnlen(p, length), 4);
    length = 2;
    CHECK_EQ(rune::strnlen(p, length), 2);
}

TEST(strnlen, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto length_of = [](size_t length) {
        char s[n + 1] = {};
        for (size_t i = 0; i < n; ++i) s[i] = 'a';
        return rune::strnlen(s, length);
    };

    CHECK_EQ(length_of(0), 0);
    CHECK_EQ(length_of(n / 2), n / 2);
    CHECK_EQ(length_of(n - 1), n - 1);
    CHECK_EQ(length_of(n), n);
    CHECK_EQ(length_of(n + 100), n);
    CHECK_EQ(length_of(~size_t{0}), n);
}

TEST(strnlen, long_strings_runtime) {
    constexpr size_t n = 1'000'003;
    static char s[n + 1];
    for (size_t i = 0; i < n; ++i) s[i] = 'a';
    const char* volatile p = s;
    volatile size_t length = 0;

    CHECK_EQ(rune::strnlen(p, length), 0);
    length = n / 2;
    CHECK_EQ(rune::strnlen(p, length), n / 2);
    length = n - 1;
    CHECK_EQ(rune::strnlen(p, length), n - 1);
    length = n;
    CHECK_EQ(rune::strnlen(p, length), n);
    length = n + 100;
    CHECK_EQ(rune::strnlen(p, length), n);
    length = ~size_t{0};
    CHECK_EQ(rune::strnlen(p, length), n);
}
