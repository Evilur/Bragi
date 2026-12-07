#pragma once

#include "rune/char.h"
#include "rune/detail/compare.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

namespace rune {

[[nodiscard]]
static constexpr int32_t strcmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
static constexpr int32_t strncmp(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
static constexpr bool streq(const char* x1, const char* x2) noexcept;

[[nodiscard]]
static constexpr bool strneq(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
static constexpr int32_t strcasecmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
static constexpr int32_t strncasecmp(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
static constexpr bool strcaseeq(
    const char* x1, const char* x2
) noexcept;

[[nodiscard]]
static constexpr bool strncaseeq(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
static constexpr size_t strlen(const char* string) noexcept;

static constexpr void strncpy(
    char* dest, const char* src, size_t length
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T stoi(const char* string, bool& overflow) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T stoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T stoi(
    const char* string, size_t length, bool& overflow
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T stoi(
    const char* string, size_t length,
    const char*& after_ptr, bool& overflow
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T hextoi(const char* string, bool& overflow) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T hextoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T hextoi(
    const char* string, size_t length, bool& overflow
) noexcept;

template <typename T>
[[nodiscard]]
static constexpr T hextoi(
    const char* string, size_t length,
    const char*& after_ptr, bool& overflow
) noexcept;

namespace detail {

template <typename T, uint32_t Base, bool IgnoreLength>
[[nodiscard]]
static constexpr T stoi_base(
    const char*& string, size_t length, bool& overflow
) noexcept;

} // namespace detail

/********************/
/** Initializations */
/********************/

constexpr int32_t strcmp(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        while (*x1 == *x2 && *x1 != '\0') ++x1, ++x2;
        return (int32_t)*x1 - (int32_t)*x2;
    }
    return detail::compare::compare<
        int32_t, detail::OperationType::STRING, true
    >((const unsigned char*)x1, (const unsigned char*)x2);
}

constexpr int32_t strncmp(
    const char* const x1, const char* const x2, const size_t length
) noexcept {
    if consteval {
        for (size_t i = 0; i < length; ++i) {
            if (x1[i] != x2[i])
                return (int32_t)x1[i] - (int32_t)x2[i];
            if (x1[i] == '\0') return 0;
        }
        return 0;
    }
    return detail::compare::compare<
        int32_t, detail::OperationType::STRING, false
    >((const unsigned char*)x1, (const unsigned char*)x2, length);
}

constexpr bool streq(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        while (*x1 == *x2) {
            if (*x1 == '\0') return true;
            ++x1, ++x2;
        }
        return false;
    }
    return detail::compare::compare<
        bool, detail::OperationType::STRING, true
    >((const unsigned char*)x1, (const unsigned char*)x2);
}

constexpr bool strneq(
    const char* const x1, const char* const x2, const size_t length
) noexcept {
    if consteval {
        for (size_t i = 0; i < length; ++i) {
            if (x1[i] != x2[i]) return false;
            if (x1[i] == '\0') return true;
        }
        return true;
    }
    return detail::compare::compare<
        bool, detail::OperationType::STRING, false
    >((const unsigned char*)x1, (const unsigned char*)x2, length);
}

constexpr int32_t strcasecmp(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        while (*x1 == *x2 && *x1 != '\0') ++x1, ++x2;
        return (int32_t)*x1 - (int32_t)*x2;
    }
    return detail::compare::compare<
        int32_t, detail::OperationType::STRING, true
    >((const unsigned char*)x1, (const unsigned char*)x2);
}

constexpr int32_t strcasencmp(
    const char* const x1, const char* const x2, const size_t length
) noexcept {
    if consteval {
        for (size_t i = 0; i < length; ++i) {
            if (x1[i] != x2[i])
                return (int32_t)x1[i] - (int32_t)x2[i];
            if (x1[i] == '\0') return 0;
        }
        return 0;
    }
    return detail::compare::compare<
        int32_t, detail::OperationType::STRING, false
    >((const unsigned char*)x1, (const unsigned char*)x2, length);
}

constexpr bool strcaseeq(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        while (*x1 == *x2) {
            if (*x1 == '\0') return true;
            ++x1, ++x2;
        }
        return false;
    }
    return detail::compare::compare<
        bool, detail::OperationType::STRING, true
    >((const unsigned char*)x1, (const unsigned char*)x2);
}

constexpr bool strcaseneq(
    const char* const x1, const char* const x2, const size_t length
) noexcept {
    if consteval {
        for (size_t i = 0; i < length; ++i) {
            if (x1[i] != x2[i]) return false;
            if (x1[i] == '\0') return true;
        }
        return true;
    }
    return detail::compare::compare<
        bool, detail::OperationType::STRING, false
    >((const unsigned char*)x1, (const unsigned char*)x2, length);
}

constexpr size_t strlen(const char* const string) noexcept {
    if consteval {
        size_t length = 0;
        while (string[length] != '\0') ++length;
        return length;
    }
    return 0;
}

constexpr void strncpy(
    char* const dest, const char* const src, const size_t length
) noexcept {
}

template <typename T>
constexpr T stoi(const char* string, bool& overflow)
noexcept {
    return detail::stoi_base<T, 10, true>(
        string, 0, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi_base<T, 10, true>(
        after_ptr = string, 0, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, size_t length, bool& overflow
) noexcept {
    return detail::stoi_base<T, 10, false>(
        string, length, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, size_t length, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi_base<T, 10, false>(
        after_ptr = string, length, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, bool& overflow
) noexcept {
    return detail::stoi_base<T, 16, true>(
        string, 0, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi_base<T, 16, true>(
        after_ptr = string, 0, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, size_t length, bool& overflow
) noexcept {
    return detail::stoi_base<T, 16, false>(
        string, length, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, size_t length, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi_base<T, 16, false>(
        after_ptr = string, length, overflow
    );
}

namespace detail {

template <typename T, uint32_t Base, bool IgnoreLength>
constexpr T stoi_base(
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
            if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
            else break;
        } else break;

        /* Check for the overflow */
        if (result > (limit - digit) / Base) {
            overflow = true;
            break;
        }

        /* Update the result */
        result = (result * Base) + digit;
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

}  // namespace detail

} // namespace rune
