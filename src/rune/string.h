#pragma once

#include "rune/char.h"
#include "rune/detail/compare.h"
#include "rune/detail/find.h"
#include "rune/detail/stoi.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace rune {

[[nodiscard]]
constexpr int32_t strcmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
constexpr int32_t strncmp(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
constexpr bool streq(const char* x1, const char* x2) noexcept;

[[nodiscard]]
constexpr bool strneq(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
constexpr int32_t strcasecmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
constexpr int32_t strncasecmp(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
constexpr bool strcaseeq(
    const char* x1, const char* x2
) noexcept;

[[nodiscard]]
constexpr bool strncaseeq(
    const char* x1, const char* x2, size_t length
) noexcept;

[[nodiscard]]
constexpr size_t strlen(const char* string) noexcept;

[[nodiscard]]
constexpr size_t strnlen(const char* string, size_t length) noexcept;

template <typename T>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
[[nodiscard]]
constexpr T* strchr(T* string, T c) noexcept;

template <typename T>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
[[nodiscard]]
constexpr T* strnchr(T* string, size_t length, T c) noexcept;

template <typename T, size_t N>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
[[nodiscard]]
constexpr T* strpbrk(T* string, const char (&brk)[N]) noexcept;

template <typename T, size_t N>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
[[nodiscard]]
constexpr T* strnpbrk(T* string, size_t length, const char (&brk)[N]) noexcept;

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

constexpr size_t strlen(const char* string) noexcept {
    if consteval {
        for (size_t i = 0;; ++i)
            if (string[i] == '\0')
                return i;
    } else {
        const char* const string_end = detail::find_chr<
            const char, detail::OperationType::STRING, true
        >(string, '\0');
        return (size_t)(string_end - string);
    }
}

constexpr size_t strnlen(const char* const string, const size_t length)
noexcept {
    if consteval {
        if (length == 0) return 0;
        for (size_t i = 0; i < length; ++i)
            if (*string == '\0') return i;
        return length;
    } else {
        const char* const string_end = detail::find_chr<
            const char, detail::OperationType::STRING, false
        >(string, '\0', length);
        return string_end != nullptr ? (size_t)(string_end - string) : length;
    }
}

template <typename T>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
constexpr T* strchr(T* string, const T c) noexcept {
    if consteval {
        for (;; ++string) {
            if (*string == c) return string;
            if (*string == '\0') return nullptr;
        }
    } else {
        return detail::find_chr<T, detail::OperationType::STRING, true>(
            string, c
        );
    }
}

template <typename T>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
constexpr T* strnchr(T* string, size_t length, const T c) noexcept {
    if consteval {
        for (; length > 0; ++string, --length) {
            if (*string == c) return string;
            if (*string == '\0') return nullptr;
        }
        return nullptr;
    } else {
        return detail::find_chr<T, detail::OperationType::STRING, false>(
            string, c, length
        );
    }
}

template <typename T, size_t N>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
constexpr T* strpbrk(T* string, const char (&brk)[N]) noexcept {
    if consteval {
        for (;; ++string) {
            if (*string == '\0') return nullptr;
            for (size_t i = 0; i < N && brk[i] != '\0'; ++i)
                if (*string == brk[i])
                    return string;
        }
    } else {
        return detail::find_brk<
            T, N, detail::OperationType::STRING, true
        >(string, brk);
    }
}

template <typename T, size_t N>
requires (
    std::is_same_v<std::remove_const_t<T>, unsigned char> ||
    std::is_same_v<std::remove_const_t<T>, signed char> ||
    std::is_same_v<std::remove_const_t<T>, char>
)
constexpr T* strnpbrk(T* string, size_t length, const char (&brk)[N])
noexcept {
    if consteval {
        for (; length > 0; ++string, --length) {
            if (*string == '\0') return nullptr;
            for (size_t i = 0; i < N && brk[i] != '\0'; ++i)
                if (*string == brk[i])
                    return string;
        }
        return nullptr;
    } else {
        return detail::find_brk<
            T, N, detail::OperationType::STRING, false
        >(string, brk, length);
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
