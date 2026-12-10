#pragma once

#include "util/logger.h"

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <memory>

namespace rune {

template <typename T>
constexpr T* malloc() noexcept;
template <typename T>
constexpr T* malloc(size_t count) noexcept;

template <typename T>
constexpr T* realloc(T* ptr, size_t count) noexcept;

template <typename T>
constexpr void free(T* ptr) noexcept;
template <typename T>
constexpr void free(T* ptr, size_t count) noexcept;

template <typename T>
constexpr void destroy(T* ptr) noexcept;
template <typename T>
constexpr void destroy(T* ptr, size_t count) noexcept;

namespace detail { void alloc_abort() noexcept; }

/********************/
/** Initializations */
/********************/

template <typename T>
constexpr T* malloc() noexcept {
    /* Allocate the memory */
    if consteval {
        return std::allocator<T>().allocate(1);
    } else {
        T* const allocated = (T*)::aligned_alloc(sizeof(T), sizeof(T));
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr T* malloc(const size_t count) noexcept {
    /* Check for the invalid size */
    assert(count > 0);

    /* Allocate the memory */
    if consteval {
        return std::allocator<T>().allocate(count);
    } else {
        T* const allocated =
            (T*)::aligned_alloc(alignof(T), sizeof(T) * count);
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr T* realloc(T* const ptr, const size_t count) noexcept {
    /* Check for the invalid size */
    assert(count > 1);

    /* Reallocate the memory */
    if consteval {
        return std::allocator<T>().allocate(count);
    } else {
        T* const allocated = (T*)::realloc(ptr, sizeof(T) * count);
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr void free(T* ptr) noexcept {
    if consteval {
        std::allocator<T>().deallocate(ptr);
    } else {
        ::free(ptr);
    }
}

template <typename T>
constexpr void free(T* ptr, const size_t count)
noexcept {
    if consteval {
        std::allocator<T>().deallocate(ptr, count);
    } else {
        ::free_aligned_sized(ptr, alignof(T), sizeof(T) * count);
    }
}

template <typename T>
constexpr void destroy(T* const ptr) noexcept {
    if constexpr (!std::is_trivially_destructible_v<T>)
        ptr->~T();
}

template <typename T>
constexpr void destroy(T* const ptr, const size_t count) noexcept {
    if constexpr (!std::is_trivially_destructible_v<T>)
        for (size_t i = 0; i < count; ++i)
            ptr[i].~T();
}

inline void detail::alloc_abort() noexcept {
    FATAL_LOG("Failed to allocate the memory");
    abort();
}

} // namespace rune
