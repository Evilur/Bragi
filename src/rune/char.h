#pragma once

namespace rune {

constexpr unsigned char ascii_to_lower(unsigned char c) noexcept ;

constexpr unsigned char ascii_to_lower(char c) noexcept ;

constexpr unsigned char ascii_to_lower(const unsigned char c) noexcept {
    return (unsigned char)(
        (unsigned char)c | ((unsigned char)(c - 'A') < 26u ? 0x20u : 0x0u)
    );
}

constexpr unsigned char ascii_to_lower(const char c) noexcept {
    return (unsigned char)(
        (unsigned char)c | ((unsigned char)(c - 'A') < 26u ? 0x20u : 0x0u)
    );
}

} // namespace rune
