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
requires (
    std::is_same_v<T, const void*> || std::is_same_v<T, void*>
)
[[nodiscard]]
constexpr void* memchr(void* buffer, size_t size, unsigned char c) noexcept;

constexpr void* memcpy(void* x1, const void* x2, size_t size) noexcept;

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
requires (
    std::is_same_v<T, const void*> || std::is_same_v<T, void*>
)
constexpr T* memchr(T* const buffer, size_t size, unsigned char c) noexcept {
    /* Get the corresponding uchar type */
    using cor_char = std::conditional_t<
        std::is_const_v<T>, const unsigned char, unsigned char
    >;

    if consteval {
        cor_char* ptr = (cor_char*)buffer;
        for (; size > 0; ++ptr, --size)
            if (*ptr == c)
                return ptr;
        return nullptr;
    } else {
        return detail::find_chr<
            cor_char, detail::OperationType::MEMORY, false
        >(buffer, c, size);
    }
}

constexpr void* memcpy(
    void* const x1, const void* const x2, size_t size
) noexcept {
    if consteval {
        unsigned char* ptr1 = (unsigned char*)x1;
        const unsigned char* ptr2 = (const unsigned char*)x2;
        for (; size > 0; --size, ++ptr1, ++ptr2)
            *ptr1 = *ptr2;
        return x1;
    } else { return std::memcpy(x1, x2, size); }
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
