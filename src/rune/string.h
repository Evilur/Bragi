#pragma once

#include "rune/char.h"
#include "rune/detail/compare.h"
#include "rune/detail/stoi.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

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

[[nodiscard]]
static constexpr size_t strnlen(const char* string, size_t length) noexcept;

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

/********************/
/** Initializations */
/********************/

constexpr int32_t strcmp(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        if (x1 == x2) return 0;
        for (;; ++x1, ++x2) {
            if (*x1 != *x2) return (int32_t)(unsigned char)*x1 -
                                   (int32_t)(unsigned char)*x2;
            if (*x1 == '\0') return 0;
        }
    } else {
        return detail::compare<
            int32_t, detail::OperationType::STRING, true
        >((const unsigned char*)x1, (const unsigned char*)x2);
    }
}

constexpr int32_t strncmp(
    const char* x1, const char* x2, size_t length
) noexcept {
    if consteval {
        if (x1 == x2 || length == 0) return 0;
        for (; length > 0; --length, ++x1, ++x2) {
            if (*x1 != *x2) return (int32_t)(unsigned char)*x1 -
                                   (int32_t)(unsigned char)*x2;
            if (*x1 == '\0') return 0;
        }
        return 0;
    } else {
        return detail::compare<
            int32_t, detail::OperationType::STRING, false
        >((const unsigned char*)x1, (const unsigned char*)x2, length);
    }
}

constexpr bool streq(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        if (x1 == x2) return true;
        for (;; ++x1, ++x2) {
            if (*x1 != *x2) return false;
            if (*x1 == '\0') return true;
        }
    } else {
        return detail::compare<
            bool, detail::OperationType::STRING, true
        >((const unsigned char*)x1, (const unsigned char*)x2);
    }
}

constexpr bool strneq(
    const char* x1, const char* x2, size_t length
) noexcept {
    if consteval {
        if (x1 == x2 || length == 0) return true;
        for (; length > 0; --length, ++x1, ++x2) {
            if (*x1 != *x2) return false;
            if (*x1 == '\0') return true;
        }
        return true;
    } else {
        return detail::compare<
            bool, detail::OperationType::STRING, false
        >((const unsigned char*)x1, (const unsigned char*)x2, length);
    }
}

constexpr int32_t strcasecmp(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        if (x1 == x2) return 0;
        for (;; ++x1, ++x2) {
            const char c1 = ascii_to_lower(*x1);
            const char c2 = ascii_to_lower(*x2);
            if (c1 != c2) return (int32_t)(unsigned char)c1 -
                                 (int32_t)(unsigned char)c2;
            if (c1 == '\0') return 0;
        }
    } else {
        return detail::compare<
            int32_t, detail::OperationType::STRCASE, true
        >((const unsigned char*)x1, (const unsigned char*)x2);
    }
}

constexpr int32_t strncasecmp(
    const char* x1, const char* x2, size_t length
) noexcept {
    if consteval {
        if (x1 == x2 || length == 0) return 0;
        for (; length > 0; --length, ++x1, ++x2) {
            const char c1 = ascii_to_lower(*x1);
            const char c2 = ascii_to_lower(*x2);
            if (c1 != c2) return (int32_t)(unsigned char)c1 -
                                 (int32_t)(unsigned char)c2;
            if (c1 == '\0') return 0;
        }
        return 0;
    } else {
        return detail::compare<
            int32_t, detail::OperationType::STRCASE, false
        >((const unsigned char*)x1, (const unsigned char*)x2, length);
    }
}

constexpr bool strcaseeq(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        if (x1 == x2) return true;
        for (;; ++x1, ++x2) {
            const char c1 = ascii_to_lower(*x1);
            const char c2 = ascii_to_lower(*x2);
            if (c1 != c2) return false;
            if (c1 == '\0') return true;
        }
    } else {
        return detail::compare<
            bool, detail::OperationType::STRCASE, true
        >((const unsigned char*)x1, (const unsigned char*)x2);
    }
}

constexpr bool strncaseeq(
    const char* x1, const char* x2, size_t length
) noexcept {
    if consteval {
        if (x1 == x2 || length == 0) return true;
        for (; length > 0; --length, ++x1, ++x2) {
            const char c1 = ascii_to_lower(*x1);
            const char c2 = ascii_to_lower(*x2);
            if (c1 != c2) return false;
            if (c1 == '\0') return true;
        }
        return true;
    } else {
        return detail::compare<
            bool, detail::OperationType::STRCASE, false
        >((const unsigned char*)x1, (const unsigned char*)x2, length);
    }
}

constexpr size_t strlen(const char* const string) noexcept {
    if consteval {
        size_t i = 0;
        while (string[i] != '\0') ++i;
        return i;
    } else {
    }
}

constexpr size_t strnlen(const char* const string, const size_t length)
noexcept {
    if consteval {
        if (length == 0) return 0;
        size_t i = 0;
        while (i < length && string[i] != '\0') ++i;
        return i;
    } else {
    }
}

constexpr void strncpy(
    char* const dest, const char* const src, const size_t length
) noexcept {
    if consteval {
        for (size_t i = 0; i < length; ++i) {
            dest[i] = src[i];
            if (src[i] == '\0') return;
        }
    } else {
    }
}

template <typename T>
constexpr T stoi(const char* string, bool& overflow)
noexcept {
    return detail::stoi<T, 10, true>(
        string, 0, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi<T, 10, true>(
        after_ptr = string, 0, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, size_t length, bool& overflow
) noexcept {
    return detail::stoi<T, 10, false>(
        string, length, overflow
    );
}

template <typename T>
constexpr T stoi(
    const char* string, size_t length, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi<T, 10, false>(
        after_ptr = string, length, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, bool& overflow
) noexcept {
    return detail::stoi<T, 16, true>(
        string, 0, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi<T, 16, true>(
        after_ptr = string, 0, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, size_t length, bool& overflow
) noexcept {
    return detail::stoi<T, 16, false>(
        string, length, overflow
    );
}

template <typename T>
constexpr T hextoi(
    const char* string, size_t length, const char*& after_ptr, bool& overflow
) noexcept {
    return detail::stoi<T, 16, false>(
        after_ptr = string, length, overflow
    );
}

} // namespace rune
