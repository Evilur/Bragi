#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace rune::detail {

template <typename T, uint32_t Base, bool IgnoreLength>
[[nodiscard]]
static constexpr T stoi(
    const char*& string, size_t length, bool& overflow
) noexcept;

template <typename T, uint32_t Base, bool IgnoreLength>
constexpr T stoi(
    const char*& string, [[maybe_unused]] size_t length, bool& overflow
) noexcept {
    /* Check for integer */
    static_assert(
        std::is_integral_v<T> && !std::is_same_v<T, bool>,
        "<T> must be an integer type other than bool"
    );
    static_assert(Base == 10 || Base == 16, "Unsupported base");

    /* Get the limit */
    using unsigned_t = std::make_unsigned_t<T>;
    constexpr static unsigned_t max =
        (unsigned_t)std::numeric_limits<T>::max();
    unsigned_t limit = max;

    /* For the signed type */
    [[maybe_unused]] bool negative;
    if constexpr (std::is_signed_v<T>) {
        if constexpr (!IgnoreLength)
            if (length == 0) return 0;
        if (*string == '-') {
            if constexpr (!IgnoreLength) --length;
            ++string; ++limit; negative = true;
        } else negative = false;
    }

    /* Reset the overflow */
    overflow = false;

    /* Save the result here */
    unsigned_t result = 0;

    for (;; ++string) {
        /* Check for length */
        if constexpr (!IgnoreLength) {
            if (length == 0) break;
            --length;
        }

        /* Get the current char */
        unsigned char c = (unsigned char)*string;

        /* Check for the numberic value */
        uint8_t digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if constexpr (Base == 16) {
            c |= 0x20u;
            if (c >= 'a' && c <= 'f') digit = uint8_t(c - 'a' + 10u);
            else break;
        } else break;

        /* Check for the overflow */
        if (result > (limit - digit) / Base) {
            overflow = true;
            break;
        }

        /* Update the result */
        result = T((result * Base) + digit);
    }

    /* If the value is negative */
    if constexpr (std::is_signed_v<T>)
        if (negative)
            return overflow || result == limit ?
                std::numeric_limits<T>::min() :
                -(T)result;

    /* Return the result */
    return overflow ? max : (T)result;
}

}  // namespace rune::detail
