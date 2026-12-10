#pragma once

#include "rune/detail/compare.h"
#include "rune/detail/find.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>

namespace rune {

[[nodiscard]]
constexpr int32_t memcmp(const void* x1, const void* x2, size_t size) noexcept;

[[nodiscard]]
constexpr bool memeq(const void* x1, const void* x2, size_t size) noexcept;

template <typename T>
[[nodiscard]]
constexpr T* memchr(T* buffer, size_t size, unsigned char c) noexcept;

template <typename T, size_t N>
[[nodiscard]]
constexpr T* mempbrk(T* buffer, size_t size, const char (&brk)[N]) noexcept;

template <typename T>
constexpr T* memcpy(T* x1, const T* x2, size_t size) noexcept;

template <typename T>
constexpr T* copy(const T* x1, const T* x2, size_t size) noexcept;

/********************/
/** Initializations */
/********************/

constexpr int32_t memcmp(
    const void* const x1, const void* const x2, size_t size
) noexcept {
    if consteval {
        if (x1 == x2 || size == 0) return 0;
        const unsigned char* ptr1 = (const unsigned char*)x1;
        const unsigned char* ptr2 = (const unsigned char*)x2;
        for (; size > 0; --size, ++ptr1, ++ptr2)
            if (*ptr1 != *ptr2)
                return (int32_t)*ptr1 - (int32_t)*ptr2;
        return 0;
    } else {
        return detail::compare<
            int32_t, detail::OperationType::MEMORY, false
        >((const unsigned char*)x1, (const unsigned char*)x2, size);
    }
}

constexpr bool memeq(
    const void* const x1, const void* const x2, size_t size
) noexcept {
    if consteval {
        if (x1 == x2 || size == 0) return true;
        const unsigned char* ptr1 = (const unsigned char*)x1;
        const unsigned char* ptr2 = (const unsigned char*)x2;
        for (; size > 0; --size, ++ptr1, ++ptr2)
            if (*ptr1 != *ptr2)
                return false;
        return true;
    } else {
        return detail::compare<
            bool, detail::OperationType::MEMORY, false
        >((const unsigned char*)x1, (const unsigned char*)x2, size);
    }
}

template <typename T>
constexpr T* memchr(T* buffer, size_t size, unsigned char c) noexcept {
    if consteval {
        for (; size > 0; ++buffer, --size)
            if (*buffer == c)
                return buffer;
        return nullptr;
    } else {
        return detail::find_chr<
            T, detail::OperationType::MEMORY, false
        >(buffer, c, size);
    }
}

template <typename T, size_t N>
constexpr T* mempbrk(T* buffer, size_t size, const char (&brk)[N])
noexcept {
    if consteval {
        for (; size > 0; ++buffer, --size) {
            for (size_t i = 0; i < N && brk[i] != '\0'; ++i)
                if (*buffer == brk[i])
                    return buffer;
        }
        return nullptr;
    } else {
        return detail::find_brk<
            T, N, detail::OperationType::MEMORY, false
        >(buffer, brk, size);
    }
}

template <typename T>
constexpr T* memcpy(
    T* x1, const T* x2, size_t size
) noexcept {
    if consteval {
        static_assert(
            std::is_same_v<std::remove_const_t<T>, char> ||
            std::is_same_v<std::remove_const_t<T>, signed char> ||
            std::is_same_v<std::remove_const_t<T>, unsigned char>,
            "In constexpr constext the T must be a byte buffer"
        );
        for (; size > 0; --size, ++x1, ++x2)
            *x1 = *x2;
        return x1;
    } else { return (T*)std::memcpy(x1, x2, size); }
}

template <typename T>
constexpr T* copy(const T* x1, const T* x2, size_t size) noexcept {
    if consteval {
        for (; size > 0; --size, ++x1, ++x2)
            *x1 = *x2;
        return x1;
    } else { return std::copy_n(x2, size, x1); }
}

} // namespace rune
