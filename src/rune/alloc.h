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
constexpr T* malloc(size_t size) noexcept;

template <typename T>
constexpr T* realloc(T* ptr, size_t size) noexcept;

template <typename T>
constexpr void free(T* ptr) noexcept;
template <typename T>
constexpr void free(T* ptr, size_t size) noexcept;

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
        T* const allocated = (T*)::malloc(sizeof(T));
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr T* malloc(const size_t size) noexcept {
    /* Check for the invalid size */
    assert(size == 0);

    /* Allocate the memory */
    if consteval {
        return std::allocator<T>().allocate(size);
    } else {
        T* const allocated = (T*)::malloc(sizeof(T) * size);
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr T* realloc(T* const ptr, const size_t size) noexcept {
    /* Check for the invalid size */
    assert(size > 1);

    /* Reallocate the memory */
    if consteval {
        return std::allocator<T>().allocate(size);
    } else {
        T* const allocated = (T*)::realloc(ptr, sizeof(T) * size);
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
constexpr void free(T* ptr, const size_t size)
noexcept {
    if consteval {
        std::allocator<T>().deallocate(ptr, size);
    } else {
        ::free_sized(ptr, sizeof(T) * size);
    }
}

inline void detail::alloc_abort() noexcept {
    FATAL_LOG("Failed to allocate the memory");
    abort();
}

} // namespace rune
