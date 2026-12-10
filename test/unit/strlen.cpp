#include "core/test.h"
#include "rune/string.h"

TEST(strlen, empty_string_consteval) {
    CHECK_EQ(rune::strlen(""), 0);
}

TEST(strlen, empty_string_runtime) {
    const char* volatile empty = "";

    CHECK_EQ(rune::strlen(empty), 0);
}

TEST(strlen, short_strings_consteval) {
    CHECK_EQ(rune::strlen("a"), 1);
    CHECK_EQ(rune::strlen("abc"), 3);
    CHECK_EQ(rune::strlen("hello, world!"), 13);
}

TEST(strlen, short_strings_runtime) {
    const char* volatile a = "a";
    const char* volatile abc = "abc";
    const char* volatile hello = "hello, world!";

    CHECK_EQ(rune::strlen(a), 1);
    CHECK_EQ(rune::strlen(abc), 3);
    CHECK_EQ(rune::strlen(hello), 13);
}

TEST(strlen, stops_at_first_nul_consteval) {
    CHECK_EQ(rune::strlen("abc\0def"), 3);
    CHECK_EQ(rune::strlen("\0abc"), 0);
}

TEST(strlen, stops_at_first_nul_runtime) {
    const char* volatile abc_nul_def = "abc\0def";
    const char* volatile nul_abc = "\0abc";

    CHECK_EQ(rune::strlen(abc_nul_def), 3);
    CHECK_EQ(rune::strlen(nul_abc), 0);
}

TEST(strlen, counts_bytes_with_high_bit_set_consteval) {
    CHECK_EQ(rune::strlen("\x80"), 1);
    CHECK_EQ(rune::strlen("\x01\x7F\x80\xFF"), 4);
}

TEST(strlen, counts_bytes_with_high_bit_set_runtime) {
    const char* volatile x80 = "\x80";
    const char* volatile bytes = "\x01\x7F\x80\xFF";

    CHECK_EQ(rune::strlen(x80), 1);
    CHECK_EQ(rune::strlen(bytes), 4);
}

TEST(strlen, long_strings_consteval) {
    constexpr size_t n = 10'007;
    constexpr auto length_of = [](char fill, size_t nul_pos) {
        char s[n + 1] = {};
        for (size_t i = 0; i < n; ++i) s[i] = fill;
        s[nul_pos] = '\0';
        return rune::strlen(s);
    };

    CHECK_EQ(length_of('a', n), n);
    CHECK_EQ(length_of('\xFF', n), n);
    CHECK_EQ(length_of('a', n / 2), n / 2);
    CHECK_EQ(length_of('a', n - 1), n - 1);
    CHECK_EQ(length_of('a', 0), 0);
}

TEST(strlen, long_strings_runtime) {
    constexpr size_t n = 1'000'003;
    static char s[n + 1];
    for (size_t i = 0; i < n; ++i) s[i] = 'a';
    const char* volatile p = s;

    CHECK_EQ(rune::strlen(p), n);

    s[n / 2] = '\0';
    CHECK_EQ(rune::strlen(p), n / 2);
    s[n / 2] = 'a';

    s[n - 1] = '\0';
    CHECK_EQ(rune::strlen(p), n - 1);
    s[n - 1] = 'a';

    s[0] = '\0';
    CHECK_EQ(rune::strlen(p), 0);

    for (size_t i = 0; i < n; ++i) s[i] = '\xFF';
    CHECK_EQ(rune::strlen(p), n);
}
