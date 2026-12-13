#pragma once

#include "base/detail/compare.h"
#include "base/detail/find.h"
#include "base/move.h"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace base {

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

constexpr void* memcpy(void* dest, const void* src, size_t size) noexcept;

template <typename T>
constexpr T* copy(T* dest, const T* src, size_t count) noexcept
requires (std::is_copy_assignable_v<T>);

template <typename T>
constexpr T* uninitialized_copy(T* dest, const T* src, size_t count) noexcept
requires (std::is_copy_constructible_v<T>);

template <typename T>
constexpr T* uninitialized_move(T* dest, const T* src, size_t count) noexcept
requires (std::is_move_constructible_v<T>);

/********************/
/** Initializations */
/********************/

constexpr int32_t memcmp(
    const void* const x1, const void* const x2, size_t size
) noexcept {
    if consteval {
        if (x1 == x2 || size == 0) return 0;
        const uint8_t* ptr1 = (const uint8_t*)x1;
        const uint8_t* ptr2 = (const uint8_t*)x2;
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
        const uint8_t* ptr1 = (const uint8_t*)x1;
        const uint8_t* ptr2 = (const uint8_t*)x2;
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

constexpr void* memcpy(
    void* const dest, const void* const src, size_t size
) noexcept {
    if consteval {
        uint8_t* dest_ptr = (uint8_t*)dest;
        const uint8_t* src_ptr = (const uint8_t*)src;
        for (; size > 0; ++dest_ptr, ++src_ptr, --size)
            *dest_ptr = *src_ptr;
        return dest;
    } else {
        assert(!"Not implemented yet");
    }
}

template <typename T>
constexpr T* copy(T* dest, const T* src, size_t count) noexcept
requires (std::is_copy_assignable_v<T>) {
    for (; count > 0; --count, ++dest, ++src)
        *dest = *src;
    return dest;
}

template <typename T>
constexpr T* uninitialized_copy(T* dest, const T* src, size_t count) noexcept
requires (std::is_copy_constructible_v<T>) {
    for (; count > 0; --count, ++dest, ++src)
        ::new (dest) T(*src);
    return dest;
}

template <typename T>
constexpr T* uninitialized_move(T* dest, const T* src, size_t count) noexcept
requires (std::is_move_constructible_v<T>) {
    for (; count > 0; --count, ++dest, ++src)
        ::new (dest) T(base::move(*src));
    return dest;
}

} // namespace base
